#include <iostream>
#include <string>
#include <map>
#include <unordered_map>
#include <stack>
#include <queue>
#include <algorithm>
// для 1 задания
struct Tree
{
    int val;
    Tree *left;
    Tree *right;
    Tree(int a) : val(a), left(nullptr), right(nullptr) {}
};
Tree *insert(Tree *that_tree, int num)
{
    if (that_tree == nullptr)
        return new Tree(num);

    if (that_tree->val <= num)
    {
        that_tree->right = insert(that_tree->right, num);
    }
    if (that_tree->val > num)
    {
        that_tree->left = insert(that_tree->left, num);
    }
    return that_tree;
}
void inorder(Tree *tree)
{
    if (tree == nullptr)
        return;

    inorder(tree->left);
    std::cout << tree->val << "  ";
    inorder(tree->right);
}
bool search(Tree *tree, int a)
{
    if (tree == nullptr)
        return false;
    if (tree->val == a)
        return true;

    if (a < tree->val)
    {
        return search(tree->left, a);
    }
    if (a > tree->val)
    {
        return search(tree->right, a);
    }
    return false;
}
//______________________________________________
// для 2 задания
void bfs(int vertex, std::vector<std::vector<int>> &graph, std::vector<bool> &visited)
{
    std::queue<int> q;
    
}
void dfs(int vertex, std::vector<std::vector<int>> &graph, std::vector<bool> &visited)
{
    visited[vertex] = true;
    std::cout << vertex << " ";
    for (int under : graph[vertex])
    {
        if (!visited[under])
        {
            dfs(under, graph, visited);
        }
    }
}

int main()
{
    // 1 task
    std::cout << "1 task\n";
    Tree *some_tree = nullptr;
    some_tree = insert(some_tree, 7);
    some_tree = insert(some_tree, 4);
    some_tree = insert(some_tree, 2);
    some_tree = insert(some_tree, 19);
    some_tree = insert(some_tree, 13);
    some_tree = insert(some_tree, 8);
    some_tree = insert(some_tree, 1);
    some_tree = insert(some_tree, 91);
    some_tree = insert(some_tree, 3);
    some_tree = insert(some_tree, 11);
    inorder(some_tree);
    std::cout << std::endl;
    std::cout << "ищем 3: " << search(some_tree, 3) << "  4: " << search(some_tree, 4) << "  100:  " << search(some_tree, 100) << std::endl;
    std::cout << "____________________________________\n";
    std::vector<std::vector<int>> graph;

    return 0;
}