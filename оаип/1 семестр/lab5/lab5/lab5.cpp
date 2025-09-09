#include <iostream>
using namespace std;

int main()
{
    double **a, n;
    cout << "n = ";
    cin >> n;
    a = new double *[n];
    for (int i = 0; i < n; i++)
    {
        a[i] = new double[n];
        for (int j = 0; j < n; j++)
            cin >> a[i][j];
    }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
        {
            if (i == j)
                continue;
            if (a[i][j] > a[j][j])
                a[i][j] = 1;
            else
                a[i][j] = 0;
        }
    for (int i = 0; i < n; i++)
        a[i][i] = 0;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            cout << a[i][j] << " ";
        cout << endl;
    }
    for (int i = 0; i < n; i++)
        delete []a[i];
    delete[]a;
    return 0;
}
