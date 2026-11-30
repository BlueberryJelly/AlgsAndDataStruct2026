export module serialize;

import std;
import stats;

export struct Sample final
{
    std::size_t size = 0;
    Stats stats;
};

export bool save_to_json(const std::filesystem::path &path,
                         const std::string &sort_name,
                         const std::vector<Sample> &samples)
{
    std::ofstream out(path, std::ios::app);

    if (!out)
    {
        return false;
    }

    out << "{\"sort_name\":\"" << sort_name << "\",\"sizes\":[";

    bool first = true;

    for (const Sample &sample : samples)
    {
        if (!first)
        {
            out << ',';
        }

        first = false;

        out << "{\"case_size\":" << sample.size
            << ",\"stats\":[{\"comparison_count\":" << sample.stats.comparison_count_
            << ",\"copy_count\":" << sample.stats.copy_count_ << "}]}";
    }

    out << "]}\n";
    out.flush();

    return static_cast<bool>(out);
}