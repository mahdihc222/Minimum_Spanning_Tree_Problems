#include <bits/stdc++.h>
using namespace std;

int minDeletionSize(vector<string> &strs)
{
    int c = 0;
    while (1)
    {
        int violation_col=-1;
        for (int i = 0; i < strs.size() - 1; i++)
        {
            int ind = 0;
            while (ind < min(strs[i].size(), strs[i + 1].size()) && strs[i][ind] == strs[i + 1][ind])
            {
                ind++;
            }
            if (strs[i][ind] > strs[i + 1][ind])
            {
                violation_col = ind;
                break;
            }
        }
        if (violation_col!=-1)
        {
            if (strs[0].empty())
                break;
            c++;
            for (int i = 0; i < strs.size(); i++)
            {
                strs[i].erase(violation_col,1);
            }
        }
        else
        {
            break;
        }
    }
    return c;
}

int main()
{
    vector<string> strs = {"aaa", "aaa", "aaa"};
    cout << minDeletionSize(strs) << endl;
}