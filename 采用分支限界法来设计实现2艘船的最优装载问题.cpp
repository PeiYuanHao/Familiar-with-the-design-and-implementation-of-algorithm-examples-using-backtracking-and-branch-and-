#include <iostream>
using namespace std;

const int N = 1010;
int c1, c2, n;
int w[N];
int best_load;
bool best_solution[N];
bool current_solution[N];

void backtrack(int i, int current_load)
{
    // 如果已经考虑完所有集装箱
    if (i == n)
    {
        if (current_load <= c1 && current_load > best_load)
        {
            best_load = current_load;
            for (int j = 0; j < n; j ++ )
            {
                best_solution[j] = current_solution[j];
            }
        }

        return ;
    }

    // 1. 不将第i个集装箱装到第一艘船
    current_solution[i] = false;
    backtrack(i + 1, current_load);
    
    // 2. 将第i个集装箱装到第一艘船（如果不超重）
    if (current_load + w[i] <= c1)
    {
        current_solution[i] = true;
        backtrack(i + 1, current_load + w[i]);
    }
}

int main()
{
    cin >> c1 >> c2 >> n;
    for (int i = 0; i < n; i ++ )
    {
        cin >> w[i];
    }

    backtrack(0, 0);

    for (int i = 0; i < n; i ++ )
    {
        if (best_solution[i])
        {
            cout << i + 1 << " ";
        }
    }
    cout << endl << best_load << endl;

    int res = 0;
    for (int i = 0; i < n; i ++ )
    {
        if (!best_solution[i])
        {
            cout << i + 1 << " ";
            res += w[i];
        }
    }
    cout << endl << res << endl;
    return 0;
}