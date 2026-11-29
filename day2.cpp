#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <unordered_map>
#include <algorithm>

int main()
{
    // 1 - 3
    std::vector<int> arr;
    arr.push_back(1);
    arr.push_back(1);
    arr.push_back(2);
    arr.push_back(1);
    arr.push_back(3);
    std::sort(arr.begin(), arr.end());
    for (const auto &n : arr)
    {
        std::cout << n << "   "; // проверка сортировки
    }
    std::cout << std::endl
              << std::count(arr.begin(), arr.end(), 1) << std::endl; // подсчет единиц в векторе

    // 4 - 5
    std::map<std::string, int> person;
    person["Kate"] = 21;
    person["John"] = 29;
    person["Lina"] = 17;
    std::unordered_map<std::string, int> person1;
    person1["Kate"] = 21;
    person1["John"] = 29;
    person1["Lina"] = 17;
    for (const auto &[name, year] : person)
    {
        std::cout << name << "   " << year << std::endl;
    }
    std::cout << "для unordered_map:" << std::endl;
    for (const auto &[name, year] : person1)
    {
        std::cout << name << "   " << year << std::endl;
    }

    // 6
    auto print{[](const std::string &text)
               { std::cout << text << std::endl; }};
    print("hello");
    auto square{[](const int &a)
                { return a * a; }};
    int b = square(3);
    auto sortirovshik{[](std::vector<int> &ARR)
                      { std::sort(ARR.begin(), ARR.end()); }};
    arr.push_back(2);
    sortirovshik(arr);
    return 0;
}