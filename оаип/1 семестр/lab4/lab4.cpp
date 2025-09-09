#include <iostream>
#include <math.h>
using namespace std;

int main()
{
    setlocale(LC_ALL, "RU");
    int N, k;
    int a[100];
    cout << "N = ";
    cin >> N;
    if (N == 0)
    {
        cout << "\nКвадрат разряда числа: 0\n";
        return 0;
    }
    else
    {
        cout << "Разряды числа:\n";
        if (N >= 0)
        {
            for (int i = 0; 0 < N; i++)
            {
                a[i] = N % 10;
                N /= 10;
                cout << a[i] << " ";
                k = i;
            }
        }
        else
        {
            N *= -1;
            for (int i = 0; 0 < N; i++)
            {
                a[i] = N % 10 * (-1);
                N /= 10;
                cout << a[i] << " ";
                k = i;
            }
        }
        cout << "\nКвадраты разрядов числа:\n";
        for (int i = 0; i <= k; i++)
        {
            cout << a[i] * a[i] << "   ";
        }
        cout << endl;
        return 0;
    }
}
