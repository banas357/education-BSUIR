#include<iostream>
using namespace std;
int main()
{
	double* A, *a; int N, j=1, sum = 0;
	cin >> N;
	A = new double[N];
	a = new double[N];
	for (int i = 0; i < N; i++)
	{
		cin >> A[i];
	}
	/*for (int i = 0; i < N; i++)
	{
		if (A[i] > 0)
		{
			sum += A[i];
		}
		if (A[i] < 0)
		{
			A[i] += 4;
		}
	}*/
	a[0] = A[0];
	for (int i = 1; i < N-1; i++)
	{
		if (A[i - 1] + A[i + 1] <= 12)
		{
			a[j] = A[i];
			j++;
		}
	}
	a[j] = A[N - 1];
	/*for (int i = 0; i < N; i++)
	{
		cout << A[i] << " ";
	}*/
	for (int i = 0; i <= j; i++)
	{
		cout << a[i] << " ";
	}
	cout << endl << sum << endl;
	delete[]A;
	delete[]a;
	return 0;
}