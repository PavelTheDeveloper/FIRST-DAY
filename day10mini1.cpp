#include <iostream>
#include <thread>
#include <mutex>
#include <shared_mutex> // если понадобится shared_lock
#include <condition_variable>
#include <future> // async, future, promise, packaged_task
#include <atomic>
#include <chrono>
#include <vector>
#include <string>
#include <functional>
void fact(std::promise<int> prom , int a)
{
    std::this_thread::sleep_for(std::chrono::seconds(3));
    int fac{1};
    for (int i{1}; i <= a; i++)
    {
        fac *= i;
    }
    prom.set_value(fac); 
}
int shcet(int a)
{
    int summ{};
    std::this_thread::sleep_for(std::chrono::seconds(3));
    for (int i{}; i <= a; i++)
    {
        summ += i;
    }
    return summ;
}

int main()
{
    std::cout << "____________________________________________________\n";

    std::cout << "сумма чисел до 12: ....." << std::endl;
    std::future<int> result = std::async(std::launch::async, shcet, 12);
    std::cout << "посчитана:   " << result.get() << std::endl;
    std::cout << "____________________________________________________\n";
    std::future<int> res = std::async(std::launch::async, [](int a, int b)
                                      {
                                          std::this_thread::sleep_for(std::chrono::seconds(1));
                                          return a * b; }, 12, 13);
    std::cout << "12 * 13 = ........\n";
    std::cout << res.get() << std::endl;
    std::cout << "____________________________________________________\n";
    std::promise<int> prom;
    std::future<int> resu = prom.get_future();
    std::thread t(fact , std::move(prom) , 10);
    std::cout << "ждем промис: . . .\n ";
    std::cout << "fact 10 = " << resu.get() << std::endl;   
    t.join(); 

}
