#include <iostream>
#include <fstream>
//#include <cstring>
using namespace std;

struct Restaurant {
	struct Order {
		int numb;
		char* FIO;
		int numbDish;
		char** listDish;
		int summ;
		char* time;
		char* payType;
		Order(int newNumb, char* newFIO, int newNumbDish, char** newList, int newSumm, char* newTime, char* newType)
		: numb(newNumb), FIO(newFIO), numbDish(newNumbDish), listDish(newList), summ(newSumm), time(newTime), payType(newType) { }
		~Order() {
			delete[] FIO;
			delete[] time;
			delete[] payType;
			for (int i = 0; i < numbDish; i++)
				delete[] listDish[i];
			delete[] listDish;
		}
	};
	Order** orders;
	int size;
	Restaurant()
		: orders(nullptr), size(0){ }

	void delOrders() {
		if (orders) {
			for (int i = 0; i < size; i++) {
				delete orders[i];
			}
		}
		delete[] orders;
		orders = nullptr;
		size = 0;
	}

	~Restaurant() {
		std::ofstream save("output.txt", ios::trunc);
		save.close();
		delOrders();
	}

	bool isEmpty() {
		if (!orders) {
			std::cout << "No orders!" << std::endl;
			return true;
		}
		else return false;
	}

	bool correctInput() {
		if (cin.fail() || cin.peek() != '\n') {
			cin.clear();
			cin.ignore(32767, '\n');
			cout << "Incorrect input!" << endl;
			return false;
		}
		else {
			cin.ignore();
			return true;
		}
	}

	bool correctTime(char* time) {//2000-01-01 11:11
		bool flag = true;
		if (!(time[4] == '-' && time[7] == '-' && time[10] == ' ' && time[13] == ':'))
			flag = false;

		if (time[0] < '1' || time[0] > '2')
			flag = false;
		if (time[0] == '2' && time[1] != '0')
			flag = false;
		if (time[0] == '1' && time[1] != '9')
			flag = false;
		if (time[0] == '2' && time[1] == '0' && time[2] > '2')
			flag = false;
		if (time[0] == '2' && time[1] == '0' && time[2] == '2' && time[3] > '5')
			flag = false;
		if (time[2] < '0' || time[2] > '9' || time[3] < '0' || time[3] > '9')
			flag = false;//year

		if (time[5] > '1' || time[5] < '0')
			flag = false;
		if (time[6] < '0' || time[6] > '9')
			flag = false;
		if (time[5] == '1' && time[6] > '2')
			flag = false;
		if (time[5] == '0' && time[6] < '1')
			flag = false;//month

		if (time[8] < '0' || time[8] > '3')
			flag = false;
		if (time[9] < '0' || time[9] > '9')
			flag = false;
		if (time[5] == '0' && time[6] == '2' && time[8] == '2' && time[9] > '8')
			flag = false;
		if(((time[5] == '0' && (time[6] == '4' || time[6] == '6' || time[6] == '9')) || (time[5] == '1' && time[6] == '1')) && (time[8] == '3' && time[9] != '0'))
			flag = false;
		if (((time[5] == '0' && (time[6] == '1' || time[6] == '3' || time[6] == '5' || time[6] == '7' || time[6] == '8')) || (time[5] == '1' && (time[6] == '0' || time[6] == '2'))) && time[8] == '3' && time[9] > '1')
			flag = false;//days

		if (time[11] < '0' || time[11] > '2')
			flag = false;
		if (time[12] < '0' || time[12] > '9')
			flag = false;
		if (time[11] == '2' && time[12] > '3')
			flag = false;//hours

		if (time[14] < '0' || time[14] > '5')
			flag = false;
		if (time[15] < '0' || time[15] > '9')
			flag = false;//minutes

		if (!flag) {
			cin.clear();
			cin.ignore(32767, '\n');
			cout << "Incorrect input!" << endl;
			return false;
		}
		else {
			return true;
		}
	}

