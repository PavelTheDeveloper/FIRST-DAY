#include <iostream>
#include <memory>
#include <string>
class Animal
{
private:
    std::string name;

public:
    Animal(std::string any_name) : name(any_name) {}
    Animal() = default;
    virtual ~Animal()
    {
        std::cout << "animal deleted" << std::endl;
    }
    virtual void speak() const = 0;
};
class Dog : public Animal
{
private:
public:
    ~Dog() override
    {
        std::cout << "dog deleted" << std::endl;
    }
    virtual void speak() const override { std::cout << "гав" << std::endl; }
};
class Cat : public Animal
{
private:
public:
    ~Cat() override
    {
        std::cout << "cat deleted" << std::endl;
    }
    virtual void speak() const override { std::cout << "мяу" << std::endl; }
};
int main()
{
    std::unique_ptr<Animal> dog = std::make_unique<Dog>();
    auto cat = std::make_unique<Cat>();
    dog->speak();
    cat->speak();
    return 0;
}