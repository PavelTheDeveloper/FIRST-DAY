#include <iostream>
#include <vector>
#include<string>
#include<memory>
#include <utility>
void print(std::unique_ptr<int>);
struct B;

struct A {
    std::shared_ptr<B> b_ptr;
    ~A() { std::cout << "A уничтожен\n"; }
};

struct B {
    std::weak_ptr<A> a_ptr;         
    ~B() { std::cout << "B уничтожен\n"; }
};
int main(){
    // 1
    std::unique_ptr<int> a = std::make_unique<int>(100);
    auto b = std::move(a);
    std::cout << "a:  " << a << "  b:  " << *b << std::endl;
    // 2
    std::shared_ptr<std::string> t1 = std::make_shared<std::string>("hello");
    std::cout << t1.use_count() << std::endl;
    std::shared_ptr<std::string> t2 = t1;
    std::cout << t1.use_count() << std::endl;
    std::shared_ptr<std::string> t3 = t1;
    std::cout << t1.use_count() << std::endl;
    // 3 самое важное
    auto c = std::make_shared<A>();
    auto d = std::make_shared<B>();
    c->b_ptr = d;
    d->a_ptr = c;
    // если деструкторы выполнятся будет вывод A уничтожен и B уничтожен


    // 4
    print(std::move(b));
    return 0;
}
void print(std::unique_ptr<int> a){
    std::cout << *a << std::endl;

}