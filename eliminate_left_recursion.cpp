#include <bits/stdc++.h>
using namespace std;
int main()
{
    string ip, op1, op2, temp;
    int sizes[20] = {};
    char c;
    int n;
    cout << "Enter the parent Non-Terminal: ";
    cin >> c;
    ip.push_back(c);
    op1 += ip + "'->";
    ip += "->";
    op2 += ip;
    cout << "Enter the number of productions: ";
    cin >> n;
    if (n <= 0 || n > 20)
    {
        cout << "Invalid number of prouctions!" << endl;
        return 0;
    }
    for (int i = 0; i < n; i++)
    {
        cout << "Enter production " << i + 1 << " : ";
        cin >> temp;
        sizes[i] = temp.size();
        ip += temp;
        if (i != n - 1)
            ip += "|";
    }
    cout << "Production Rule: " << ip << endl;
    bool hasLeftRecursion = false;
    bool hasNonRecursive = false;
    int k = 3;
    for (int i = 0; i < n; i++)
    {
        bool isEpsilon = (ip[k] == '#');
        bool isLeftRecursive = (!isEpsilon && ip[0] == ip[k]);
        if (isLeftRecursive)
        {
            hasLeftRecursion = true;
            cout << "Production" << i + 1 << " has left recursion." << endl;
            // Skip the leading non-terminal, take rest of the production (alpha)
            for (int l = k + 1; l < k + sizes[i]; l++)
                op1.push_back(ip[l]);
            op1.push_back(ip[0]);
            op1.push_back(ip[0]);
            op1 += "|";
        }
        else
        {
            hasNonRecursive = true;
            cout << "Production " << i + 1 << " does not have left recursion." << endl;
            if (!isEpsilon)
            {
                for (int j = k; j < k + sizes[i]; j++)
                    op2.push_back(ip[j]);
                op2.push_back(ip[0]);
                op2 += "'|";
            }
            else
            {
                op2.push_back(ip[0]);
                op2 += "'|";
            }
        }
        // move k to the start of the next production (skip the ')
        k = k + sizes[i] + 1;
    }
    // remove tralling '|' from op2 if present
    if (!op2.empty() && op2.back() == '|')
        op2.pop_back();
    op1 += "#";
    if (!hasNonRecursive)
        cout << "\nWarning: All production are left-recursive! Elimination not possible in this form,\n"
             << endl;
    cout << "\nFinal Grammar (after removing left recursion):" << endl;
    if (hasLeftRecursion)
    {
        cout << op2 << endl;
        cout << op1 << endl;
    }
    else
    {
        cout << "No left recursion" << endl;
    }

    return 0;
}