#include <thread>
#include <mutex>
#include <atomic>
#include <chrono>
#include <vector>
#include <iostream>
#include <future>

void potoc(std::promise<std::string> s){
    std::this_thread::sleep_for(std::chrono::seconds(2));
    s.set_value("привет из потока");

}
int fuctorial(int i){
    int s = 1;
    for(int k{1}; k <= i; k++){
        s = s*k;
    }
    std::this_thread::sleep_for(std::chrono::seconds(3));

    return s;
}

int main(){
    
    std::future<int> res1 = std::async(std::launch::async , fuctorial , 7);
    std::future<int> res2 = std::async(std::launch::async , fuctorial , 5);
    std::cout << "wait\n" << "res1: "<<res1.get() << "   res2: " << res2.get() << std::endl;
    std::cout << "_________________________________\n";

    std::promise<std::string> str;
    std::future<std::string> str1 = str.get_future();
    std::thread l(potoc , std::move(str));
    std::cout << "str1: " << str1.get() << std::endl;
    l.join();
    std::cout << "_________________________________\n";

    

    return 0;
}