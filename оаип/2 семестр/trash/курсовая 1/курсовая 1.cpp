#include <iostream>
#include <fstream>
//#include <string>
//#include <windows.h>
//#include <limits>
using namespace std;

int temp = 0;
Order orders[20];

struct Order {
    int numb;//линейный поиск
    char* FIO;//сортировка пузырьком
    char* list_dish;
    int summ;//интерполяционный поиск, сортировка вставками
    char* date_time;// быстрая сортировка
    char* pay_type;
    Order(int newNumb, char* newFIO, char* newList_dish, int newSumm, char* newDate_time, char* newPay_type)
        : numb(newNumb), FIO(newFIO), list_dish(newList_dish), summ(newSumm), date_time(newDate_time), pay_type(newPay_type) {
    }
};

void addToOrds(Order* newOrder, Order** Orders, int& temp) {
    orders[temp] = newOrder;
    temp++;
}

//void MySwap(Patient& a, Patient& b) {
//    Patient temp = a;
//    a = b;
//    b = temp;
//}

void createFile() {
    fstream in;
    in.open("example.txt", ios::app | ios::binary);//открытие бинарника

    int n;
    cout << "Введите количество заказов: ";
    cin >> n;
    cin.ignore();

    for (int i = 0; i < n; i++) {
        addOrder();
    }
    cout << "Файл создан успешно." << endl;
}

void addOrder() {
    fstream in;
    in.open("example.txt", ios::app | ios::binary);//открытие бинарника
    int newNumb;
    char* newFIO = new char[100];
    char* newList_dish = new char[100];
    int newSumm;
    char* newDate_time = new char[100];
    char* newPay_type = new char[100];

    cout << "Введите номер столика: ";
    cin >> newNumb;
    in.write(reinterpret_cast<char*>(&newNumb), sizeof(int));

    cout << "Введите ФИО: ";
    cin.getline(newFIO, 100);
    in << "|" << newFIO;

    cout << "Введите список блюд через пробел: ";
    cin.getline(newList_dish, 100);
    in << "|" << newList_dish << "|";

    cout << "Введите сумму заказа: ";
    cin >> newSumm;
    in.write(reinterpret_cast<char*>(&newSumm), sizeof(int));

    cout << "Введите дату и время (Пример: 01.01.2000 17:59): ";
    cin.getline(newDate_time, 100);
    in << "|" << newDate_time;

    cout << "Введите тип оплаты (наличные/карта/онлайн): ";
    cin.getline(newPay_type, 100);
    in << "|" << newPay_type;

    Order* newOrder = new Order(newNumb, newFIO, newList_dish, newSumm, newDate_time, newPay_type);
    //in << newNumb << "|" << newFIO << "|" << newList_dish << "|" << newSumm << "|" << newDate_time << "|" << newPay_type << endl;
    addToOrds(newOrder, orders, temp);
    in.close();
}

//void viewFile(const string& filename) {
//    ifstream inFile(filename);
//    if (inFile.is_open()) {
//        string line;
//        while (getline(inFile, line)) {
//            cout << line << endl;
//        }
//        inFile.close();
//    }
//    else {
//        cerr << "Ошибка открытия файла для чтения!" << endl;
//    }
//}

//void addToFile(const string& filename) {
//    ofstream outFile(filename, ios::app);
//    if (outFile.is_open()) {
//        Patient patient;
//        cout << "Введите ФИО пациента: ";
//        getline(cin, patient.fullName);
//        cout << "Введите адрес: ";
//        getline(cin, patient.address);
//        cout << "Введите номер телефона (без '+'): ";
//        getline(cin, patient.phoneNumber);
//        cout << "Введите дату обращения (в формате YYYY-MM-DD): ";
//        getline(cin, patient.visitDate);
//
//        outFile << patient.fullName << "|" << patient.address << "|" << patient.phoneNumber << "|" << patient.visitDate << endl;
//
//        outFile.close();
//        cout << "Данные добавлены успешно." << endl;
//    }
//    else {
//        cerr << "Ошибка открытия файла для записи!" << endl;
//    }
//}

Order* readFile(int& size) {
    fstream from;
    from.open("example.txt", ios::app | ios::binary);//открытие бинарника
    if (inFile.is_open()) {
        size = 0;
        string temp;
        while (getline(inFile, temp)) {
            size++;
        }
        inFile.clear();
        inFile.seekg(0, ios::beg);

        Patient* patients = new Patient[size];
        for (int i = 0; i < size; ++i) {
            getline(inFile, patients[i].fullName, '|');
            getline(inFile, patients[i].address, '|');
            getline(inFile, patients[i].phoneNumber, '|');
            getline(inFile, patients[i].visitDate);
        }
        inFile.close();
        return patients;
    }
    else {
        cerr << "Ошибка открытия файла для чтения!" << endl;
        size = 0;
        return nullptr;
    }
}

void linearSearch(Patient* patients, int size, const string& fullName) {
    bool found = false;
    for (int i = 0; i < size; ++i) {
        if (patients[i].fullName == fullName) {
            cout << "ФИО: " << patients[i].fullName
                << ", Адрес: " << patients[i].address
                << ", Номер телефона: " << patients[i].phoneNumber
                << ", Дата обращения: " << patients[i].visitDate << endl;
            found = true;
        }
    }
    if (!found) {
        cout << "Пациент с указанным ФИО не найден." << endl;
    }
}
void selectionSort(Patient* patients, int size) {
    for (int i = 0; i < size - 1; ++i) {
        int minIndex = i;
        for (int j = i + 1; j < size; ++j) {
            if (stoll(patients[j].phoneNumber) < stoll(patients[minIndex].phoneNumber)) {
                minIndex = j;
            }
        }
        MySwap(patients[i], patients[minIndex]);
    }
}

