#pragma once
#include <queue>
#include <mutex>
#include <condition_variable>

struct RowTask {
    int begin_row;
    int end_row;
};

class TaskQueue{
    std::queue<RowTask> task_queue;
    std::condition_variable cv;
    std::mutex m;
    bool closed = false;

    public:
        void push(RowTask task);
        bool pop(RowTask& task);
        void close();
};