	void writeF(Order* newOrder) {
		fstream in;
		in.open("orders.txt", ios::app | ios::binary);//открытие бинарника

		int a = newOrder->numb;
		in.write(reinterpret_cast<char*>(&a), sizeof(int));

		size_t strSize = strlen(newOrder->FIO);
		in.write(reinterpret_cast<char*>(&strSize), sizeof(size_t));
		in.write(newOrder->FIO, strSize);
		
		in.write(reinterpret_cast<char*>(&newOrder->numbDish), sizeof(int));
		for (int i = 0; i < newOrder->numbDish; i++) {
			strSize = strlen(newOrder->listDish[i]);
			in.write(reinterpret_cast<char*>(&strSize), sizeof(size_t));
			in.write(newOrder->listDish[i], strSize);
		}
		
		in.write(reinterpret_cast<char*>(&newOrder->summ), sizeof(int));
		
		strSize = strlen(newOrder->time);
		in.write(reinterpret_cast<char*>(&strSize), sizeof(size_t));
		in.write(newOrder->time, strSize);
		
		strSize = strlen(newOrder->payType);
		in.write(reinterpret_cast<char*>(&strSize), sizeof(size_t));
		in.write(newOrder->payType, strSize);
		
		in.close();
	}

	int choiceSum(int numbM) {
		switch (numbM) {
		case 1: return 4;
		case 2: return 2;
		case 3: return 2;
		case 4: return 3;
		case 5: return 5;
		case 6: return 2;
		case 7: return 1;
		case 8: return 1;
		case 9: return 2;
		case 0: return 8;
		}
	}

	void addOrd() {
		bool cor = false;
		int newNumb;
		char newFIO[100];
		int newNumbDish;
		char** newListDish;
		int newSumm = 0;
		char newTime[17];
		char newPayType[10];
		
		cout << "numb of table: ";
		cin >> newNumb;
		if (!correctInput())
			return;
		if (newNumb < 1) {
			cin.clear();
			cout << "Incorrect input!" << endl;
			return;
		}
		
		cout << "FIO: ";
		cin.get(newFIO, 100, '\n');
		if (!correctInput())
			return;
		
		cout << "numb of dish: ";
		cin >> newNumbDish;
		if (!correctInput())
			return;
		if (newNumbDish < 1) {
			cin.clear();
			cout << "Incorrect input!" << endl;
			return;
		}
		newListDish = new char* [newNumbDish];
		for (int i = 0; i < newNumbDish; i++) {
			int menuN;
			cout << "number of dish (from menu): ";
			cin >> menuN;
			if (!correctInput())
				return;
			if (menuN < 0 || menuN > 9) {
				cin.clear();
				cout << "Incorrect input!" << endl;
				return;
			}
			newSumm += choiceSum(menuN);

			switch (menuN) {
			case 1: {
				char* dish = new char[50] {"Caesar salad"};
				newListDish[i] = dish;
				break;
			}
			case 2: {
				char* dish = new char[50] { "vinaigrette" };
				newListDish[i] = dish;
				break;
			}
			case 3: {
				char* dish = new char[50] { "borscht" };
				newListDish[i] = dish;
				break;
			}
			case 4: {
				char* dish = new char[50] { "cabbage soup" };
				newListDish[i] = dish;
				break;
			}
			case 5: {
				char* dish = new char[50] { "mashed potatoes with chicken cutlet" };
				newListDish[i] = dish;
				break;
			}
			case 6: {
				char* dish = new char[50] { "macaroni and cheese" };
				newListDish[i] = dish;
				break;
			}
			case 7: {
				char* dish = new char[50] { "compote" };
				newListDish[i] = dish;
				break;
			}
			case 8: {
				char* dish = new char[50] { "juice" };
				newListDish[i] = dish;
				break;
			}
			case 9: {
				char* dish = new char[50] { "juice" };
				newListDish[i] = dish;
				break;
			}
			case 0: {
				char* dish = new char[50] { "cheesecake" };
				newListDish[i] = dish;
				break;
			}
			}
		}
		
		cout << "time and date (YYYY-MM-DD XX:XX): ";
		cin.get(newTime, 17, '\n');
		if (!correctInput())
			return;
		if (!correctTime(newTime)) {
			cin.clear();
			cout << "Incorrect input!" << endl;
			return;
		}

		cout << "type of pay (card/online/cash): ";
		cin.get(newPayType, 10, '\n');
		if (!correctInput())
			return;
		if (!(strcmp(newPayType, "card") == 0 || strcmp(newPayType, "online") == 0 || strcmp(newPayType, "cash") == 0)) {
			cin.clear();
			cout << "Incorrect input!" << endl;
			return;
		}

		Order* newOrder = new Order(newNumb, newFIO, newNumbDish, newListDish, newSumm, newTime, newPayType);
		writeF(newOrder);
		delete[] newListDish;
	}

