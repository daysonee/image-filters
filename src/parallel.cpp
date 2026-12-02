#include "task_queue.hpp"
#include "parallel.hpp"
#include "filters.hpp"
#include <thread>

void consume_rows(TaskQueue &queue, const Image &src, Image &dst, Filter filter, int radius)
{
    RowTask task;
    while (queue.pop(task))
    {
        apply_rows(src, dst, task.begin_row, task.end_row, filter, radius);
    }
}

void apply_parallel(const Image &src, Image &dst, int worker_count, Filter filter, int radius)
{
    if (worker_count <= 0)
    {
        throw std::invalid_argument("threads count <= 0");
    }
    TaskQueue queue;
    std::vector<std::thread> workers;
    for (int i = 0; i < worker_count; ++i)
    {
        workers.emplace_back([&queue, &src, &dst, filter, radius]
                             { consume_rows(queue, src, dst, filter, radius); });
    }
    int begin = 0;
    while (begin < src.get_height())
    {
        queue.push({begin, std::min(begin + 32, src.get_height())});
        begin += 32;
    }
    queue.close();
    for (auto &worker : workers)
    {
        worker.join();
    }
}