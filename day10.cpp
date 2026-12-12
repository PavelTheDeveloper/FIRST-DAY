#include "TaskManager.h"
#include <iostream>
#include <thread>
#include <chrono>

int main()
{
    TaskManager tm;

    // Добавляем задачи
    tm.addTask("Написать unit-тесты", 5);
    tm.addTask("Исправить баг с приоритетами", 8);
    tm.addTask("Изучить condition_variable", 3);
    tm.addTask("Подготовить резюме", 7);
    tm.addTask("Сделать code review", 6);

    std::cout << "===== Все задачи =====\n";
    tm.showAllTasks();

    std::cout << "\n===== Статистика =====\n";
    tm.showStatistics();

    std::cout << "\n===== Задача с самым высоким приоритетом =====\n";
    int bestId = tm.getHighestPriorityPendingTask();
    std::cout << "ID: " << bestId << std::endl;

    std::cout << "\n===== Запускаем фоновую обработку =====\n";
    tm.startBackgroundProcessing();

    // Даём поработать фоновому потоку
    std::this_thread::sleep_for(std::chrono::seconds(8));

    std::cout << "\n===== После работы фона =====\n";
    tm.showAllTasks();

    std::cout << "\n===== Статистика после фона =====\n";
    tm.showStatistics();

    std::cout << "\n===== Останавливаем фон =====\n";
    tm.stopBackgroundProcessing();

    std::cout << "\nПрограмма завершена.\n";
    return 0;
}