#include <iostream>
#include <memory>
#include <string>
#include <vector>

// ==================== Базовый класс Animal ====================
class Animal {
protected:
    std::string name;

public:
    Animal() = default;
    explicit Animal(std::string n) : name(std::move(n)) {}

    // Запрет копирования
    Animal(const Animal&) = delete;
    Animal& operator=(const Animal&) = delete;

    virtual ~Animal() {
        std::cout << "Animal destroyed: " << name << std::endl;
    }

    virtual void speak() const = 0;
    virtual void move() const = 0;
    virtual std::string getName() const = 0;
};

// ==================== Класс Dog ====================
class Dog : public Animal {
public:
    explicit Dog(std::string n = "Dog") : Animal(std::move(n)) {}

    Dog(const Dog&) = delete;
    Dog& operator=(const Dog&) = delete;

    ~Dog() override {
        std::cout << "Dog destroyed\n";
    }

    void speak() const override {
        std::cout << name << " говорит: Гав!\n";
    }

    void move() const override {
        std::cout << name << " бежит\n";
    }

    std::string getName() const override {
        return name;
    }

    void fetch() const {
        std::cout << name << " приносит мячик\n";
    }
};

// ==================== Класс Cat ====================
class Cat : public Animal {
public:
    explicit Cat(std::string n = "Cat") : Animal(std::move(n)) {}

    Cat(const Cat&) = delete;
    Cat& operator=(const Cat&) = delete;

    ~Cat() override {
        std::cout << "Cat destroyed\n";
    }

    void speak() const override {
        std::cout << name << " говорит: Мяу!\n";
    }

    void move() const override {
        std::cout << name << " крадётся\n";
    }

    std::string getName() const override {
        return name;
    }

    void climb() const {
        std::cout << name << " залезает на шкаф\n";
    }
};

// ==================== Интерфейс Robot ====================
class Robot {
public:
    virtual ~Robot() = default;          // важно!
    virtual void charge() const = 0;
};

// ==================== RobotDog (множественное наследование) ====================
class RobotDog : public Dog, public Robot {
public:
    explicit RobotDog(std::string n = "RobotDog") : Dog(std::move(n)) {}

    RobotDog(const RobotDog&) = delete;
    RobotDog& operator=(const RobotDog&) = delete;

    ~RobotDog() override {
        std::cout << "RobotDog destroyed\n";
    }

    void speak() const override {
        std::cout << getName() << " говорит: Робо-гав + *механические звуки*\n";
    }

    void charge() const override {
        std::cout << getName() << " пошёл на зарядку\n";
    }
};

// ==================== main ====================
int main() {
    std::vector<std::unique_ptr<Animal>> animals;

    animals.push_back(std::make_unique<Dog>("Бобик"));
    animals.push_back(std::make_unique<Cat>("Мурка"));
    animals.push_back(std::make_unique<RobotDog>("Робопёс"));

    std::cout << "=== Полиморфизм ===\n";
    for (const auto& animal : animals) {
        animal->speak();
        animal->move();
        std::cout << "Имя: " << animal->getName() << "\n\n";
    }

    // Здесь unique_ptr автоматически вызовут деструкторы в правильном порядке
    std::cout << "=== Уничтожение объектов ===\n";

    return 0;
}