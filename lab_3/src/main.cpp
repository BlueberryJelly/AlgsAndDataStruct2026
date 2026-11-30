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
constexpr float comb_factor = 0.6f;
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

    return 0;
}