	void readF(ifstream& from) {
		for (int i = 0; i < size; i++) {
			int newNumb;
			char* newFIO;
			int newNumbDish;
			char** newListDish;
			int newSumm;
			char* newTime;
			char* newPayType;
			size_t strSize;

			from.read(reinterpret_cast<char*>(&newNumb), sizeof(int));
			
			from.read(reinterpret_cast<char*>(&strSize), sizeof(size_t));
			newFIO = new char[strSize + 1];
			from.read(newFIO, strSize);
			newFIO[strSize] = '\0';

			from.read(reinterpret_cast<char*>(&newNumbDish), sizeof(int));
			newListDish = new char*[newNumbDish];
			char* dish;
			for (int j = 0; j < newNumbDish; j++) {
				from.read(reinterpret_cast<char*>(&strSize), sizeof(size_t));
				dish = new char[strSize + 1];
				from.read(dish, strSize);
				dish[strSize] = '\0';
				newListDish[j] = dish;
			}

			from.read(reinterpret_cast<char*>(&newSumm), sizeof(int));
			
			from.read(reinterpret_cast<char*>(&strSize), sizeof(size_t));
			newTime = new char[strSize + 1];
			from.read(newTime, strSize);
			newTime[strSize] = '\0';
			
			from.read(reinterpret_cast<char*>(&strSize), sizeof(size_t));
			newPayType = new char[strSize + 1];
			from.read(newPayType, strSize);
			newPayType[strSize] = '\0';
			
			Order* newOrder = new Order(newNumb, newFIO, newNumbDish, newListDish, newSumm, newTime, newPayType);
			orders[i] = newOrder;
		}
		from.close();
	}

	void updateO() {
		ifstream from("orders.txt", ios::binary);
		int newSize = 0;
		char line[100];
		size_t arrSize;
		while (from.read(reinterpret_cast<char*>(line), sizeof(int))) {

			from.read(reinterpret_cast<char*>(&arrSize), sizeof(size_t));
			from.read(line, arrSize);
			
			from.read(reinterpret_cast<char*>(&arrSize), sizeof(int));
			for (int i = 0; i < arrSize; i++) {
				size_t a;
				from.read(reinterpret_cast<char*>(&a), sizeof(size_t));
				from.read(line, a);
			}
			
			from.read(reinterpret_cast<char*>(line), sizeof(int));
			
			from.read(reinterpret_cast<char*>(&arrSize), sizeof(size_t));
			from.read(line, arrSize);
			
			from.read(reinterpret_cast<char*>(&arrSize), sizeof(size_t));
			from.read(line, arrSize);
			
			newSize++;
		}
		size = newSize;
		orders = new Order* [newSize];
		from.clear();
		from.seekg(0, ios::beg);
		readF(from);
		from.close();
	}

	void displayO(Order* order) {
		cout << "\nnumb of table:  " << order->numb;
		cout << "\nFIO:  " << order->FIO;
		cout << "\ndishes:";
		for (int j = 0; j < order->numbDish; j++) {
			cout << "\n   " << order->listDish[j];
		}
		cout << "\nsum of order:  " << order->summ;
		cout << "\ntime and date:  " << order->time;
		cout << "\ntype of pay:  " << order->payType << endl;
	}

	void printOrders() {
		ofstream to;
		to.open("output.txt", ios::app);
		for (int i = 0; i < size; i++) {
			to << orders[i]->numb << endl;
			to << orders[i]->FIO << endl;
			for (int j = 0; j < orders[i]->numbDish; j++) {
				to << " " << orders[i]->listDish[j] << endl;
			}
			to << orders[i]->summ << endl;
			to << orders[i]->time << endl;
			to << orders[i]->payType << endl << endl;
		}
		to << endl;
		to.close();
	}

	bool clearF() {
		std::cout << "Stored information will be irrevocably changed. Are you sure?\n Y - yes, N - no: ";
		char choice;
		cin >> choice;
		if (choice == 'Y' || choice == 'y') {
			ofstream save("orders.txt", ios::trunc);
			save.close();
			return true;
		}
		else return false;
	}

