#include <iostream>
using namespace std;

//void semerki_out(int* arr, int N)
//{
//	for (int i = N - 1; i > N - 5; i--)
//	{
//		arr[i] = 7;
//	}
//	for (int i = 0; i < N; i++)
//	{
//		cout << arr[i] << " ";
//	}
//}

static void min_max(int* arr, int N)
{
	int mi = 100, int ma = 0;
	for (int i = 0; i < N; i++)
	{
		if (arr[i] <= mi)
		{
			mi = arr[i];
		}
		if (arr[i] >= ma)
		{
			ma = arr[i];
		}
	}
	cout << "min = " << mi << endl;
	cout << "max = " << ma << endl;
}

int main()
{
	int* arr; int n;
	cin >> n;
	arr = new int[n];
	for (int i = 0; i < n; i++)
	{
		cin >> arr[i];
	}
	min_max(arr, n);
	/*semerki_out(arr, n);*/
	delete[] arr;
	return 0;
}

//int most_numb(int* arr, int N)
//{
//	int numbs[1000]; int max_numb = 0, numb = 0;
//	for (int i = 0; i < 1000; i++)
//	{
//		numbs[i] = 0;
//	}
//	for (int i = 0; i < N; i++)
//	{
//		numbs[arr[i]]++;
//	}
//	for (int i = 0; i < 1000; i++)
//	{
//		if (numbs[i] >= max_numb)
//		{
//			numb = i;
//		}
//	}
//	return numb;
//}