#include <iostream>
#include <memory>
#include <string>
#include <vector>
class Animal
{
protected:
    std::string name;

public:
    Animal(std::string some_name) : name(some_name) {}
    Animal() = default;
    virtual ~Animal()
    {
        std::cout << "animal deleted" << std::endl;
    }
    virtual std::string getName() const = 0;
    virtual void speak() const = 0;
    virtual void move() const = 0;
};
class Dog : public Animal
{
private:
public:
    Dog(std::string some_name ) : Animal(std::move(some_name)){}
    Dog(const Dog&) = delete;
    Dog& operator=(const Dog&) = delete;
    ~Dog() override{std::cout << "dog deleted" << std::endl;}
    std::string getName() const override {
        return name;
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
    Cat(std::string some_name ) : Animal(std::move(some_name)){}

    Cat(const Cat&) = delete;
    Cat& operator=(const Cat&) = delete;

    ~Cat() override{std::cout << "cat deleted" << std::endl;}
    std::string getName() const override {
        return name;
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
    virtual ~Robot() = default;
    virtual void charge() const = 0;
};
class RobotDog : public Robot, public Dog
{
private:
public:
    RobotDog(std::string some_name ) : Dog(std::move(some_name)){}

    RobotDog(const RobotDog&) = delete;
    RobotDog& operator=(const RobotDog&) = delete;

    ~RobotDog() override {std::cout << "robotdog deleted" << std::endl;}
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
    animals.push_back(std::make_unique<Dog>("ванек"));
    animals.push_back(std::make_unique<Cat>("санек"));
    animals.push_back(std::make_unique<RobotDog>("дружок"));
    for (const auto &an : animals)
    {
        an->move();
        an->speak();
        std::cout << an->getName() << std::endl;
    }

    return 0;
}