	int findOrdPos(char* searchFIO) {
		if (isEmpty())
			return -1;

		int* foundOrders = new int[size];
		int count = 0;
		for (int i = 0; i < size; i++) {
			size_t srchSize = strlen(searchFIO);
			char* orderFIO = orders[i]->FIO;
			if (strlen(orderFIO) != srchSize)
				continue;

			bool flag = true;
			for (int j = 0; j < srchSize; j++) {
				if (orderFIO[j] != searchFIO[j]) {
					flag = false;
					break;
				}
			}

			if (flag) {
				if (count == 0)
					cout << "Found orders: " << endl;
				cout << count + 1 << ") ";
				displayO(orders[i]);
				foundOrders[count] = i;
				count++;
			}
		}

		if (count == 0)
			return -1;
		else {
			cout << "\nEnter number of order: ";
			int num;
			cin >> num;
			if (!correctInput() || num > count || num <= 0)
				return -1;
			else return foundOrders[num - 1];
		}
	}

	void delO(char* orderFIO) {
		int pos = findOrdPos(orderFIO);
		if (pos == -1) {
			cout << "Order not found!" << endl;
			return;
		}
		if (!clearF())
			return;

		delete orders[pos];
		size--;
		for (int i = pos; i < size; i++) {
			orders[i] = orders[i + 1];
		}
		if (size == 0) {
			orders = nullptr;
			return;
		}

		for (int i = 0; i < size; i++) {
			int newNumb = orders[i]->numb;
			char* newFIO = orders[i]->FIO;
			int newNumbDish = orders[i]->numbDish;
			char** newListDish = orders[i]->listDish;
			int newSumm = orders[i]->summ;
			char* newTime = orders[i]->time;
			char* newPayType = orders[i]->payType;
			Order* newOrder = new Order(newNumb, newFIO, newNumbDish, newListDish, newSumm, newTime, newPayType);
			writeF(newOrder);
		}
		cout << "Order was deleted!" << endl;
	}

	bool checkOrdInf(int pos, int option) {
		switch (option) {
		case 1:
			int newNumb;
			cout << "Enter new information: ";
			cin >> newNumb;
			if (!correctInput())
				return false;
			if (newNumb < 1) {
				cin.clear();
				cout << "Incorrect input!" << endl;
				return false;
			}
			orders[pos]->numb = newNumb;
			break;
		case 2:
		case 4:
		case 5: {
			char* newStr = new char[100];
			cout << "Enter new information: ";
			cin.get(newStr, 100, '\n');
			if (!correctInput()) {
				delete[] newStr;
				return false;
			}
			if (option == 2) {
				delete[] orders[pos]->FIO;
				orders[pos]->FIO = newStr;
			}
			else if (option == 4) {
				if (!correctTime(newStr)) {
					cin.clear();
					cout << "Incorrect input!" << endl;
					return false;
				}
				if (strlen(newStr) != 16) {
					cin.clear();
					cout << "Incorrect input!" << endl;
					return false;
				}
				delete[] orders[pos]->time;
				orders[pos]->time = newStr;
			}
			else {
				if (!(strcmp(newStr, "card") == 0 || strcmp(newStr, "online") == 0 || strcmp(newStr, "cash") == 0)) {
					cin.clear();
					cout << "Incorrect input!" << endl;
					return false;
				}
				delete[] orders[pos]->payType;
				orders[pos]->payType = newStr;
			}
			break;
		}
		case 3:{
			int newNumbDish, menuN, newSumm;
			cout << "Enter new information (amount of dish): ";
			cin >> newNumbDish;
			if (!correctInput())
				return false;
			if (newNumbDish < 1) {
				cin.clear();
				cout << "Incorrect input!" << endl;
				return false;
			}
			for (int j = 0; j < orders[pos]->numbDish; j++)
				delete[] orders[pos]->listDish[j];
			delete[] orders[pos]->listDish;

			orders[pos]->numbDish = newNumbDish;
			char** newListDish = new char* [newNumbDish];

			newSumm = 0;
			for (int i = 0; i < newNumbDish; i++) {
				cout << "number of dish (from menu): ";
				cin >> menuN;
				if (!correctInput())
					return false;
				if (menuN < 0 || menuN > 9) {
					cin.clear();
					cout << "Incorrect input!" << endl;
					return false;
				}

				switch (menuN) {
				case 1: {
					char* dish = new char[50] {"Caesar salad"};
					newListDish[i] = dish;
					break;
				}
				case 2: {
					char* dish = new char[50] { "vinaigrette" };
					newListDish[i] = dish;
					break;
				}
				case 3: {
					char* dish = new char[50] { "borscht" };
					newListDish[i] = dish;
					break;
				}
				case 4: {
					char* dish = new char[50] { "cabbage soup" };
					newListDish[i] = dish;
					break;
				}
				case 5: {
					char* dish = new char[50] { "mashed potatoes with chicken cutlet" };
					newListDish[i] = dish;
					break;
				}
				case 6: {
					char* dish = new char[50] { "macaroni and cheese" };
					newListDish[i] = dish;
					break;
				}
				case 7: {
					char* dish = new char[50] { "compote" };
					newListDish[i] = dish;
					break;
				}
				case 8: {
					char* dish = new char[50] { "juice" };
					newListDish[i] = dish;
					break;
				}
				case 9: {
					char* dish = new char[50] { "juice" };
					newListDish[i] = dish;
					break;
				}
				case 0: {
					char* dish = new char[50] { "cheesecake" };
					newListDish[i] = dish;
					break;
				}
				}
				newSumm += choiceSum(menuN);
			}
			orders[pos]->listDish = newListDish;
			orders[pos]->summ = newSumm;
			break;
		}
		default:
			cout << "Option not found!" << endl;
			return false;
		}
		return true;
	}

