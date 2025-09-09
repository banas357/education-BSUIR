#include <iostream>
using namespace std;

int main()
{
    char a[1000]; int i=0, k, j, slova=0;
    cout << "Write a string:\n";
    cin.getline(a, 1000);
    while(a[i] != '\0')
    {
        if ((a[i] == ' ' && a[i+1] != ' ') || (a[i] != ' ' && slova<1))
        {
            slova++;
            k = 0;
            j = i+1;
            while(a[j] != ' ' && a[j] != '\0')
            {
                k++; j++;
            }
            a[i + (k+1)/ 2] = '-';
        }
        i++;
    }
    /*for (int i = 100; i > 10; i--)
        a[i + 2] = a[i];*/
    cout << a;
    return 0;
}
