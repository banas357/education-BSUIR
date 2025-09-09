#include <iostream>
using namespace std;

double rec1(double y)
{
	if (y > 1) return y + 1.0 / rec1(y - 1);
	return 1.5;
}

double rec(double x) {
	return 1.0 / rec1(x);
}

double func(double n)
{
	double x=1.5;
	for (int i = 2; i <= n; i++)
	{
		x = i + 1.0 / x;
	}
	return 1.0 / x;
}

int main()
{
	double n;
	cout << "Write natural number\n" << "n = ";
	cin >> n;
	while (true) {
		if (n - (int)n != 0 || n < 1) {
			cout << "This isn't natural number. Try again." << "\nn = ";
			cin >> n;
		}
		else break;
	}
	cout << "Function result: " << func(n) << endl;
	cout << "Recursion result: " << rec(n) << endl;
	return 0;
}