void binarySearchByPhone(Patient* patients, int size, long long phoneNumber) {
    selectionSort(patients, size);

    int low = 0;
    int high = size - 1;
    bool found = false;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (stoll(patients[mid].phoneNumber) == phoneNumber) {
            found = true;

            int left = mid;
            while (left >= 0 && stoll(patients[left].phoneNumber) == phoneNumber) {
                cout << "ФИО: " << patients[left].fullName
                    << ", Адрес: " << patients[left].address
                    << ", Номер телефона: " << patients[left].phoneNumber
                    << ", Дата обращения: " << patients[left].visitDate << endl;
                --left;
            }

            int right = mid + 1;
            while (right < size && stoll(patients[right].phoneNumber) == phoneNumber) {
                cout << "ФИО: " << patients[right].fullName
                    << ", Адрес: " << patients[right].address
                    << ", Номер телефона: " << patients[right].phoneNumber
                    << ", Дата обращения: " << patients[right].visitDate << endl;
                ++right;
            }

            break;
        }
        else if (stoll(patients[mid].phoneNumber) < phoneNumber) {
            low = mid + 1;
        }
        else {
            high = mid - 1;
        }
    }

    if (!found) {
        cout << "Пациент с указанным номером телефона не найден." << endl;
    }
}

void quickSort(Patient* patients, int low, int high, bool sortByFullName = false) {
    if (low < high) {
        string pivot = sortByFullName ? patients[high].fullName : patients[high].visitDate;
        int i = low - 1;

        for (int j = low; j < high; ++j) {
            if ((sortByFullName ? patients[j].fullName < pivot : patients[j].visitDate < pivot)) {
                ++i;
                MySwap(patients[i], patients[j]);
            }
        }
        MySwap(patients[i + 1], patients[high]);
        int pi = i + 1;

        quickSort(patients, low, pi - 1, sortByFullName);
        quickSort(patients, pi + 1, high, sortByFullName);
    }
}

void displayPatientsForMonth(Patient* patients, int size, const string& month) {
    Patient* filteredPatients = new Patient[size];
    int filteredSize = 0;

    for (int i = 0; i < size; ++i) {
        if (patients[i].visitDate.substr(5, 2) == month) {
            filteredPatients[filteredSize++] = patients[i];
        }
    }

    quickSort(filteredPatients, 0, filteredSize - 1, true);

    for (int i = 0; i < filteredSize; ++i) {
        cout << "ФИО: " << filteredPatients[i].fullName
            << ", Адрес: " << filteredPatients[i].address
            << ", Номер телефона: " << filteredPatients[i].phoneNumber
            << ", Дата обращения: " << filteredPatients[i].visitDate << endl;
    }

    delete[] filteredPatients;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "rus");

    string filename = "patients.txt";
    int size;
    Patient* patients;

    while (true) {
        cout << "\nМеню:\n"
            "1. Создать файл\n"
            "2. Просмотреть файл\n"
            "3. Добавить пациента\n"
            "4. Линейный поиск\n"
            "5. Сортировка выбором\n"
            "6. Быстрая сортировка\n"
            "7. Фильтрация по месяцу\n"
            "8. Двоичный поиск по номеру телефона\n"
            "9. Выход\nВыбор: ";
        int choice;
        cin >> choice;
            switch (choice) {
            case 1:
                createFile(filename);
                break;
            case 2:
                viewFile(filename);
                break;
            case 3:
                cin.ignore(10000, '\n');
                addToFile(filename);
                break;
            case 4:
                patients = readPatientsFromFile(filename, size);
                if (patients) {
                    string fullName;
                    cout << "Введите ФИО для поиска: ";
                    cin.ignore();
                    getline(cin, fullName);
                    linearSearch(patients, size, fullName);
                    delete[] patients;
                }
                break;

            case 5:
                patients = readPatientsFromFile(filename, size);
                if (patients) {
                    selectionSort(patients, size);
                    for (int i = 0; i < size; ++i) {
                        cout << "ФИО: " << patients[i].fullName
                            << ", Номер телефона: " << patients[i].phoneNumber
                            << ", Дата обращения: " << patients[i].visitDate << endl;
                    }
                    delete[] patients;
                }
                break;

            case 6:
                patients = readPatientsFromFile(filename, size);
                if (patients) {
                    quickSort(patients, 0, size - 1);
                    for (int i = 0; i < size; ++i) {
                        cout << "ФИО: " << patients[i].fullName
                            << ", Дата обращения: " << patients[i].visitDate << endl;
                    }
                    delete[] patients;
                }
                break;

            case 7:
                patients = readPatientsFromFile(filename, size);
                if (patients) {
                    string month;
                    cout << "Введите месяц (MM): ";
                    cin >> month;
                    displayPatientsForMonth(patients, size, month);
                    delete[] patients;
                }
                break;

            case 8:
                patients = readPatientsFromFile(filename, size);
                if (patients) {
                    long long phoneNumber;
                    cout << "Введите номер телефона для поиска (без '+'): ";
                    cin >> phoneNumber;
                    binarySearchByPhone(patients, size, phoneNumber);
                    delete[] patients;
                }
                break;

            case 9:
                cout << "Выход из программы. Спасибо за то, что выбираете нас!" << endl;
                return 0;

            default:
                cout << "Неверный ввод. Попробуйте снова." << endl;
            }
    }
}