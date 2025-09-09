#include <iostream>
#include <math.h>
using namespace std;

int main()
{
	setlocale(LC_ALL, "RU");
	double a, b, c, d, f, x, y, z;
	//vvod peremennih
	cout << "x= ";
	cin >> x;
	cout << "y= ";
	cin >> y;
	cout << "z= ";
	cin >> z;
	a = 1 + sin(z) * sin(z) / sqrt(x + y);
	f = exp(fabs(x - y)) + x / 2;
	//proverka
	if ((x + y)<=0 || f==0)
	{
		cout << "(x+y) не может быть равен или меньше 0 и знаменатель крайней дроби не может равняться 0, посмотри внимательно задание!!!";
		return 0;
	}
	//podschet
	c = fabs(x - y) * a / f;
	d = pow(y, pow(fabs(x), 1 / 3.));
	b = d + pow(cos(y), 3) * c;
	//resultat
	cout << "b= " << b << endl;
	return 0;
}