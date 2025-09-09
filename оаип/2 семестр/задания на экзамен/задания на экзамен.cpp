#include <iostream>
using namespace std;

//task 1

struct stack{
	struct cell {
		int info;
		cell* next;
		cell(int newInfo)
			: info(newInfo), next(NULL) { }
	};
	cell* head = NULL;

	void push() {
		cout << "new info: ";
		int newInf;
		cin >> newInf;
		cell* q = new cell(newInf);
		q->next = head;
		head = q;
	}

	void print() {
		cell* curr = head;
		while (curr) {
			cout << curr->info << " ";
			curr = curr->next;
		}
		cout << endl;
	}

	void swap_HandMax() {
		cell* curr = head; cell* max = head;
		while (curr->next) {
			curr = curr->next;
			if (curr->info > max->info) {
				max = curr;
			}
		}
		if (max == head) {
			return;
		}

		cell* prev = head;
		while (prev->next != max) {
			prev = prev->next;
		}

		cell* head0 = head; cell* nhead = head->next;
		prev->next = head;
		head->next = max->next;
		max->next = nhead;
		cout << head0->next->info << endl;
		head = max;

		print();
	}

	void del() {
		cell* curr;
		while (head) {
			curr = head;
			head = head->next;
			delete curr;
		}
	}
};

//task 4

struct deque {
	struct cell {
		int info;
		cell* next, * prev;
		cell(int newInfo)
			: info(newInfo), next(NULL), prev(NULL) { }
	};
	cell* head = NULL; 
	cell* tail = NULL;

	void push() {
		cout << "new info: ";
		int newInfo;
		cin >> newInfo;
		cell* q = new cell(newInfo);

		if (!head) {
			head = q;
			tail = q;
		}
		else
		{
			q->prev = tail;
			tail->next = q;
			tail = q;
		}
	}

	void print() {
		cell* curr = head;
		while (curr) {
			cout << curr->info << " ";
			curr = curr->next;
		}
		cout << endl;
	}

	void swap_TandMin() {
		cell* curr = head; cell* min = head;
		while (curr->next) {
			curr = curr->next;
			if (curr->info < min->info) {
				min = curr;
			}
		}
		if (min == tail) {
			return;
		}
		cell* nextmin = min->next;

		cell* pretail = tail->prev;
		//cout << 1 << endl; 
		nextmin->prev = tail;
		tail->next = nextmin;
		if (min == head) {
			tail->prev = NULL;
			head = tail;
		}
		else
		{
			cell* premin = min->prev;
			premin->next = tail;
			tail->prev = premin;
		}
		min->prev = pretail;
		pretail->next = min;
		min->next = NULL;
		tail = min;

		print();
	}

	void del() {
		cell* curr;
		while (head) {
			curr = head;
			head = head->next;
			delete curr;
		}
	}
};

//task 34

int rec34(int numb) {
	int amount = 0;
	if ((numb % 10) % 2 == 1) {
		amount++;
	}
	numb /= 10;
	if (!numb) {
		return amount;
	}
	amount += rec34(numb);
	return amount;
}

//task 35

int rec35(int numb) {
	if (!numb) {
		return 0;
	}
	int max = rec35(numb/10);
	if (max < numb % 10) {
		return numb % 10;
	}
	else return max;
}

//task 36

int rec36(int numb) {
	if (!numb) {
		return 0;
	}
	int sum = rec36(numb / 10);
	if (numb % 10 % 2 == 1) {
		sum += numb % 10;
	}
	return sum;
}

//task 37

int rec37(int numb) {
	if (!numb) {
		return 0;
	}
	int sum = rec37(numb / 10);
	if (numb % 10 % 2 == 0) {
		sum += numb % 10;
	}
	return sum;
}

//task 38

int rec38(int numb) {
	int amount = 0;
	if ((numb % 10) % 2 == 0) {
		amount++;
	}
	numb /= 10;
	if (!numb) {
		return amount;
	}
	amount += rec38(numb);
	return amount;
}

//task 39

int min(int arr[], int size) {
	if (size == 1) {
		return arr[size-1];
	}
	else
	{
		size--;
		return arr[size] < min(arr, size) ? arr[size] : min(arr, size);
	}
}

//task 40

