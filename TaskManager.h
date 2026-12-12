#pragma once
#include <iostream>
#include <string>
#include <map>
#include <unordered_map>
#include <stack>
#include <chrono>
#include <condition_variable>
#include <queue>
#include <algorithm>

#include <memory>
#include <mutex>
#include <atomic>
#include <thread>
enum class Status
{
    pending,
    in_progress,
    done
};
struct Task
{
    int id;
    std::string title;
    int priority;
    Status status;
};
class TaskManager
{
private:
    static int next_id;
    // Хранилище задач
    // std::vector<std::unique_ptr<Task>> или vector<Task> + unordered_map
    std::vector<std::unique_ptr<Task>> tasks;
    // Мьютекс для защиты данных
    mutable std::mutex mtx;

    // Флаг и поток для фоновой работы
    std::atomic<bool> running{false};
    std::thread worker;

public:
    ~TaskManager(){
        stopBackgroundProcessing();
    }
        // Добавить новую задачу (возвращает id)
    int addTask(const std::string &title, int priority);

    // Получить задачу по id (nullptr / nullopt, если нет)
    // (можно вернуть указатель или optional)

    // Показать все задачи
    void showAllTasks() const;

    // Показать задачи определённого статуса
    void showTasksByStatus(Status status) const;

    // Получить следующую задачу с самым высоким приоритетом (Pending)
    // (возвращает id или optional)

    // Отметить задачу как выполненную
    bool completeTask(int id);

    // Запустить фоновую обработку
    void startBackgroundProcessing();

    // Остановить фоновую обработку
    void stopBackgroundProcessing();

    // Показать статистику
    void showStatistics() const;
    int getHighestPriorityPendingTask() const;
};
