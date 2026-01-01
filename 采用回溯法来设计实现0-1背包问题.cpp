#include <iostream>
using namespace std;

const int N = 1010;
int n, V;
int v[N], w[N];
int best_v;
bool best_solution[N];
bool current_solution[N];

void backtrack(int i, int current_w, int current_v)
{
    //如果已经考虑完所有物品
    if (i == n)
    {
        if (current_w <= V && current_v > best_v)
        {
            best_v = current_v;
            for (int j = 0; j < n; j ++ )
            {
                best_solution[j] = current_solution[j];
            }
        }
        return ;
    }

    // 1. 不装第i个物品
    current_solution[i] = false;
    backtrack(i + 1, current_w, current_v);
    
    // 2. 装第i个物品（如果能装下）
    if (current_w + w[i] <= V)
    {
        current_solution[i] = true;
        backtrack(i + 1, current_w + w[i], current_v + v[i]);
    }
}

int main()
{
    cin >> n >> V;
    for (int i = 0; i < n; i ++ )
    {
        cin >> v[i];
    }

    for (int i = 0; i < n; i ++ )
    {
        cin >> w[i];
    }

    backtrack(0, 0, 0);

    cout << best_v << endl;
    for (int i = 0; i < n; i ++ )
    {
        if (best_solution[i])
        {
            cout << i + 1 << " ";
        }
    }

    return 0;
}