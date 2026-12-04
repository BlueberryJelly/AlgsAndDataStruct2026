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

export Stats operator+(Stats lhs, const Stats &rhs)
{
    return lhs += rhs;
}

export template <typename Compare>
bool sort_by_comparison(const Stats &lhs, const Stats &rhs, Compare compare)
{
    return std::invoke(compare, lhs.comparison_count_, rhs.comparison_count_);
}

export template <typename Compare>
bool sort_by_copies(const Stats &lhs, const Stats &rhs, Compare compare)
{
    return std::invoke(compare, lhs.copy_count_, rhs.copy_count_);
}

export std::ostream &operator<<(std::ostream &os, const Stats &stats)
{
    os << "Число сравнений:" << '\n';
    os << '\t' << stats.comparison_count_ << '\n';
    os << "Число копирований:" << '\n';
    os << '\t' << stats.copy_count_ << '\n';

    return os;
}