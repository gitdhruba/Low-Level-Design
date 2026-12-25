#include "Task.hpp"

Task::Task(
    long _id, 
    const std::string &_title, 
    const std::string &_desc,
    const std::time_t &_due,
    int _prio,
    long _assignedUserId
) {
    id = _id;
    title = _title;
    description = _desc;
    due = _due;
    priority = _prio;
    status = TaskStatus::PENDING;
    assignedUserId = _assignedUserId;
}


long Task::GetId() const {
    return id;
}

const std::string & Task::GetTitle() const {
    return title;
}

const std::string & Task::GetDescription() const {
    return description;
}

const std::time_t Task::GetDueTime() const {
    return due;
}

int Task::GetPriority() const {
    return priority;
}

TaskStatus Task::GetStatus() const {
    return status;
}

long Task::GetAssignedUserId() const {
    return assignedUserId;
}


void Task::SetDueTime(std::time_t due) {
    if (status == TaskStatus::COMPLETED) {
        // exception
    }

    this->due = due;
}

void Task::SetPriority(int priority) {
    this->priority = priority;
}

void Task::SetStatus(TaskStatus status) {
    this->status = status;
}

void Task::AssignToUser(long userId) {
    if (status == TaskStatus::PENDING) {
        assignedUserId = userId;
    }
    else {
        // exception
    }
}


std::shared_ptr<Task> Task::CreateTask(
    const std::string &_title, 
    const std::string &_desc,
    const std::time_t &_due,
    int _prio,
    long _assignedUserId = -1
) {
    return std::make_shared<Task>(nextId++, _title, _desc, _due, _prio, _assignedUserId);
}