	void changeOrdInf(char* orderFIO) {
		int pos = findOrdPos(orderFIO);
		if (pos == -1) {
			cout << "Order not found!" << endl;
			return;
		}

		cout << "\nEnter number to change order parameter:\n"
			"1 - numb of table\n"
			"2 - FIO\n"
			"3 - list of dishes\n"
			"4 - time and date\n"
			"5 - type of pay" << endl;
		int option;
		cout << "Enter option number: ";
		cin >> option;
		if (!correctInput())
			return;

		if (!checkOrdInf(pos, option))
			return;
		if (!clearF())
			return;
		for (int i = 0; i < size; i++) {
			int newNumb = orders[i]->numb;
			char* newFIO = orders[i]->FIO;
			int newNumbDish = orders[i]->numbDish;
			char** newListDish = orders[i]->listDish;
			int newSumm = orders[i]->summ;
			char* newTime = orders[i]->time;
			char* newPayType = orders[i]->payType;
			Order* newOrder = new Order(newNumb, newFIO, newNumbDish, newListDish, newSumm, newTime, newPayType);
			writeF(newOrder);
		}
		cout << "Order information was changed!" << endl;
	}

	void lin_search(int sNumb) {//линейный поиск
		if (isEmpty())
			return;

		ofstream to;
		to.open("output.txt", ios::app);
		to << "Result of linear search by number of table: ";
		bool found = false;
		for (int i = 0; i < size; i++) {
			if (orders[i]->numb == sNumb) {
				found = true;
				to << endl << orders[i]->numb << endl;
				to << orders[i]->FIO << endl;
				for (int j = 0; j < orders[i]->numbDish; j++) {
					to << " " << orders[i]->listDish[j] << endl;
				}
				to << orders[i]->summ << endl;
				to << orders[i]->time << endl;
				to << orders[i]->payType << endl << endl;
				displayO(orders[i]);
			}
		}

		if (!found) {
			cout << "Order not found!" << endl;
			to << "Order not found!" << endl << endl;
		}
		to << endl;
		to.close();
	}

	int partition(int left, int right) {
		int l = left;
		int r = right;
		char* midValue = orders[(l + r) / 2]->time;

		while (l >= r) {
			while (strcmp(orders[l]->time, midValue) < 0) {
				l++;
			}
			while (strcmp(orders[r]->time, midValue) > 0) {
				r--;
			}
			if (l <= r) {
				Order* temp = orders[l];
				orders[l] = orders[r];
				orders[r] = temp;
				l++;
				r--;
			}
		}
		return l;
	}

	void quick_s(int left, int right) {
		if (left < right) {
			int mid = partition(left, right);
			quick_s(left, mid);
			quick_s(mid + 1, right);
		}
	}

	void quick_sTime() {
		if (isEmpty())
			return;

		quick_s(0, size - 1);
		ofstream to;
		to.open("output.txt", ios::app);
		to << "Orders was sorted by time" << endl;
		to.close();
		printOrders();
	}

