#include <iostream>
using namespace std;

int main()
{
	//probeli
	char str[1000]; int i = 0, j;
	cin.getline(str, 1000);
	while (str[i] != '\0')
	{
		if ((str[i] == ' ' && (str[i + 1] == ' ' || str[i + 1] == '\0')) || str[0] == ' ')
		{
			j = i;
			while (str[j] != '\0')
			{
				str[j] = str[j + 1];
				j++;
			}
			i--;
		}
		i++;
	}
	cout << str << endl;
	//www
	i = 0;
	while (str[i] != '\0')
	{
		if (str[i] != ' ' && str[i] != '\0')
		{
			j = i;
			while(str[j] != ' ' && str[j] != '\0')
			{
				j++;
			}
			for (int k = i; k < j; k++)
			{
				if (str[k] == 'w' && str[k + 1] == 'w' && str[k + 2] == 'w')
				{
					for (int m = i; m < j; m++)
					{
						cout << str[m];
					}
					cout << " ";
					break;
				}
			}
			i = j;
		}
		else
			i++;
	}
	cout << endl;
	//1 != last && 2 == 3
	i = 0;
	while (str[i] != '\0')
	{
		if (str[i] != ' ' && str[i] != '\0')
		{
			j = i;
			while (str[j] != ' ' && str[j] != '\0')
			{
				j++;
			}
			if(j-i > 2)
			{
				if (str[i] != str[j-1] && str[i+1] == str[i+2])
				{
					for (int m = i; m < j; m++)
					{
						cout << str[m];
					}
					cout << " ";
				}
			}
			i = j;
		}
		else
			i++;
	}
	cout << endl;
	return 0;
}