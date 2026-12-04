#include <thread>
#include <mutex>
#include <atomic>
#include <chrono>
#include <vector>
#include <iostream>
#include<string>
int incorrect_counter = 0;
int correct_counter = 0;
std::atomic<int> atom_counter{0};
std::mutex mtx;

void function1()
{
    for (int i{1}; i <= 5; i++)
    {
        std::cout << "func 1:  " << i << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
}
void function2()
{
    for (int i{1}; i <= 5; i++)
    {
        std::cout << "func 2:  " << i << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
    }
}
void function3(std::string name, int count)
{
    for (int i{}; i < count; i++)
    {
        std::cout << name << "\t";
        std::this_thread::sleep_for(std::chrono::milliseconds(400));
    }
    std::cout << std::endl;
}
void function4()
{
    for (int i{}; i < 200000; i++)
    {
        atom_counter++;
        incorrect_counter++;
        std::lock_guard<std::mutex> mut(mtx);
        correct_counter++;
    }
}
int main()
{
    std::cout << "simple threads\n";
    std::thread a(function1);
    std::thread b(function2);
    a.join();
    b.join();
    std::cout << "_________________________________\n";

    std::cout << "parametrs\n";

    std::thread c(function3, "Alice", 4);
    std::thread d(function3, "Peter", 2);
    std::thread e(function3, "John", 3);

    c.join();
    d.join();
    e.join();

    std::cout << "_________________________________\n";

    std::thread f(function4);
    std::thread f1(function4);
    f.join();
    f1.join();
    std::cout << "race\n";
    std::cout << "incorrect_counter:\t" << incorrect_counter << std::endl;
    std::cout << "correct_countere:\t" << correct_counter << std::endl;
    std::cout << "atom_counter:\t" << atom_counter << std::endl;
    std::cout << "_________________________________\n";
    std::cout << "race\n";
    std::cout << "vector threads\n";

    std::vector<std::thread> new_one;
    new_one.emplace_back(function1);
    new_one.emplace_back(function1);
    new_one.emplace_back(function1);
    new_one.emplace_back(function1);
    for (auto &thr : new_one)
    {
        thr.join();
    }

    return 0;
}