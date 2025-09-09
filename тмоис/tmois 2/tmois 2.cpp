#include <iostream>
#include <vector>
using namespace std;

int main()
{
    system("chcp 1251");
    int sizeA, sizeB, a;
    cout << "!!!(Область определения, область значений и универсум принадлежат интервалу от 1 до 100)!!!";
    cout << "\nВведите можность множества А: ";
    cin >> sizeA;
    vector<int> A(sizeA);
    cout << "Введите можность множества B: ";
    cin >> sizeB;
    vector<int> B(sizeB);

    cout << "Как создать множества:\n 1 - перечислением элементов    2 - высказыванием: ";
    cin >> a;
    switch (a)
    {
    case 1:
        cout << "Введите элементы множества А через Enter (его элементами могут быть только числа от 1 до 100): ";
        for (int i = 0; i < sizeA; i++)
            cin >> A[i];
        cout << "Введите элементы множества B через Enter (его элементами могут быть только числа от 1 до 100): ";
        for (int i = 0; i < sizeB; i++)
            cin >> B[i];
        break;
    case 2: default:
        cout << "Элементы A: ";
        for (int i = 0; i < sizeA; i++)
        {
            A[i] = i * i + 2 * i + 2;
            cout << A[i] << " ";
        }
        cout << "\nЭлементы B: ";
        for (int i = 0; i < sizeB; i++)
        {
            B[i] = fabs(i * i - 4) + 1;
            cout << B[i] << " ";
        }
        break;
    }

    for (int i = 0; i < sizeA; i++)
    {
        if (A[i] < 1 || A[i]>100)//если элемент не принадлежит универсуму, то выполняем следующее
        {
            cout << "Элементами А могут быть только числа от 1 до 100!!! Попробуй еще раз!" << endl;
            return 0;//заканчиваем программу
        }
        for (int j = 0; j < i; j++)//делаем перебор элементов стоящих до данного
        {
            if (A[j] == A[i])//если выполняется равенство
            {
                cout << "Нельзя вводить одинаковые элементы в множество А!" << endl;//запрещаем вводить одинаковые элементы
                return 0;
            }
        }
    }

    for (int i = 0; i < sizeB; i++)
    {
        if (B[i] < 1 || B[i]>100)//если элемент не принадлежит универсуму, то выполняем следующее
        {
            cout << "Элементами B могут быть только числа от 1 до 100!!! Попробуй еще раз!" << endl;
            return 0;//заканчиваем программу
        }
        for (int j = 0; j < i; j++)//делаем перебор элементов стоящих до данного
        {
            if (B[j] == B[i])//если выполняется равенство
            {
                cout << "Нельзя вводить одинаковые элементы в множество B!" << endl;//запрещаем вводить одинаковые элементы
                return 0;
            }
        }
    }


    //ДЕКАРТОВЫ ПРОИЗВЕДЕНИЯ
    //AxB
    vector<vector<int>>AB;
    vector<int>pust(2);
    cout << "\nДекартово произведение АxВ: ";
    for (int i = 0; i < sizeA; i++)
    {
        for (int j = 0; j < sizeB; j++)
        {
            cout << "<" << A[i] << ", " << B[j] << "> ";
            pust[0] = A[i];
            pust[1] = B[j];
            AB.push_back(pust);
        }
    }

    //BxA
    cout << "\nДекартово произведение ВxА: ";
    for (int i = 0; i < sizeB; i++)
    {
        for (int j = 0; j < sizeA; j++)
        {
            cout << "<" << B[i] << ", " << A[j] << "> ";
        }
    }


    //ИНВЕРСИЯ
    cout << "\nИнверсия АxВ: ";
    for (auto item : AB)
    {
        cout << "<" << item[1] << ", " << item[0] << "> ";
    }


    //ПРОЕКЦИИ
    //Проекция на ось х
    cout << "\nПроекция АхВ на ось x: ";
    for (int i = 0;i < AB.size();i++)
    {
        for (int j = i + 1;j < AB.size();j++)
        {
            if (AB[i][0] == AB[j][0])
            {
                break;
            }
            else if (j == AB.size() - 1)
            {
                cout << AB[i][0] << " ";
            }
        }
    }
    cout << AB[AB.size() - 1][0];

    //Проекция на ось y
    cout << "\nПроекция АхВ на ось y: ";
    for (int i = 0;i < AB.size();i++)
    {
        for (int j = i + 1;j < AB.size();j++)
        {
            if (AB[i][1] == AB[j][1])
            {
                break;
            }
            else if (j == AB.size() - 1)
            {
                cout << AB[i][1] << " ";
            }
        }
    }
    cout << AB[AB.size() - 1][1];


    //КОМПОЗИЦИЯ МНОЖЕСТВ
    vector<int>C(5);
    vector<int>D(5);
    cout << "\nДля композиции сделаем еще одно декартово произведение СхD, у которого элементы множества С зададим формулой: fabs(i*i - 6); а D: i*i + 3*i + 1(мощности C и D равны 5)";
    cout << "\nТогда декартово произведение CxD: ";
    for (int i = 0; i < 5; i++)
    {
        D[i] = i * i + 3 * i + 1;
    }
    for (int i = 0; i < 5; i++)
    {
        C[i] = fabs(i * i - 6);
    }

    vector<vector<int>>CD;
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            cout << "<" << C[i] << ", " << D[j] << "> ";
            pust[0] = C[i];
            pust[1] = D[j];
            CD.push_back(pust);
        }
    }

    vector<vector<int>>komp;
    for (int i = 0; i < AB.size(); i++)
    {
        for (int j = 0; j < CD.size(); j++)
        {
            if (AB[i][1] == CD[j][0])
            {
                pust[0] = AB[i][0];
                pust[1] = CD[j][1];
                komp.push_back(pust);
            }
        }
    }

    cout << "\nА композиция (AхB)*(CхD) равна: ";
    for (int i = 0;i < komp.size();i++)
    {
        for (int j = i + 1;j < komp.size();j++)
        {
            if (komp[i][1] == komp[j][1] && komp[i][0] == komp[j][0])
            {
                break;
            }
            else if (j == komp.size() - 1)
            {
                cout << "<" << komp[i][0] << ", " << komp[i][1] << "> ";
            }
        }
    }
    cout << "<" << komp[komp.size() - 1][0] << ", " << komp[komp.size() - 1][1] << "> ";
    return 0;
}