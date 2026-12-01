#include <iostream>
#include <memory>
#include <string>
#include <vector>
class Animal
{
private:
    std::string name;

public:
    Animal(std::string some_name) : name(some_name) {}
    Animal() = default;
    virtual ~Animal()
    {
        std::cout << "animal deleted" << std::endl;
    }
    virtual std::string getNmae() const { return name; }
    virtual void speak() const = 0;
    virtual void move() const = 0;
};
class Dog : public Animal
{
private:
public:
    Dog(const Dog&) = delete;
    ~Dog()
    {
        std::cout << "dog deleted" << std::endl;
    }
    virtual void speak() const override
    {
        std::cout << "гав" << std::endl;
    }
    void fetch() const
    {
        std::cout << "тащит мячик" << std::endl;
    }
    virtual void move() const final
    {
        std::cout << "пошел гулять" << std::endl;
    }
};
class Cat : public Animal
{
private:
public:
    Cat(const Cat&) = delete;

    ~Cat()
    {
        std::cout << "cat deleted" << std::endl;
    }
    virtual void speak() const final
    {
        std::cout << "мяу" << std::endl;
    }
    void climb() const
    {
        std::cout << "залез на шкаф" << std::endl;
    }
    virtual void move() const final
    {
        std::cout << "пошел спать" << std::endl;
    }
};
class Robot
{
private:
public:
    virtual void charge() const = 0;
};
class RobotDog : public Robot, public Dog
{
private:
public:
    RobotDog(const RobotDog&) = delete;

    ~RobotDog()
    {
        std::cout << "robotdog deleted" << std::endl;
    }
    virtual void charge() const final
    {
        std::cout << "пошел на зарядку" << std::endl;
    }
    virtual void speak() const final
    {
        std::cout << "Робо-гав + *механические звуки*" << std::endl;
    }
};

int main()
{
    std::vector<std::unique_ptr<Animal>> animals;
    animals.push_back(std::make_unique<Dog>());
    animals.push_back(std::make_unique<Cat>());
    animals.push_back(std::make_unique<RobotDog>());
    for (const auto &an : animals)
    {
        an->move();
        an->speak();
    }

    return 0;
}