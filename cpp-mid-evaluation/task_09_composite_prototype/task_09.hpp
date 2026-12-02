#pragma once

#include <memory>
#include <vector>

class WorkItem
{
public:
    virtual ~WorkItem() = default;
    virtual int effort() const = 0;
    virtual std::unique_ptr<WorkItem> clone() const = 0;
};

class LeafTask : public WorkItem
{
public:
    explicit LeafTask(int effort);
    int effort() const override;
    std::unique_ptr<WorkItem> clone() const override;

private:
    int effort_;
};

class TaskGroup : public WorkItem
{
public:
    explicit TaskGroup();
    int effort() const override;
    std::unique_ptr<WorkItem> clone() const override;

    void add(std::unique_ptr<WorkItem>&&);
    size_t child_count() const;

private:
    std::vector<std::unique_ptr<WorkItem>> _children;
};
