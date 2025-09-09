#include <iostream>
#include <math.h>
#include <iomanip>
using namespace std;

int main()
{
	double a, b, h, n, x, S, Y, r, mod;
	a = .1; b = 1.; h = .1; // работающий пример
	cout << "a = ";
	cout << a << endl;
	//cin >> a;
	cout << "b = ";
	cout << b << endl;
	//cin >> b;
	cout << "h = ";
	cout << h << endl;
	//cin >> h;
	cout << fixed << setprecision(10);
	cout << endl << "      x      " << "|" << "      Y     " << "|" << "     S      "
		<< "|" << "|S(x) - Y(x)|" << "|" << "n" << endl;
	cout << "--------------------------------------------------------" << endl;
	for (x = a; x <= b + h/2; x += h)
	{
		Y = (x * x / 4 + x / 2 + 1) * exp(x/2);
		S = 1;
		r = 1;
		for (int k = 1; fabs(S - Y) >= 0.001; k++)
		{
			r *= x / 2 / k;
			S += (k * k + 1) * r;
			n = k;
		}
		mod = fabs(S - Y);
		cout << "|" << x << "|" << Y << "|" << S << "|" << mod << " |";
		cout << fixed << setprecision(0);
		cout << n << "|" << endl;
		cout << fixed << setprecision(10);
		cout << "--------------------------------------------------------" << endl;
	}
	return 0;
}