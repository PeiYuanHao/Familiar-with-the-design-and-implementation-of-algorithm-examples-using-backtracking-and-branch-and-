#include <iostream>
using namespace std;

const int N = 1010;
int n;
int bg[N], ed[N], profit[N];
int best_profit;
bool best_solution[N];
bool current_solution[N];

bool check(int i)
{
     for (int j = 0; j < i; j ++ )
     {
        if (current_solution[j])
        {
            // 检查时间是否重叠
            if (!(bg[i] >= ed[j] || ed[i] <= bg[j]))
            {
                return false;  // 有冲突
            }
        }
    }
    return true;  // 无冲突
}

void backtrack(int i, int current_profit)
{
    if (i == n)
    {
        if (current_profit > best_profit)
        {
            best_profit = current_profit;
            for (int j = 0; j < n; j ++ )
            {
                best_solution[j] = current_solution[j];
            }
        }

        return ;
    }

    // 1. 不选第i个项目
    current_solution[i] = false;
    backtrack(i + 1, current_profit);
    
    // 2. 选第i个项目（如果不冲突）
    if (check(i))
    {
        current_solution[i] = true;
        backtrack(i + 1, current_profit + profit[i]);
    }
}

int main()
{
    cin >> n;
    for (int i = 0; i < n; i ++ )
    {
        cin >> bg[i] >> ed[i] >> profit[i];
    }

    backtrack(0, 0);

    cout << best_profit << endl;
    for (int i = 0; i < n; i ++ )
    {
        if (best_solution[i])
        {
            cout << i + 1 << " ";
        }
    }
    return 0;
}