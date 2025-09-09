#include <iostream>
using namespace std;

int main()
{
	int** A; int* B; int N, sum=0, proiz=1;
	cin >> N;
	A = new int*[N];
	B = new int[N];
	for (int i = 0; i < N; i++)
	{
		A[i] = new int[N];
	}
	for (int i = 0; i < N; i++)
	{
		for (int j = 0; j < N; j++)
		{
			cin >> A[i][j];
		}
	}
	for (int i = 0; i < N; i++)
	{
		for (int j = 0; j < N; j++)
		{
			if (A[i][j] < 0)
			{
				sum += A[i][j];
			}
			if (A[i][j] %2 == 0)
			{
				proiz *= A[i][j];
			}
		}
	}
	for (int j = 0; j < N; j++)
	{
		B[j] = 0;
		for (int i = 0; i < N; i++)
		{
			if (A[i][j] % 2 == 0)
			{
				B[j] = 1;
				break;
			}
		}
	}
	for (int i = 0; i < N; i++)
	{
		cout << B[i] << " ";
	}
	for (int i = 0; i < N; i++)
	{
		delete[]A[i];
	}
	delete[]A;
	delete[]B;
	cout << endl << endl << sum << " " << proiz << endl;
	return 0;
}