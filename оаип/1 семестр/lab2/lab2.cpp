#include <iostream>
#include <math.h>
using namespace std;

double maxi(double x, double y) //function maxi
{
	return x > y ? x : y;
}

double mini(double i, double j) //function mini
{
	return i < j ? i : j;
}

int main()
{
	double a, d, f, x, y; //vvod dannih
	cout << "x= ";
	cin >> x;
	cout << "y= ";
	cin >> y;
	cout << "a= ";
	cin >> a;

	//proverka na vvod
	if (cin.fail())
	{
		cin.clear();
		cout << endl << "Enter only numbers!!!" << endl;
		return 0;
	}

	double i = x*x;
	double j = y*y;
	if (a > 0)
	{
		cout << "a > 0" << endl << "f = fabs(x - y) + y * (x + sqrt(pow(a, 3))) = ";
		d = x + sqrt(pow(a, 3));
		f = fabs(x - y) + y * d;
	}
	else if (a == 0)
	{
		cout << "f = max(max(x, y), a) = ";
		f = maxi(maxi(x, y), a);
	}
	else // (a < 0)
	{
		cout << "a < 0" << endl << "f = mini(i, j) + a = ";
		f = mini(i, j) + a;
	}

	cout << f << endl;
	return 0;
}
