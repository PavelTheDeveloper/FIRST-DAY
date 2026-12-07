#include <iostream>
#include <string>
#include <map>
#include <unordered_map>
#include <stack>
#include <queue>
#include <algorithm>
int binary_sort(const std::vector<int> &some_vector, const int &i)
{
    int start{}, finish = some_vector.size() - 1;
    while (start <= finish)
    {
        int mid = start + (finish - start) / 2;

        if (some_vector[mid] == i)
            return mid;
        if (some_vector[mid] < i)
            start = mid + 1;
        else
            finish = mid - 1;
    }
    return -1;
}
int default_sort(const std::vector<int> &some_vector, const int &i)
{
    for (int k{}; k < some_vector.size(); k++)
    {
        if (i == some_vector[k])
            return some_vector[k];
    }
    return -1;
}
bool isValid(const std::string &s)
{
    std::stack<char> st;

    for (char c : s)
    {
        if (c == '(' || c == '{' || c == '[')
        {
            st.push(c);
        }
        else
        {
            if (st.empty())
                return false;

            char top = st.top();
            st.pop();

            if (c == ')' && top != '(')
                return false;
            if (c == '}' && top != '{')
                return false;
            if (c == ']' && top != '[')
                return false;
        }
    }

    return st.empty();
}
int main()
{
    // 1 задание
    // Поиск элемента в std::vector (неотсортированном) n
    // Поиск элемента в отсортированном std::vector (бинарный поиск) log n
    // Вставка в конец std::vector 1
    // Вставка в начало std::vector n
    // Поиск по ключу в std::unordered_map 1
    std::cout << "task 2: \n";
    std::vector<int> vect;
    vect.push_back(7);
    vect.push_back(6);
    vect.push_back(4);
    vect.push_back(2);
    vect.push_back(9);
    vect.push_back(11);
    vect.push_back(12);
    vect.push_back(32);
    vect.push_back(1);
    vect.push_back(3);
    vect.push_back(5);
    std::cout << default_sort(vect, 5) << std::endl;
    std::sort(vect.begin(), vect.end());
    std::cout << binary_sort(vect, 5) << std::endl;
    std::cout << "-------___________--------\n";

    std::cout << "task 3: \n";
    std::cout << "use isValid to check ur stack\n";
    std::cout << "-------___________--------\n";

    std::cout << "task 4: \n";
    std::queue<std::string> ochered;
    ochered.push("Alice");
    ochered.push("John");
    ochered.push("Mary");
    ochered.push("Bob");
    ochered.push("Lycan");
    ochered.push("Peter");
    while (!ochered.empty())
    {
        std::cout << "обслуживается:  " << ochered.front() << std::endl;
        ochered.pop();
    }
    std::cout << "-------___________--------\n";

    std::cout << "task 5: \n";

    std::vector<std::string> some_vector;
    some_vector.push_back("apple");
    some_vector.push_back("cherry");
    some_vector.push_back("apple");
    some_vector.push_back("apple");
    some_vector.push_back("lemon");
    some_vector.push_back("cherry");
    std::unordered_map<std::string, int> mapa;
    for(const auto & n:some_vector){
        mapa[n]++;
    }
    for(const auto& [n, b]:mapa){
        std::cout << n << ":  " << b << std::endl;
    }

    std::cout << "-------___________--------\n";

    std::cout << "task 6: \n";
    std::vector<int> vec{1, 2, 3, 4, 5, 6, 6, 7, 8, 9, 10};
    auto new_end = std::remove_if(vec.begin(), vec.end(), [](int num){return num%2 == 0;});
    vec.erase(new_end, vec.end());
    for(const int & n: vec){
        std::cout << n << "    " << std::endl;
    }

    return 0;
}
