#include<bits/stdc++.h>
using namespace std;

int numProductions;
string productionSet[20];

//----------------------------------------------------
// Add character only if it is not already present
//----------------------------------------------------
void addToResultSet(string &result, char value)
{
    if (result.find(value) == string::npos)
    {
        result += value;
    }
}

//----------------------------------------------------
// Recursive evaluation of the FIRST set for symbol 'c'
//----------------------------------------------------
void FIRST(string &result, char c)
{
    // If terminal, add to result set and return
    if (!isupper(c))
    {
        addToResultSet(result, c);
        return;
    }

    // Check every production
    for (int i = 0; i < numProductions; i++)
    {
        // Production belongs to the non-terminal under investigation
        if (productionSet[i][0] == c)
        {
            // Case: X -> $
            if (productionSet[i][2] == '$')
            {
                addToResultSet(result, '$');
            }
            else
            {
                int j = 2;
                while (productionSet[i][j] != '\0')
                {
                    string subResult = "";
                    bool foundEpsilon = false;

                    // Recursive call on the j-th symbol of the RHS
                    FIRST(subResult, productionSet[i][j]);

                    // Add all symbols except epsilon from FIRST(subResult) to result
                    for (char ch : subResult)
                    {
                        if (ch != '$')
                        {
                            addToResultSet(result, ch);
                        }
                    }

                    // Check if epsilon is part of FIRST(subResult)
                    if (subResult.find('$') != string::npos)
                    {
                        foundEpsilon = true;
                    }

                    // If epsilon is not found in the FIRST of current symbol,
                    // we stop evaluating further symbols in this production
                    if (!foundEpsilon)
                    {
                        break;
                    }

                    // If we reached the end of the production and all symbols had epsilon
                    if (productionSet[i][j + 1] == '\0' && foundEpsilon)
                    {
                        addToResultSet(result, '$');
                    }

                    j++;
                }
            }
        }
    }
}

//----------------------------------------------------
// Main execution block
//----------------------------------------------------
int main()
{
    char choice;
    char symbol;
    string result;

    cout << "Enter number of productions: ";
    cin >> numProductions;

    for (int i = 0; i < numProductions; i++)
    {
        cout << "Enter production " << i + 1 << ": ";
        cin >> productionSet[i];
    }

    do
    {
        cout << "\nFind FIRST of: ";
        cin >> symbol;

        result.clear();
        FIRST(result, symbol);

        cout << "FIRST(" << symbol << ") = { ";
        for (char ch : result)
        {
            cout << ch << " ";
        }
        cout << "}" << endl;

        cout << "\nContinue (y/n)? ";
        cin >> choice;

    } while (choice == 'y' || choice == 'Y');

    return 0;
}