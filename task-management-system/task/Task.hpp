#ifndef _TASK_
#define _TASK_

#include <string>
#include <chrono>

#include "TaskStatus.hpp"

class Task {
    private:    
        static long nextId;
        long        id;
        std::string title;
        std::string description;
        std::time_t due;
        int         priority;
        TaskStatus  status;
        long        assignedUserId;


    public:
        Task(long _id, 
             const std::string &_title, 
             const std::string &_desc,
             const std::time_t &_due,
             int _prio,
             long _assignedUserId = -1
        );

        long GetId() const;
        const std::string &GetTitle() const;
        const std::string &GetDescription() const;
        const std::time_t GetDueTime() const;
        int GetPriority() const;
        TaskStatus GetStatus() const;
        long GetAssignedUserId() const;

        void SetDueTime(std::time_t due);
        void SetPriority(int priority);
        void SetStatus(TaskStatus status);
        void AssignToUser(long userId);
};

#endif