export module bubble_sort;

import std;
import stats;
import doubly_linked_list;

template <typename T, typename Compare, typename SwapAdjacent>
std::uint64_t bubble_passes(DoublyLinkedList<T> &list, Compare &compare, SwapAdjacent swap_adjacent)
{
    std::uint64_t comparisons = 0;
    auto stop = list.end();

    for (std::size_t remaining = list.size(); remaining > 1; --remaining)
    {
        auto current = list.begin();
        bool swapped = false;

        for (auto next = std::next(current); next != stop; next = std::next(current))
        {
            ++comparisons;

            if (std::invoke(compare, *next, *current))
            {
                std::invoke(swap_adjacent, current, next);
                swapped = true;
            }
            else
            {
                current = next;
            }
        }

        if (!swapped)
        {
            break;
        }

        stop = current;
    }

    return comparisons;
}

export template <std::forward_iterator ForwardIt, typename Compare>
    requires std::sortable<ForwardIt, Compare>
Stats bubble_sort(ForwardIt first, ForwardIt last, Compare compare)
{
    using T = std::iter_value_t<ForwardIt>;

    Stats stats;

    if (first == last || std::next(first) == last)
    {
        return stats;
    }

    DoublyLinkedList<T> list(first, last);
    stats.copy_count_ += list.size();

    stats.comparison_count_ = bubble_passes(list, compare, [&](auto left, auto right)
                                            { list.swap_adjacent(left, right); });

    std::move(list.begin(), list.end(), first);
    stats.copy_count_ += list.size();

    return stats;
}