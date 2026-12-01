#include <omp.h>

import std;
import stats;
import bubble_sort;
import comb_sort;
import heap_sort;
import serialize;

const std::filesystem::path samples_dir =
    "/home/blueberryjelly/Documents/repos/AlgsAndDataStruct2026/lab_3/samples";

constexpr int threads = 12;
constexpr int inner_threads = 6;
constexpr int outer_threads = 2;

constexpr std::size_t random_runs = 100;
constexpr std::size_t base_seed = 2026;
constexpr float comb_factor = 1.f / 1.24733f;
constexpr std::less<> less;

using Array = std::vector<int>;
using Generator = std::function<Array(std::size_t size, std::size_t run)>;

struct Sorter final
{
    std::string name;
    std::function<Stats(Array &)> sort;
};

struct Scenario final
{
    std::string file;
    std::size_t runs;
    Generator generate;
};

template <typename ValueAt>
Array make_array(std::size_t size, ValueAt value_at)
{
    Array array;
    array.reserve(size);

    for (std::size_t index = 0; index < size; ++index)
    {
        array.push_back(value_at(index));
    }

    return array;
}

Array fill_random(std::size_t size, std::size_t run)
{
    std::mt19937_64 engine(base_seed + size * random_runs + run);
    std::uniform_int_distribution<int> dist(-100, 100);
    
    return make_array(size, [&](std::size_t)
                      { return dist(engine); });
}

Array fill_ascending(std::size_t size, std::size_t)
{
    return make_array(size, [](std::size_t index)
                      { return static_cast<int>(index); });
}

Array fill_descending(std::size_t size, std::size_t)
{
    return make_array(size, [size](std::size_t index)
                      { return static_cast<int>(size - 1 - index); });
}

#pragma omp declare reduction(stats_sum:Stats : omp_out += omp_in) \
    initializer(omp_priv = Stats{})

Stats measure(const Sorter &sorter, const Scenario &scenario, std::size_t size)
{
    Stats total;

#pragma omp parallel for num_threads(inner_threads) reduction(stats_sum : total) \
    schedule(static) if (scenario.runs > 1)
    for (std::size_t run = 0; run < scenario.runs; ++run)
    {
        Array array = scenario.generate(size, run);
        total += sorter.sort(array);
    }

    total.comparison_count_ /= scenario.runs;
    total.copy_count_ /= scenario.runs;

    return total;
}

int main()
{
    const std::vector<std::size_t> sizes{1000, 2000, 3000, 4000, 5000, 6000, 7000,
                                         8000, 9000, 10000, 25000, 50000};

    const std::vector<Sorter> sorters{
        {"bubble sort", [](Array &a)
         { return bubble_sort(a.begin(), a.end(), less); }},
        {"comb sort", [](Array &a)
         { return comb_sort(a.begin(), a.end(), comb_factor, less); }},
        {"heap sort", [](Array &a)
         { return heap_sort(a.begin(), a.end(), less); }},
    };

    const std::vector<Scenario> scenarios{
        {"a.jsonl", random_runs, fill_random},
        {"b.jsonl", 1, fill_ascending},
        {"c.jsonl", 1, fill_descending},
    };

    std::filesystem::create_directories(samples_dir);

    omp_set_max_active_levels(2);

    const std::size_t sizes_count = sizes.size();
    const std::size_t sorters_count = sorters.size();
    const std::size_t per_scenario = sorters_count * sizes_count;
    const std::size_t tasks_count = scenarios.size() * per_scenario;

    std::vector<Stats> results(tasks_count);

    const auto run_task = [&](std::size_t task)
    {
        const std::size_t size_index = task % sizes_count;
        const std::size_t sorter_index = task / sizes_count % sorters_count;
        const std::size_t scenario_index = task / per_scenario;

        results[task] = measure(sorters[sorter_index],
                                scenarios[scenario_index],
                                sizes[size_index]);
    };

#pragma omp parallel for num_threads(outer_threads) schedule(dynamic, 1)
    for (std::size_t task = 0; task < per_scenario; ++task)
    {
        run_task(task);
    }

#pragma omp parallel for num_threads(threads) schedule(dynamic, 1)
    for (std::size_t task = per_scenario; task < tasks_count; ++task)
    {
        run_task(task);
    }

    for (std::size_t scenario_index = 0; scenario_index < scenarios.size(); ++scenario_index)
    {
        const auto &scenario = scenarios[scenario_index];

        for (std::size_t sorter_index = 0; sorter_index < sorters_count; ++sorter_index)
        {
            const auto &sorter = sorters[sorter_index];
            std::vector<Sample> samples;

            for (std::size_t size_index = 0; size_index < sizes_count; ++size_index)
            {
                const std::size_t task =
                    (scenario_index * sorters_count + sorter_index) * sizes_count + size_index;
                samples.emplace_back(sizes[size_index], results[task]);
            }

            if (!save_to_json(samples_dir / scenario.file, sorter.name, samples))
            {
                return 1;
            }
        }
    }

    return 0;
}