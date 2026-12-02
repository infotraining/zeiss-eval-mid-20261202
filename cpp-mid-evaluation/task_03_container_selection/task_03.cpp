#include "task_03.hpp"

#include <algorithm>

void EventCatalog::add(Event event)
{
    // auto event_it = std::ranges::find_if(_events, [&](const Event& e) {
    //     return e.id == event.id;
    // });

    // if (event_it != _events.end())
    //     _events.erase(event_it);

    // _events.push_back(event);

    //

    _ids_queue.push_back(event.id);
    _events_map.insert_or_assign(event.id, event);
}

std::optional<Event> EventCatalog::process_oldest()
{
    // if (_events.empty())
    //     return std::nullopt;

    // auto event = _events.front();
    // _events.pop_front();
    // return event;

    //

    if (_events_map.empty())
        return std::nullopt;

    auto id = _ids_queue.front();
    _ids_queue.pop_front();

    auto ev = _events_map[id];
    _events_map.erase(id);
    return ev;
}

std::optional<Event> EventCatalog::find(int id) const
{
    // auto event_it = std::ranges::find_if(_events, [&](const Event& event) {
    //     return event.id == id;
    // });

    // return event_it == _events.end() ? std::nullopt : std::optional(*event_it);

    //

    return _events_map.contains(id) ? std::optional(_events_map.at(id)) : std::nullopt;
}

std::vector<Event> EventCatalog::snapshot_sorted() const
{
    // std::vector sorted(_events.cbegin(), _events.cend());
    // std::ranges::sort(sorted, [](const Event& event1, const Event& event2) {
    //     return event1.id < event2.id;
    // });

    // return sorted;

    //

    std::vector<Event> s(_events_map.size());

    std::transform(_events_map.cbegin(), _events_map.cend(), s.begin(), [](const auto& event_pair) {
        return event_pair.second;
    });
    
    std::ranges::sort(s, [](const Event& event1, const Event& event2) {
        return event1.id < event2.id;
    });

    return s;
}