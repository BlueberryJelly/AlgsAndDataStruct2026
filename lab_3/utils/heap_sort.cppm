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
