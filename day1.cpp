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
std::string Color_check(Color a)
{
    switch (a)
    {
    case Color::Blue:
        return "голубой";
    case Color::Red:
        return "красный";
    case Color::Green:
        return "зеленый";

    default:
        return "цвет не поддерживается";
    }
}
constexpr int square(int a) { return a * a; }
using Points = std::vector<Point>;
int main()
{
    auto c = {Color::Green};
    auto* b = &c;
    constexpr int a = square(5);
    constexpr int v = square(6);
    auto s = Color_check(Color::Blue);
    std::cout << s << std::endl;
    b = nullptr;
    Points arr;
    arr.push_back({1, 2});
    arr.push_back({3, 4});
    arr.push_back({5, 6});
    for (const auto &[x, y] : arr)
    {
        std::cout << "x = " << x << ", y = " << y << std::endl;
    }

    return 0;
}
