import std;
import stats;
import random_generator;
import bubble_sort;
import comb_sort;
import heap_sort;
import serialize;

const std::filesystem::path samples_dir =
    "/home/blueberryjelly/Documents/repos/AlgsAndDataStruct2026/lab_3/samples";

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
    std::size_t seed = base_seed + size * random_runs + run;

    return make_array(size, [&](std::size_t)
                      { return random_utils::generate_random(-10, 10, seed); });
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

Stats measure(const Sorter &sorter, const Scenario &scenario, std::size_t size)
{
    Stats total;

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

    for (const auto &scenario : scenarios)
    {
        for (const auto &sorter : sorters)
        {
            std::vector<Sample> samples;

            for (auto size : sizes)
            {
                std::cout << "flag" << '\n';
                samples.emplace_back(size, measure(sorter, scenario, size));
            }

            if (!save_to_json(samples_dir / scenario.file, sorter.name, samples))
            {
                return 1;
            }
        }
    }

    return 0;
}