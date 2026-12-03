#include "task_05.hpp"
#include <algorithm>
#include <ranges>

std::vector<std::string> build_report(const std::vector<ScoredItem>& items, int minimum_score)
{
    std::vector<std::string> result;
    auto above_minimum = [minimum_score](const ScoredItem& item) { return item.score >= minimum_score; };

    //std::ranges::sort(items, [](const ScoredItem& a, const ScoredItem& b) { return a.score > b.score; });

    for (const auto& item : items | std::views::filter(above_minimum))
        result.emplace_back(std::to_string(item.id) + ":" + item.name + "=" + std::to_string(item.score));

    return result;
}

const ScoredItem* find_item_by_id(const std::vector<ScoredItem>& items, int id)
{
    for (const auto& item : items)
    {
        if (item.id == id)
            return &item;
    }
    
    return nullptr;

    // solution - kp
    // const auto iterator = std::ranges::find(items, id, &ScoredItem::id);
    // return iterator == items.end() ? nullptr : &*iterator;
}

std::vector<ScoredItem> get_top_n(const std::vector<ScoredItem>& items, std::size_t n)
{
    (void)items;
    (void)n;
    return {};
}
