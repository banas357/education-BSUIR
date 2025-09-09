#include <iostream>
using namespace std;

struct DEQUE {
	struct cell {
		double info;
		cell* next, *prev;
		cell(int newNumb)
			: info(newNumb), next(NULL), prev(NULL) {}
	};
	//cell* first = NULL;
	cell* head = NULL;
	cell* tail = NULL;

	void del_all() {
		cell* curr = tail;
		while (tail) {
			curr = tail;
			tail = tail->prev;
			delete curr;
		}
	}
	void push_begin(int new_el) {
		cell* q = new cell(new_el);
		if (head == NULL) {
			head = q;
			tail = q;
			//first = q;
		}
		else
		{
			q->next = head;
			head->prev = q;
			head = q;
		}
	}
	void push_end(int new_el) {
		cell* q = new cell(new_el);
		if (tail == NULL) {
			head = q;
			tail = q;
			//first = q;
		}
		else
		{
			q->prev = tail;
			tail->next = q;
			tail = q;
		}
	}
	void print_end() {
		cell* curr = tail;
		if (!head) {
			cout << "Deque is empty!\n";
			return;
		}
		else
		{
			while (curr) {
				cout << curr->info << " ";
				curr = curr->prev;
			}
		}
		cout << endl;
	}
	void print_begin() {
		cell* curr = head;
		if (!head) {
			cout << "Deque is empty!\n";
			return;
		}
		else
		{
			while (curr) {
				cout << curr->info << " ";
				curr = curr->next;
			}
		}
		cout << endl;
	}
	double avrg() {
		if (!head) {
			return -1;
		}
		else
		{
			double sum = 0, amount = 0;
			cell* curr = head;
			while (curr) {
				sum += curr->info;
				amount++;
				curr = curr->next;
			}
			return sum / amount;
		}
	}
	cell* maxavrg(double avrg) {
		if (avrg == -1) {
			return head;
		}
		else
		{
			cell* curr = head;
			cell* key = head;
			double c = fabs(curr->info - avrg);
			while (curr) {
				if (c > fabs(curr->info - avrg)) {
					c = fabs(curr->info - avrg);
					key = curr;
				}
				curr = curr->next;
			}
			return key;
		}
	}
	void swap(double avrg) {// =^0
		if (avrg == -1) {
			cout << "Deque is empty!\n";
			return;
		}
		if (maxavrg(avrg) == head) {
			print_begin();
		}
		else
		{
			cell* mavrg = maxavrg(avrg);
			cell* prev_ma = mavrg->prev;
			cell* after_ma = mavrg->next;
			mavrg->prev->next = after_ma;
			if (after_ma) {
				after_ma->prev = prev_ma;
			}
			mavrg->prev = NULL;
			mavrg->next = head;
			head->prev = mavrg;
			head = mavrg;
			print_begin();
		}
	}
};

int main(){
	DEQUE deque;
	int amount, oper, numb; double a;
	while (true) {
		cout << "Choose operation: 0 - Creating deque;\n1 - Add number to the end;\n2 - Add number to the beginning;\n3 - Print from the begginning;\n4 - Print from the end;\n5 - Individual task.\n";
		cin >> oper;
		switch (oper) {
		case 0: deque.del_all();
			cout << "Write amount of elements: ";
			cin >> amount;
			if (amount) {
				cout << "Write numbers: ";
				for (int i = 0; i < amount; i++) {
					cin >> numb;
					deque.push_end(numb);
				}
			}
			else deque.head = NULL;
			cout << endl;
			break;
		case 1: cout << "Write number: ";
			cin >> numb; //IVE BECOME SO NUMB I CANT FEEL YOU THERE 
			deque.push_end(numb);
			cout << endl;
			break;
		case 2: 
			cout << "Write number: ";
			cin >> numb;
			deque.push_begin(numb);
			cout << endl;
			break;
		case 3: deque.print_begin();
			cout << endl;
			break;
		case 4: deque.print_end();
			cout << endl;
			break;
		case 5: a = deque.avrg();
			cout << "Average of numbers in dack: " << a << endl;
			deque.swap(a);
			cout << endl;
			break;
		default:
			cout << endl;
			return 0;
		}
	}
}