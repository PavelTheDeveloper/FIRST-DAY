#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
struct Activity
{
    int start;
    int end;
    int index;
};
void task4(std::vector<Activity> &vec)
{
    std::sort(vec.begin(), vec.end(), [](const Activity &a, const Activity &b)
              { return a.end < b.end; });
}
struct Node
{
    int val;
    Node *left;
    Node *right;
    Node(int a) : val(a), left(nullptr), right(nullptr) {}
};
Node *insert(Node *node, int a)
{
    if (node == nullptr)
        return new Node(a);

    if (a >= node->val)
    {
        node->right = insert(node->right, a);
    }
    if (a < node->val)
    {
        node->left = insert(node->left, a);
    }
    return node;
}
bool search(Node *node, int a)
{
    if (node == nullptr)
        return false;
    if (node->val == a)
        return true;

    if (a > node->val)
    {
        return search(node->right, a);
    }
    if (a < node->val)
    {
        return search(node->left, a);
    }
    return false;
}
void inorder(Node *node)
{
    if (node == nullptr)
    {
        return;
    }

    inorder(node->left);
    std::cout << node->val << "  ";
    inorder(node->right);
}
void dfs(int vertex, std::vector<std::vector<int>> &graph, std::vector<bool> &visited)
{
    visited[vertex] = true;
    std::cout << vertex << " ";
    for (int near : graph[vertex])
    {
        if (!visited[near])
        {
            dfs(near, graph, visited);
        }
    }
}
void bfs(int start, std::vector<std::vector<int>> &graph, std::vector<bool> &visited)
{
    std::queue<int> que;
    que.push(start);
    visited[start] = true;

    while (!que.empty())
    {
        int a = que.front();
        std::cout << que.front() << "  ";
        que.pop();
        for (int t : graph[a])
        {
            if (!visited[t])
            {
                visited[t] = true;
                que.push(t);
            }
        }
    }
}
int count_ways_rec(int n)
{
    int count = 0;
    if (n < 0)
        return 0;
    if (n == 0)
        return 1;
    count += count_ways_rec(n - 1);
    count += count_ways_rec(n - 2);
    return count;
}
int count_ways_dyn(int n)
{
    

    std::vector<int> dp(n + 1);
    dp[0] = 1;
    dp[1] = 1;

    for (int i = 2; i <= n; i++)
    {
        dp[i] = dp[i - 1] + dp[i - 2];
    }
    return dp[n];
}
