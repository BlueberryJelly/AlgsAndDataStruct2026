export module heap_sort;

import std;
import stats;

template <std::random_access_iterator RandomIt, typename Compare>
Stats &heapify(RandomIt first,
               std::iter_difference_t<RandomIt> root,
               std::iter_difference_t<RandomIt> size,
               Compare &compare, Stats &stats)
{
    using Diff = std::iter_difference_t<RandomIt>;

    while (true)
    {
        Diff possible_root = root;
        const Diff left = 2 * root + 1;
        const Diff right = left + 1;

        if (left < size)
        {
            ++stats.comparison_count_;

            if (std::invoke(compare, first[possible_root], first[left]))
            {
                possible_root = left;
            }
        }

        if (right < size)
        {
            ++stats.comparison_count_;

            if (std::invoke(compare, first[possible_root], first[right]))
            {
                possible_root = right;
            }
        }

        if (possible_root == root)
        {
            return stats;
        }

        std::iter_swap(first + root, first + possible_root);
        stats.copy_count_ += 3;
        root = possible_root;
    }
}

export template <std::random_access_iterator RandomIt, typename Compare>
    requires std::sortable<RandomIt, Compare>
Stats heap_sort(RandomIt first, RandomIt last, Compare compare)
{
    using Diff = std::iter_difference_t<RandomIt>;

    Stats stats;
    const Diff size = std::distance(first, last);

    for (Diff root = size / 2 - 1; root >= 0; --root)
    {
        heapify(first, root, size, compare, stats);
    }

    for (Diff end = size - 1; end > 0; --end)
    {
        std::iter_swap(first, first + end);
        stats.copy_count_ += 3;
        heapify(first, Diff{0}, end, compare, stats);
    }

    return stats;
}