	int interp_result(int sSumm) {
		insert_s();
		int left = 0;
		int right = size - 1;
		int mid;
		while (sSumm >= orders[left]->summ && sSumm <= orders[right]->summ) {
			mid = left + (sSumm - orders[left]->summ) * (right - left) / (orders[right]->summ - orders[left]->summ);

			if (orders[mid]->summ < sSumm)
				left = mid + 1;
			else if (orders[mid]->summ > sSumm)
				right = mid - 1;
			else return mid;
		}

		if (orders[left]->summ == sSumm)
			return left;
		else return -1;
	}

	void interp_search(int sSumm) {
		if (isEmpty())
			return;

		ofstream to;
		to.open("output.txt", ios::app);
		to << "Result of interpolation search by sum: ";
		int result = interp_result(sSumm);
		if (result == -1) {
			cout << "Order not found!" << endl;
			to << "Order not found!" << endl << endl;
		}
		else {
			int l = result - 1;
			int r = result + 1;
			to << endl << orders[result]->numb << endl;
			to << orders[result]->FIO << endl;
			for (int j = 0; j < orders[result]->numbDish; j++) {
				to << " " << orders[result]->listDish[j] << endl;
			}
			to << orders[result]->summ << endl;
			to << orders[result]->time << endl;
			to << orders[result]->payType << endl << endl;
			displayO(orders[result]);
			while (l >= 0) {
				if (orders[l]->summ == sSumm) {
					to << endl << orders[l]->numb << endl;
					to << orders[l]->FIO << endl;
					for (int j = 0; j < orders[l]->numbDish; j++) {
						to << " " << orders[l]->listDish[j] << endl;
					}
					to << orders[l]->summ << endl;
					to << orders[l]->time << endl;
					to << orders[l]->payType << endl << endl;
					displayO(orders[l]);
					l--;
				}
				else break;
			}
			while (r <= size - 1) {
				if (orders[r]->summ == sSumm) {
					to << endl << orders[r]->numb << endl;
					to << orders[r]->FIO << endl;
					for (int j = 0; j < orders[r]->numbDish; j++) {
						to << " " << orders[r]->listDish[j] << endl;
					}
					to << orders[r]->summ << endl;
					to << orders[r]->time << endl;
					to << orders[r]->payType << endl << endl;
					displayO(orders[r]);
					r++;
				}
				else break;
			}
		}
		to << endl;
		to.close();
	}

	void bubble_s() {
		if (isEmpty())
			return;

		for (int i = 0; i < size - 1; i++) {
			for (int j = i + 1; j < size; j++) {
				char* firstFIO = orders[i]->FIO;
				char* secondFIO = orders[j]->FIO;
				size_t minSize;
				minSize = (strlen(firstFIO) > strlen(secondFIO)) ? strlen(secondFIO) : strlen(firstFIO);
				for (int k = 0; k < minSize; k++) {
					if (firstFIO[k] > secondFIO[k]) {
						Order* temp = orders[i];
						orders[i] = orders[j];
						orders[j] = temp;
						break;
					}
				}
			}
		}
		ofstream to;
		to.open("output.txt", ios::app);
		to << "Orders was sorted by FIO" << endl;
		to.close();
		printOrders();
	}

	void insert_s() {
		if (isEmpty())
			return;

		for (int i = 0; i < size; i++) {
			for (int j = i; j > 0; j--) {
				if (orders[j - 1]->summ <= orders[j]->summ)
					break;
				Order* temp = orders[j - 1];
				orders[j - 1] = orders[j];
				orders[j] = temp;
			}
		}
		ofstream to;
		to.open("output.txt", ios::app);
		to << "Orders was sorted by sum" << endl;
		to.close();
		printOrders();
	}