int max(int arr[], int size) {
	if (size == 1) {
		return arr[size - 1];
	}
	else
	{
		size--;
		return arr[size] > max(arr, size) ? arr[size] : max(arr, size);
	}
}

//task 41

bool palindrom(char arr[], int length) {
	if (length == strlen(arr) / 2) {
		return 1;
	}
	if (arr[length - 1] == arr[strlen(arr) - length]) {
		return palindrom(arr, length - 1);
	}
	else return 0;
}

//int main() {
	//task 1
	/*stack Stack;
	cout << "task 1:" << endl;
	for (int i = 0; i < 7; i++) {
		Stack.push();
	}
	Stack.print();

	Stack.swap_HandMax();

	Stack.del();*/

	//task 4
	/*deque Deque;
	cout << "task 4:" << endl;
	for (int i = 0; i < 8; i++) {
		Deque.push();
	}
	Deque.print();

	Deque.swap_TandMin();

	Deque.del();*/

	//task 34
	/*int numb;
	cout << "task 34:" << endl << "write numb: ";
	cin >> numb;
	cout << "result: " << rec34(numb);*/

	//task 35
	/*int numb;
	cout << "task 35:" << endl << "write numb: ";
	cin >> numb;
	cout << "result: " << rec35(numb);*/

	//task 36
	/*int numb;
	cout << "task 36:" << endl << "write numb: ";
	cin >> numb;
	cout << "result: " << rec36(numb);*/
	
	//task 37
	/*int numb;
	cout << "task 37:" << endl << "write numb: ";
	cin >> numb;
	cout << "result: " << rec37(numb);*/

	//task 38
	/*int numb;
	cout << "task 38:" << endl << "write numb: ";
	cin >> numb;
	cout << "result: " << rec38(numb);*/

	//task 39
	/*int arr[10];
	cout << "task 39:" << endl;
	for (int i = 0; i < 10; i++) {
		cout << "element of array: ";
		cin >> arr[i];
	}
	cout << "result: " << min(arr, 10);*/

	//task 40
	/*int arr[10];
	cout << "task 40:" << endl;
	for (int i = 0; i < 10; i++) {
		cout << "element of array: ";
		cin >> arr[i];
	}
	cout << "result: " << max(arr, 10);*/

	//task 41
	/*char str[1000];
	cout << "write string: ";
	cin.getline(str, 1000);
	if (palindrom(str, strlen(str))) {
		cout << "it's palindrom";
	}
	else
	{
		cout << "it's not palindrom";
	}*/

//	cout << endl;
//	return 0;
//}

struct cell {
	int info = 0;
	cell* next = NULL;
};
cell* head1 = NULL;
cell* head2 = NULL;

int main() {
	//task 28
	int elem;
	for (int i = 0; i < 9; i++) {
		cell* temp = new cell;
		cout << "write new element: ";
		cin >> elem;
		temp->info = elem;
		if (!head1) {
			head1 = temp;
		}
		else
		{
			temp->next = head1;
			head1 = temp;
		}
	}

	cell* curr = head1;
	for (int i = 0; i < 9; i++) {
		cout << curr->info << " ";
		curr = curr->next;
	}
	cout << endl;

	head2 = head1;
	head1 = head1->next;
	head2->next = head1->next;
	head1->next = head2->next->next;
	head2->next->next = head1->next->next;
	head1->next->next = head2->next->next->next;
	head2->next->next->next = head1->next->next->next;
	head1->next->next->next = head2->next->next->next->next;
	head2->next->next->next->next = head1->next->next->next->next;
	head1->next->next->next->next = NULL;
	head2->next->next->next->next->next = NULL;
	
	while (current)
	{
		Stack* node = new Srack;
		node.val = current.val;
		node.next = head2;
		head2 = node;

		current = current.next.next;
	}

	Sttack temp1 temp2;


	cell* curr1 = head1;
	for (int i = 0; i < 4; i++) {
		cout << curr1->info << " ";
		curr1 = curr1->next;
	}
	cout << endl;

	cell* curr2 = head2;
	for (int i = 0; i < 5; i++) {
		cout << curr2->info << " ";
		curr2 = curr2->next;
	}
	cout << endl;

	/*cell* temp = NULL;
	int element = 33;
	temp = new cell;
	temp->info = element;*/
	return 0;
}