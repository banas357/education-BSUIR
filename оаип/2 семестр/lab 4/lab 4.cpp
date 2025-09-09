#include <iostream>
using namespace std;

struct Stack {
	struct cell {
		char info;
		cell* next;
		cell(char newInfo)
			: info(newInfo), next(NULL) {
		}//numb = newNumb
	};
	cell* head = NULL;
	int prior(char a) {
		switch (a) {
		case '*': case '/': return 3;
		case '-': case '+': return 2;
		case '(': return 1;
		}
		return 0;
	}
	void push(char new_el) {
		cell* q = new cell(new_el);
		q->next = head;
		head = q;
	}
	char outs() {
			char a = head->info;
			delh();
			return a;
	}
	void delh() {
		cell* curr = head;
		head = head->next;
		delete curr;
	}
};

struct Rezult {
	struct cell {
		double numb;
		cell* next;
		cell(double newNumb)
			: numb(newNumb), next(NULL) {
		}//numb = newNumb
	};
	cell* head = NULL;
	void push(double new_el) {
		cell* q = new cell(new_el);
		q->next = head;
		head = q;
	}
	void delh() {
		cell* curr = head;
		head = head->next;
		delete curr;
	}
	void rez(char op) {
		double x;
		cell* curr = head;
		if (op == '+') {
			x = curr->next->numb + curr->numb;
			delh();
			head->numb = x;
		}
		if (op == '-') {
			x = curr->next->numb - curr->numb;
			delh();
			head->numb = x;
		}
		if (op == '*') {
			x = curr->next->numb * curr->numb;
			delh();
			head->numb = x;
		}
		if (op == '/') {
			x = curr->next->numb / curr->numb;
			delh();
			head->numb = x;
		}
	}
};

int main(){
	//Polish
	Stack OP;
	char IN[100]{/*"a-(b/c*(d+e))"*//*"a*(b+c)/(d-e)"*/}, OUT[100];
	int k = 0;
	cout << "Input formula: ";
	cin.getline(IN, 100);
	//cout << IN << endl;
	for (int i = 0; IN[i] != '\0'; i++) {
		if (IN[i] >= 'a' && IN[i] <= 'z') {
			OUT[k++] = IN[i];
		}
		if (IN[i] == '(') {
			OP.push(IN[i]);
		}
		if (IN[i] == ')') {
			while (OP.head->info != '(') {
				OUT[k++] = OP.outs();
			}
			OP.delh();
		}
		if (IN[i] == '+' || IN[i] == '-' || IN[i] == '*' || IN[i] == '/') {
			while (OP.head != NULL) {
				if (OP.prior(OP.head->info) < OP.prior(IN[i])) {
					break;
				}
				OUT[k++] = OP.outs();
			}
			OP.push(IN[i]);
		}
	}
	while (OP.head != NULL) {
		OUT[k++] = OP.outs();
	}
	OUT[k] = '\0';
	cout << "\nPolish: " << OUT << endl;
	return 0;

	//Rezult
	Rezult rezult;
	double a = 5.6, b = 3.2, c = 0.9, d = 1.7, e = 4.8;
	/*double a = 0.4, b = 2.3, c = 6.7, d = 5.8, e = 9.1;*/
	for (int i = 0; OUT[i] != '\0'; i++) {
		if (OUT[i] >= 'a' && OUT[i] <= 'e') {
			if (OUT[i] == 'a'){
				rezult.push(a);
			}
			if (OUT[i] == 'b') {
				rezult.push(b);
			}
			if (OUT[i] == 'c') {
				rezult.push(c);
			}
			if (OUT[i] == 'd') {
				rezult.push(d);
			}
			if (OUT[i] == 'e') {
				rezult.push(e);
			}
			//cout << OUT[i] << " = " << rezult.head->numb << endl;
		}
		if (OUT[i] == '+' || OUT[i] == '-' || OUT[i] == '*') {
			rezult.rez(OUT[i]);
		}
		if (OUT[i] == '/' && rezult.head->next->numb != 0) {
			rezult.rez(OUT[i]);
		}
		else if (OUT[i] == '/' && rezult.head->next->numb == 0) {
			cout << "Division by zero encountered! Please, enter another expression\n";
			return -1;
		}
	}
	cout << "\nRezult: " << rezult.head->numb << endl;
	return 0;
}

