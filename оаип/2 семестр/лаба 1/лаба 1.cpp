#include <iostream>
using namespace std;


//var 11
//double rec1(double y)
//{
//	if (y > 1) return y + 1.0 / rec1(y - 1);
//	return 1.5;
//}
//
//double rec(double x) {
//	return 1.0 / rec1(x);
//}
//
//double func(double n)
//{
//	double x = 1.5;
//	for (int i = 2; i <= n; i++)
//	{
//		x = i + 1.0 / x;
//	}
//	return 1.0 / x;
//}
//
//int main()
//{
//	int n;
//	cout << "Write natural number\n" << "n = ";
//	cin >> n;
//	cout << "Function result: " << func(n) << endl;
//	cout << "Recursion result: " << rec(n) << endl;
//	return 0;
//}


//Var 2
int binary_search_recursive(int* arr, int target, int left, int right) 
{
    if (arr[right] < target || arr[left] > target)
    {
        return -1;
    }
    int mid = (left + right) / 2;
    if (right == left && arr[left] != target)
    {
        return -1;
    }
    if (arr[mid] == target)
    {
        return mid+1;
    }
    else if (arr[mid] < target)
    {
        binary_search_recursive(arr, target, mid + 1, right);
    }
    else
    {
        binary_search_recursive(arr, target, left, mid);
    }
}

void sort(int* arr, int size)//bubble
{
    int k;
    for (int i = 1; i < size; i++)
    {
        if (arr[i] < arr[i - 1])
        {
            for (int j = i; j > 0; j--)
            {
                if (arr[j] < arr[j - 1])
                {
                    k = arr[j - 1];
                    arr[j - 1] = arr[j];
                    arr[j] = k;
                }
            }
        }
    }
}

int binary_search(int* arr, int target, int left, int right)
{
    if (arr[right] < target || arr[left] > target)
    {
        return -1;
    }
    int mid = (left + right) / 2;
    while(right != left && arr[mid] != target)
    {
        if (arr[mid] < target)
        {
            left = mid + 1;
        }
        else if (arr[mid] > target)
        {
            right = mid;
        }
        mid = (left + right) / 2;
    }
    if (arr[mid] == target)
    {
        return mid + 1;
    }
    else
    {
        return -1;
    }
}

int main()
{
    int* a; int target, n, m, amount;
    cout << "Your target: ";
    cin >> target;
    cout << "Write amount of number: ";
    cin >> amount;
    cout << "Write numbers: ";
    a = new int[amount];
    for (int i = 0; i < amount; i++)
    {
        cin >> a[i];
    }
    sort(a, amount);
    cout << "Sort numbers: ";
    for (int i = 0; i < amount; i++)
    {
        cout << a[i] << ' ';
    }
    n = binary_search_recursive(a, target, 0, amount-1);
    m = binary_search(a, target, 0, amount - 1);
    cout << "\nNumber of target by recursive function: " << n;
    cout << "\nNumber of target by function: " << m << endl;
    delete[]a;
    return 0;
}