#include <iostream>
#include <math.h>
using namespace std;

struct Stack {
	struct cell {
		double numb;
		cell* next;
		cell(int newNumb)
			: numb(newNumb), next(NULL) {}//numb = newNumb
	};
	cell* head = NULL;

	void del_all() {
		cell* curr = head;
		while (head) {
			curr = head;
			head = head->next;
			delete curr;
		}
	}
	void push(int new_el){
		cell* q = new cell(new_el);
		q->next = head;
		head = q;
	}
	void print() {
		cell* curr = head;
		if (!head) {
			cout << "Stack is empty!\n";
			return;
		}
		else
		{
			while (curr) {
				cout << curr->numb << " ";
				curr = curr->next;
			}
			cout << '|';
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
				sum += curr->numb;
				amount++;
				curr = curr->next;
			}
			return sum / amount;
		}
	}
	cell* prev_maxavrg(double avrg) {	
		if (avrg == -1) {
			return head;
		}
		else
		{
			cell* prev = head;
			cell* curr = prev->next;
			double c = fabs(curr->numb - avrg);
			while (curr->next) {
				if (c > fabs(curr->next->numb - avrg)) {
					c = fabs(curr->next->numb - avrg);
					prev = curr;
				}
				curr = curr->next;
			}
			return prev;
		}
	}
	void swap(double avrg) {
		if (avrg == -1) {
			cout << "Stack is empty!\n";
			return;
		}
		if (prev_maxavrg(avrg) == head) {
			return;
		}
		else
		{
			cell* maxavrg = prev_maxavrg(avrg)->next;
			prev_maxavrg(avrg)->next = prev_maxavrg(avrg)->next->next;
			maxavrg->next = head;
			head = maxavrg;
		}//наиболле близкий переместить над вершиной и его добавить как ячейку(up)
		print();
	}
};

int main() {
	int amount, oper, numb; double a;
	Stack stack;
	while (true) {
		cout << "Choose operation: 0 - Creating stack; 1 - Add number; 2 - Print stack; 3 - Individual task.\n";
		cin >> oper;
		switch (oper) {
		case 0: stack.del_all();
			cout << "Write amount of elements: ";
			cin >> amount;
			cout << "Write numbers: ";
			for (int i = 0; i < amount; i++) {
				cin >> numb;
				stack.push(numb);
			}
			cout << endl;
			break;
		case 1: cout << "Write number: ";
			cin >> numb;
			stack.push(numb);
			cout << endl;
			break;
		case 2: stack.print();
			cout << endl;
			break;
		case 3: a = stack.avrg();
			cout << "Average of numbers in stack: " << a << endl;
			stack.swap(a);
			cout << endl;
			break;
		default:
			cout << endl;
			return 0;
		}
	}
}