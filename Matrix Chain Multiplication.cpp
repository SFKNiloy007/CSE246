#include <iostream>
#include <climits>
#include <iomanip>
using namespace std;

int split[31][31];

void printParens(int i, int j)
{
    if (i == j)
    {
        cout << "M" << i;
    }
    else
    {
        cout << "(";
        printParens(i, split[i][j]);
        printParens(split[i][j] + 1, j);
        cout << ")";
    }
}

int matrixChainMultiplication(int dim[], int n)
{
    int dp[31][31] = {0};

    for (int l = 2; l <= n; l++)
    {

        for (int i = 1; i <= n - l + 1; i++)
        {
            int j = i + l - 1;
            dp[i][j] = INT_MAX;

            for (int k = i; k < j; k++)
            {
                int cost = dp[i][k] + dp[k + 1][j] + dim[i - 1] * dim[k] * dim[j];

                if (cost < dp[i][j])
                {
                    dp[i][j] = cost;
                    split[i][j] = k;
                }
            }
        }
    }

    return dp[1][n];
}

int main()
{
    int n;
    cout << "Enter total number of matrices: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Invalid number of matrices!" << endl;
        return 0;
    }
    if (n == 1)
    {
        cout << "Only one matrix, no multiplication needed!" << endl;
        return 0;
    }

    int dim[31];

    cout << "Enter rows and columns of Matrix 1: ";
    cin >> dim[0] >> dim[1];

    for (int i = 2; i <= n; i++)
    {
        cout << "Enter columns of Matrix " << i << ": ";
        cin >> dim[i];
    }

    int result = matrixChainMultiplication(dim, n);

    cout << "\nMinimum Scalar Multiplications: " << result << endl;
    cout << "Optimal Parenthesization: ";
    printParens(1, n);
    cout << endl;

    return 0;
}
