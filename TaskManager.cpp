#include "TaskManager.h"
int TaskManager::next_id = 0;
std::string toString(const Status &status)
{
    switch (status)
    {
    case Status::pending:
        return "Pending";
    case Status::in_progress:
        return "InProgress";
    case Status::done:
        return "Done";
    default:
        return "Unknown";
    }
}
void TaskManager::showAllTasks() const
{
    std::lock_guard<std::mutex> lock(mtx);
    for (const auto &n : tasks)
    {
        std::cout << "id: " << n->id << "  priority: " << n->priority << "  status: " << toString(n->status) << "  title:  " << n->title << std::endl;
    }
}
int TaskManager::addTask(const std::string &title, int priority)
{
    std::lock_guard<std::mutex> lock(mtx);
    auto n = std::make_unique<Task>();
    n->id = ++next_id;
    n->title = title;
    n->priority = priority;
    n->status = Status::pending;

    int id = n->id;
    tasks.push_back(std::move(n));
    return id;
}
void TaskManager::showTasksByStatus(Status status) const
{
    std::lock_guard<std::mutex> lock(mtx);
    for (const auto &n : tasks)
    {
        if (n->status == status)
        {
            std::cout << "id: " << n->id << "  priority: " << n->priority << "  status: " << toString(n->status) << "  title:  " << n->title << std::endl;
        }
    }
}
bool TaskManager::completeTask(int id)
{
    std::lock_guard<std::mutex> lock(mtx);
    for (auto &n : tasks)
    {
        if (n->id == id)
        {
            n->status = Status::done;
            return true;
        }
    }
    return false;
}
void TaskManager::startBackgroundProcessing()
{
    if (running)
        return; // уже запущено

    running = true;

    worker = std::thread([this]()
                         {
        while (running) {
            {
                std::lock_guard<std::mutex> lock(mtx);

                // Ищем задачу с самым высоким приоритетом среди Pending
                Task* best = nullptr;
                for (auto& task : tasks) {
                    if (task->status == Status::pending) {
                        if (!best || task->priority > best->priority) {
                            best = task.get();
                        }
                    }
                }

                if (best) {
                    best->status = Status::in_progress;
                    std::cout << "[Background] Задача \"" << best->title 
                              << "\" взята в работу\n";
                }
            } // мьютекс отпущен

            std::this_thread::sleep_for(std::chrono::seconds(2));

            // Переводим InProgress → Done
            {
                std::lock_guard<std::mutex> lock(mtx);
                for (auto& task : tasks) {
                    if (task->status == Status::in_progress) {
                        task->status = Status::done;
                        std::cout << "[Background] Задача \"" << task->title 
                                  << "\" выполнена\n";
                    }
                }
            }

            std::this_thread::sleep_for(std::chrono::seconds(1));
        } });
}

void TaskManager::stopBackgroundProcessing()
{
    running = false;
    if (worker.joinable())
    {
        worker.join();
    }
}
void TaskManager::showStatistics() const
{
    std::lock_guard<std::mutex> lock(mtx);
    int all{}, DONE{}, PENDING{}, IN_PROGRESS{};
    for (const auto &n : tasks)
    {
        all++;
        if (n->status == Status::done)
            DONE++;
        if (n->status == Status::pending)
            PENDING++;
        if (n->status == Status::in_progress)
            IN_PROGRESS++;
    }
    std::cout << "всего задач: " << all << std::endl;
    std::cout << "pending: " << PENDING << std::endl;
    std::cout << "inProgress: " << IN_PROGRESS << std::endl;
    std::cout << "done: " << DONE << std::endl;
}
int TaskManager::getHighestPriorityPendingTask() const
{
    std::lock_guard<std::mutex> lock(mtx);
    int a = -1;
    int prior{};
    for (const auto &n : tasks)
    {
        if (n->status == Status::pending)
        {
            if (n->priority > prior)
            {
                a = n->id;
                prior = n->priority;
            }
        }
    }

    return a;
}