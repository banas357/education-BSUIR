#include <iostream>
#include <math.h>
using namespace std;

int main()
{
	double y, rec, s, N = 1100, a = 0.3, b = 1.7, c = 0.093;
	for (double x = a; x < b + .000001; x += c)
	{
		rec = 1;
		s = 0;
		y = 2 * (cos(x)*cos(x) - 1);
		for (int m = 1; m < 1101; m++)
		{
			rec *= -(4 * x * x) / ((2 * m)*(2 *m - 1));
			s += rec;
		}
		cout << y << "   " << s << endl;
	}
	return 0;
}