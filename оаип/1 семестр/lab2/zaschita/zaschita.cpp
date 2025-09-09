#include <iostream>
using namespace std;

int main()
{
	system("chcp 1251");
	int y_n, data, mest;
	cout << "Не хочешь сходить в кино на Иллюзию Обмана? (1 -- да / 2 -- нет)" << endl;
	cin >> y_n;
	switch (y_n)// yes/no
	{

	case 1:// yes
		cout << "Да" << endl << endl;
		cout << "Тогда выбери когда (введи номер строки)" << endl;
		cout << "1: 15 октября в 16:00" << endl;
		cout << "2: 15 октября в 20:00" << endl;
		cout << "3: 16 октября в 15:00" << endl;
		cout << "4: 16 октября в 19:00" << endl;
		cout << "5: 17 октября в 14:00" << endl;
		cout << "6: 17 октября в 18:00" << endl;
		cout << "7: 18 октября в 16:00" << endl;
		cout << "8: 18 октября в 20:00" << endl;
		cout << "9: 19 октября в 15:00" << endl;
		cout << "10: 19 октября в 19:00" << endl;
		cout << "11: 20 октября в 14:00" << endl;
		cout << "12: 20 октября в 18:00" << endl;
		cin >> data;
		cout << endl;

		switch (data)// data
		{

		case 1:
			cout << "1: 15 октября в 16:00" << endl;
			break;

		case 2:
			cout << "2: 15 октября в 20:00" << endl;
			break;

		case 3:
			cout << "3: 16 октября в 15:00" << endl;
			break;

		case 4:
			cout << "4: 16 октября в 19:00" << endl;
			break;

		case 5:
			cout << "5: 17 октября в 14:00" << endl;
			break;

		case 6:
			cout << "6: 17 октября в 18:00" << endl;
			break;

		case 7:
			cout << "7: 18 октября в 16:00" << endl;;
			break;

		case 8:
			cout << "8: 18 октября в 20:00" << endl;
			break;

		case 9:
			cout << "9: 19 октября в 15:00" << endl;
			break;

		case 10:
			cout << "10: 19 октября в 19:00" << endl;
			break;

		case 11:
			cout << "11: 20 октября в 14:00" << endl;
			break;

		case 12:
			cout << "12: 20 октября в 18:00" << endl;
			break;

		default:
			cout << "Если ввел(а) чтото не то - ничего страшного, запусти программу еще раз" << endl << "Если же тебе не подходит ни одна из дат, тогда сходим в кино в другой раз" << endl;
			return 0;
		}
		break;

	case 2:// no
		cout << "Нет" << endl;
		cout << "Ну ладно, как хочешь :(" << endl;
		return 0;

	default:// drugoe
		cout << "Попробуй ещё раз запустить программу, но введи 1 или 2" << endl;
		return 0;
	}

	cout << "Выбери место (от 1 до 10)" << endl << endl;
	cin >> mest;
	switch (mest)// mesto
	{
	case 1:
		cout << "Всё, я тебя записал. Твоё место " << mest << endl << "До встречи ;)" << endl;
		break;
	case 2:
		cout << "Всё, я тебя записал. Твоё место " << mest << endl << "До встречи ;)" << endl;
		break;
	case 3:
		cout << "Всё, я тебя записал. Твоё место " << mest << endl << "До встречи ;)" << endl;
		break;
	case 4:
		cout << "Всё, я тебя записал. Твоё место " << mest << endl << "До встречи ;)" << endl;
		break;
	case 5:
		cout << "Всё, я тебя записал. Твоё место " << mest << endl << "До встречи ;)" << endl;
		break;
	case 6:
		cout << "Всё, я тебя записал. Твоё место " << mest << endl << "До встречи ;)" << endl;
		break;
	case 7:
		cout << "Всё, я тебя записал. Твоё место " << mest << endl << "До встречи ;)" << endl;
		break;
	case 8:
		cout << "Всё, я тебя записал. Твоё место " << mest << endl << "До встречи ;)" << endl;
		break;
	case 9:
		cout << "Всё, я тебя записал. Твоё место " << mest << endl << "До встречи ;)" << endl;
		break;
	case 10:
		cout << "Всё, я тебя записал. Твоё место " << mest << endl << "До встречи ;)" << endl;
		break;
	default:
		cout << "Я понял :( . Тогда серединка: 5 место" << endl;
	}
	return 0;
}