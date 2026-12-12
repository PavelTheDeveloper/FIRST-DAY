#include <iostream>
#include <thread>
#include <mutex>
#include <shared_mutex> 
#include <condition_variable>
#include <future> 
#include <atomic>
#include <chrono>
#include <vector>
#include <string>
#include <functional>

std::mutex mtx;
std::condition_variable cv;
int finished = 0;

void worker(int id, int seconds) {
    std::this_thread::sleep_for(std::chrono::seconds(seconds));
    
    {
        std::lock_guard<std::mutex> lock(mtx);
        ++finished;
        std::cout << "Поток " << id << " завершился\n";
    }
    cv.notify_one();  
}

int main() {
    std::thread t1(worker, 1, 1);
    std::thread t2(worker, 2, 2);

    {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, []{ return finished == 2; });
    }

    std::cout << "Оба потока готовы!\n";

    t1.join();
    t2.join();
}