	void searchPT(char* sPayType) {//поиск заказов оплаченных данным способом
		if (isEmpty())
			return;

		ofstream to;
		to.open("output.txt", ios::app);
		to << "Result of search by type of pay: ";
		int seaze = 0, k = 0;
		for (int i = 0; i < size; i++) {
			if (strcmp(orders[i]->payType, sPayType) == 0) {
				seaze++;
			}
		}
		Order** searders = new Order * [seaze];
		if (seaze) {
			for (int i = 0; i < size; i++) {
				if (strcmp(orders[i]->payType, sPayType) == 0) {
					searders[k] = orders[i];
					k++;
				}
			}
			for (int i = 0; i < seaze; i++) {//sort
				for (int j = i; j > 0; j--) {
					if (searders[j - 1]->summ <= searders[j]->summ)
						break;
					Order* temp = searders[j - 1];
					searders[j - 1] = searders[j];
					searders[j] = temp;
				}
			}
			for (int i = 0; i < seaze; i++) {//вывод
				to << endl << searders[i]->numb << endl;
				to << searders[i]->FIO << endl;
				for (int j = 0; j < searders[i]->numbDish; j++) {
					to << " " << searders[i]->listDish[j] << endl;
				}
				to << searders[i]->summ << endl;
				to << searders[i]->time << endl;
				to << searders[i]->payType << endl << endl;
				displayO(searders[i]);
			}
		}
		else
		{
			to << "Order not found!" << endl << endl;
			cout << "Order not found!" << endl;
		}
		to << endl;
		to.close();
	}

	void statistic() {
		struct Dish {
			int amount = 0;
			char* list;
			Dish(char* newList)
			: list(newList) { }
		};

		Dish** dishes = new Dish*[10];
		char dish1[]{ "Caesar salad" };
		Dish* newDish1 = new Dish(dish1);
		dishes[1] = newDish1;
		char dish2[]{ "vinaigrette" };
		Dish* newDish2 = new Dish(dish2);
		dishes[2] = newDish2;
		char dish3[]{ "borscht" };
		Dish* newDish3 = new Dish(dish3);
		dishes[3] = newDish3;
		char dish4[]{ "cabbage soup" };
		Dish* newDish4 = new Dish(dish4);
		dishes[4] = newDish4;
		char dish5[]{ "mashed potatoes with chicken cutlet" };
		Dish* newDish5 = new Dish(dish5);
		dishes[5] = newDish5;
		char dish6[]{ "macaroni and cheese" };
		Dish* newDish6 = new Dish(dish6);
		dishes[6] = newDish6;
		char dish7[]{ "compote" };
		Dish* newDish7 = new Dish(dish7);
		dishes[7] = newDish7;
		char dish8[]{ "juice" };
		Dish* newDish8 = new Dish(dish8);
		dishes[8] = newDish8;
		char dish9[]{ "ice cream" };
		Dish* newDish9 = new Dish(dish9);
		dishes[9] = newDish9;
		char dish0[]{ "cheesecake" };
		Dish* newDish0 = new Dish(dish0);
		dishes[0] = newDish0;

		for (int i = 0; i < size; i++) {
			for (int j = 0; j < orders[i]->numbDish; j++) {
				if (strcmp(orders[i]->listDish[j], "Caesar salad") == 0) dishes[1]->amount++;
				if (strcmp(orders[i]->listDish[j], "vinaigrette") == 0) dishes[2]->amount++;
				if (strcmp(orders[i]->listDish[j], "borscht") == 0) dishes[3]->amount++;
				if (strcmp(orders[i]->listDish[j], "cabbage soup") == 0) dishes[4]->amount++;
				if (strcmp(orders[i]->listDish[j], "mashed potatoes with chicken cutlet") == 0) dishes[5]->amount++;
				if (strcmp(orders[i]->listDish[j], "macaroni and cheese") == 0) dishes[6]->amount++;
				if (strcmp(orders[i]->listDish[j], "compote") == 0) dishes[7]->amount++;
				if (strcmp(orders[i]->listDish[j], "juice") == 0) dishes[8]->amount++;
				if (strcmp(orders[i]->listDish[j], "ice cream") == 0) dishes[9]->amount++;
				if (strcmp(orders[i]->listDish[j], "cheesecake") == 0) dishes[0]->amount++;
			}
		}

		for (int i = 0; i < 10; i++) {
			for (int j = i + 1; j < 10; j++) {
				if (dishes[i]->amount > dishes[j]->amount) {
					Dish* temp = dishes[i];
					dishes[i] = dishes[j];
					dishes[j] = temp;
					break;
				}
			}
		}

		for (int i = 9; i > -1; i--) {
			cout << dishes[i]->list << " ordered " << dishes[i]->amount << " times; total sum of dish = ";
			if (strcmp(dishes[i]->list, "Caesar salad") == 0) cout << dishes[i]->amount * 4;
			if (strcmp(dishes[i]->list, "vinaigrette") == 0) cout << dishes[i]->amount * 2;
			if (strcmp(dishes[i]->list, "borscht") == 0) cout << dishes[i]->amount * 2;
			if (strcmp(dishes[i]->list, "cabbage soup") == 0) cout << dishes[i]->amount * 3;
			if (strcmp(dishes[i]->list, "mashed potatoes with chicken cutlet") == 0) cout << dishes[i]->amount * 5;
			if (strcmp(dishes[i]->list, "macaroni and cheese") == 0) cout << dishes[i]->amount * 2;
			if (strcmp(dishes[i]->list, "compote") == 0) cout << dishes[i]->amount * 1;
			if (strcmp(dishes[i]->list, "juice") == 0) cout << dishes[i]->amount * 1;
			if (strcmp(dishes[i]->list, "ice cream") == 0) cout << dishes[i]->amount * 2;
			if (strcmp(dishes[i]->list, "cheesecake") == 0) cout << dishes[i]->amount * 8;
			cout << endl;
		}
	}
};

