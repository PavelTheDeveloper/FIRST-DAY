#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <algorithm>
class Animal
{
protected:
    std::string name;
    int age;

public:
    virtual ~Animal()
    {
        std::cout << "animal deleted" << std::endl;
    }
    Animal(const Animal &) = delete;
    Animal &operator=(const Animal &) = delete;
    Animal(std::string some_name, int some_age) : name(some_name), age(some_age) {}
    virtual void makeSound() const = 0;
    virtual void move() const = 0;
    virtual void eat() const = 0;
    virtual std::string getSpecies() const = 0;

    std::string getName() const { return name; }
    int getAge() const { return age; }
    void sleep() const
    {
        std::cout << name << " спит\n";
    }
    void info() const
    {
        std::cout << "имя:   " << getName() << "   возраст:   " << getAge() << std::endl;
    }
};
class Flyable
{
private:
public:
    void fly()
    {
        std::cout << "Летает" << std::endl;
    }
};
class Lion : public Animal
{
private:
    std::string species = "Лев";

public:
    Lion(std::string some_name, int some_age) : Animal(std::move(some_name), some_age) {}
    Lion(const Lion &) = delete;
    Lion &operator=(const Lion &) = delete;
    virtual ~Lion() = default;
    virtual void makeSound() const override
    {
        std::cout << "rrrrr" << std::endl;
    }
    virtual void move() const
    {
        std::cout << "лев вышел на прогулку" << std::endl;
    }
    virtual void eat() const
    {
        std::cout << "лев поел " << std::endl;
    }
    virtual std::string getSpecies() const { return species; }
    void hunt()
    {
        std::cout << "охотится " << std::endl;
    }
};
class Elephant : public Animal
{
private:
    std::string species = "Слон";

public:
    Elephant(const Elephant &) = delete;
    Elephant &operator=(const Elephant &) = delete;
    virtual ~Elephant() = default;
    Elephant(std::string some_name, int some_age) : Animal(std::move(some_name), some_age) {}

    virtual void makeSound() const override
    {
        std::cout << "ыыыы" << std::endl;
    }
    virtual void move() const
    {
        std::cout << "слон вышел на прогулку" << std::endl;
    }
    virtual void eat() const
    {
        std::cout << "слон поел " << std::endl;
    }
    virtual std::string getSpecies() const { return species; }
    void sprayWater()
    {
        std::cout << "слон поливает себя водой" << std::endl;
    }
};
class Penguin : public Animal
{
private:
    std::string species = "Пингвин";

public:
    Penguin(const Penguin &) = delete;
    Penguin &operator=(const Penguin &) = delete;
    virtual ~Penguin() = default;
    Penguin(std::string some_name, int some_age) : Animal(std::move(some_name), some_age) {}

    virtual void makeSound() const override
    {
        std::cout << "пи-пи" << std::endl;
    }
    virtual void move() const
    {
        std::cout << "пингвин вышел на прогулку" << std::endl;
    }
    virtual void eat() const
    {
        std::cout << "пингвин поел " << std::endl;
    }
    virtual std::string getSpecies() const { return species; }
    void swim() const
    {
        std::cout << "пингвин плавает" << std::endl;
    }
};
class Eagle : public Animal, public Flyable
{
private:
    std::string species = "Орел";

public:
    Eagle(const Eagle &) = delete;
    Eagle &operator=(const Eagle &) = delete;
    virtual ~Eagle() = default;
    Eagle(std::string some_name, int some_age) : Animal(std::move(some_name), some_age) {}
    virtual void makeSound() const override
    {
        std::cout << "клекот" << std::endl;
    }
    virtual void move() const
    {
        std::cout << "орел вышел на прогулку" << std::endl;
    }
    virtual void eat() const
    {
        std::cout << "орел поел " << std::endl;
    }
    virtual std::string getSpecies() const { return species; }
};
int main()
{
    std::vector<std::unique_ptr<Animal>> zoo;
    std::vector<Flyable *> flyingAnimals;
    zoo.push_back(std::make_unique<Lion>("Лева", 20));
    zoo.push_back(std::make_unique<Lion>("Львина", 2));
    zoo.push_back(std::make_unique<Elephant>("Слоня", 15));
    zoo.push_back(std::make_unique<Penguin>("Пин", 3));
    zoo.push_back(std::make_unique<Penguin>("Пингви", 10));

    auto eagle = std::make_unique<Eagle>("Гордый", 4);
    flyingAnimals.push_back(eagle.get()); // сохраняем сырой указатель
    zoo.push_back(std::move(eagle));
    for (const auto &an : zoo)
    {
        an->info();
        an->makeSound();
        std::cout << an->getSpecies() << std::endl;
        an->eat();
    }
    std::cout << "животных старше 5 лет:  " << std::count_if(zoo.begin(), zoo.end(), [](const std::unique_ptr<Animal> &an)
                                                             { return an->getAge() > 5; })
              << std::endl;
    auto n = std::find_if(zoo.begin(), zoo.end(), [](const std::unique_ptr<Animal> &an)
                          { return an->getName() == "Гордый"; });
    if (n != zoo.end())
    {
        std::cout << "Найдено животное: " << (*n)->getName()
                  << " (" << (*n)->getSpecies() << ")" << std::endl;
    }
    else
    {
        std::cout << "Животное не найдено\n";
    }
    for (const auto &animal : zoo)
    {
        // Лев
        if (auto *lion = dynamic_cast<Lion *>(animal.get()))
        {
            lion->hunt();
        }
        // Слон
        else if (auto *elephant = dynamic_cast<Elephant *>(animal.get()))
        {
            elephant->sprayWater();
        }
        // Пингвин
        else if (auto *penguin = dynamic_cast<Penguin *>(animal.get()))
        {
            penguin->swim();
        }
    }
    for (auto *flyer : flyingAnimals)
    {
        flyer->fly();
    }

    return 0;
}