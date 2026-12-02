#include "task_queue.hpp"

void TaskQueue::push(RowTask task)
{
    {
        std::lock_guard<std::mutex> lock(m);
        task_queue.push(task);
    }
    cv.notify_one();
}

void TaskQueue::close(){
    {
        std::lock_guard<std::mutex> lock(m);
        closed = true;
    }
    cv.notify_all();
}

bool TaskQueue::pop(RowTask& task){
    std::unique_lock<std::mutex> lock(m);

    cv.wait(lock, [this] {return !task_queue.empty() || closed;});

    if (task_queue.empty()){
        return false;
    }

    task = task_queue.front();
    task_queue.pop();
    return true;
}