int main() {
	Restaurant restaurant;
	
	while (true) {
		cout << "\nMenu:\n"
			"1. clear orders\n"
			"2. linear search by numb of table\n"
			"3. interpolation search by sum\n"
			"4. bubble sort by FIO\n"
			"5. quick sort by time\n"
			"6. insertion sort by sum\n"
			"7. add order\n"
			"8. delete order\n"
			"9. change order information\n"
			"10. display current orders\n"
			"11. search by type of pay\n"
			"12. dish statistic\n"
			"13. exit\n";
		restaurant.updateO();
		int choice;
		cout << "Enter number: ";
		cin >> choice;
		if (!restaurant.correctInput())
			continue;
		switch (choice) {
		case 1:
			restaurant.clearF();
			break;
		case 2:
			int numb;
			cout << "Enter number of table: ";
			cin >> numb;
			if (restaurant.correctInput())
				restaurant.lin_search(numb);
			break;
		case 3:
			int summ;
			cout << "Enter sum of order: ";
			cin >> summ;
			if (restaurant.correctInput())
				restaurant.interp_search(summ);
			break;
		case 4:
			restaurant.bubble_s();
			cout << "Sorted by FIO orders was written to file" << endl;
			for (int i = 0; i < restaurant.size; i++) {
				restaurant.displayO(restaurant.orders[i]);
			}
			break;
		case 5:
			restaurant.quick_sTime();
			cout << "Sorted by time orders was written to file" << endl;
			for (int i = 0; i < restaurant.size; i++) {
				restaurant.displayO(restaurant.orders[i]);
			}
			break;
		case 6:
			restaurant.insert_s();
			cout << "Sorted by sum orders was written to file" << endl;
			for (int i = 0; i < restaurant.size; i++) {
				restaurant.displayO(restaurant.orders[i]);
			}
			break;
		case 7:
			restaurant.addOrd();
			break;
		case 8:
			char dFIO[100];
			cout << "Enter FIO: ";
			cin.get(dFIO, 100, '\n');
			if (restaurant.correctInput())
				restaurant.delO(dFIO);
			break;
		case 9:
			char cFIO[100];
			cout << "Enter FIO: ";
			cin.get(cFIO, 100, '\n');
			if (restaurant.correctInput())
				restaurant.changeOrdInf(cFIO);
			break;
		case 10:
			for (int i = 0; i < restaurant.size; i++) {
				restaurant.displayO(restaurant.orders[i]);
			}
			break;
		case 11:
			char sPayType[10];
			cout << "Enter type of pay (card/online/cash): ";
			cin.get(sPayType, 10, '\n');
			if (!restaurant.correctInput())
				break;
			if (!(strcmp(sPayType, "card") == 0 || strcmp(sPayType, "online") == 0 || strcmp(sPayType, "cash") == 0)) {
				cin.clear();
				cout << "Incorrect input!" << endl;
				break;
			}
			restaurant.searchPT(sPayType);
			break;
		case 12:
			restaurant.statistic();
			break;
		case 13: 
			cout << "Program was stopped!" << endl;
			return 0;
		default:
			cout << "Try again!" << endl;
		}
		restaurant.delOrders();
	}
}