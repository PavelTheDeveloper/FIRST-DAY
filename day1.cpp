#include <iostream>
#include <vector>
#include <string>
enum class Color
{
    Red,
    Green,
    Blue
};
struct Point
{
    int x;
    int y;
};
constexpr int square(int a) { return a * a; }
using Points = std::vector<Point>;
int main()
{
    auto b = nullptr;
    constexpr int a = square(5);
    constexpr int v = square(6);


    Points arr;
    arr.push_back({1, 2});
    arr.push_back({3, 4});
    arr.push_back({5, 6});
    for (const auto &[x, y] : arr)
    {
        std::cout << "x = " << x << "   y =" << y << std::endl;
    }

    return 0;
}
std::string Color_check(Color a)
{
    switch (a)
    {
    case Color::Blue:
        return "голубой";
        break;
    case Color::Red:
        return "красный";
        break;
    case Color::Green:
        return "зеленый";
        break;

    default:
        return "цвет не поддерживается";
        break;
    }
}