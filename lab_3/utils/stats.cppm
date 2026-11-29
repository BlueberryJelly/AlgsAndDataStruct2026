export module stats;

import std;

export struct Stats final
{
    std::uint64_t comparison_count_ = 0;
    std::uint64_t copy_count_ = 0;

    Stats &operator+=(const Stats &other) noexcept
    {
        comparison_count_ += other.comparison_count_;
        copy_count_ += other.copy_count_;

        return *this;
    }
};