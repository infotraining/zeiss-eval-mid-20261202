#include "task_09.hpp"

#include <stdexcept>

LeafTask::LeafTask(int effort)
    : effort_(effort)
{
    if (effort < 0)
        throw std::invalid_argument("negative");
}

int LeafTask::effort() const
{
    return effort_;
}

std::unique_ptr<WorkItem> LeafTask::clone() const
{
    return std::make_unique<LeafTask>(effort_);
}

TaskGroup::TaskGroup()
    : _children{}
{
}

int TaskGroup::effort() const
{
    int total_effort = 0;
    for (const auto& child : _children)
        total_effort += child->effort();
    return total_effort;
}

std::unique_ptr<WorkItem> TaskGroup::clone() const
{
    auto clone = std::make_unique<TaskGroup>();
    for (const auto& child : _children)
        clone->add(child->clone());
    return clone;
}

void TaskGroup::add(std::unique_ptr<WorkItem>&& item)
{
    if (item == nullptr)
        throw std::invalid_argument("nullptr");

    _children.push_back(std::move(item));
}

size_t TaskGroup::child_count() const
{
    return _children.size();
}