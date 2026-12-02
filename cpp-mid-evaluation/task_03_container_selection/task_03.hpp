#pragma once

#include <deque>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

struct Event
{
    int id{};
    std::string message;
};

class EventCatalog
{
public:
    void add(Event event);
    std::optional<Event> process_oldest();
    std::optional<Event> find(int id) const;
    std::vector<Event> snapshot_sorted() const;

private:
    // std::deque<Event> _events;

    std::deque<int> _ids_queue;
    std::unordered_map<int, Event> _events_map;

    // TODO: Select containers that suit FIFO processing and ID lookup.
};
