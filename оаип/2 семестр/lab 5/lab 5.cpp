#include <iostream>
using namespace std;

struct Tree {
	struct list {
		int numb;
		char* info;
		list* left;
		list* right;
		list(int newNumb, char* newInfo)
			: numb(newNumb), info(newInfo), left(NULL), right(NULL) { }
		~list() {
			delete info;
		}
	};
	list* root = NULL;

	void addList() {
		cout << "write new information:\n";
		cout << "text: ";
		char* info = new char[100];
		cin.ignore();
		cin.get(info, 100, '\n');
		cout << "key: ";
		int Newnumb;
		cin >> Newnumb;

		list* q = new list(Newnumb, info);
		if (root == NULL) {
			root = q;
		}
		else
		{
			list* prev = root;
			list* t = root;
			while(t){
				prev = t;
				if (Newnumb == t->numb) {
					cout << "keys must be uniq!\n";
					return;
				}
				else if (Newnumb < t->numb) t = t->left;
				else t = t->right;
			}
			if (Newnumb < prev->numb) prev->left = q;
			else prev->right = q;
		}
	}

	void deleteK(int key) {
		list* del = root;
		list* prev_d = NULL;
		while (del != NULL && del->numb != key) {
			prev_d = del;
			if (del->numb > key) del = del->left;
			else del = del->right;
		}
		if (del == NULL) {
			cout << "no key!\n";
			return;
		}
		if (del->left == NULL && del->right == NULL) {
			delete del;
			if (prev_d) {
				if (prev_d->numb > key)
					prev_d->left = NULL;
				else prev_d->right = NULL;
			}
			else root = NULL;
			return;
		}

		list* chan;
		list* prev_ch = del;
		if (del->right == NULL) chan = del->left;
		else if (del->left == NULL) chan = del->right;
		else
		{
			chan = del->left;
			while (chan->right) {
				prev_ch = chan;
				chan = chan->right;
			}
		}
		if (prev_ch == del) chan->right = del->left;
		else
		{
			chan->right = del->right;
			prev_ch->right = chan->left;
			chan->left = prev_ch;
		}

		if (del == root) root = chan;
		else
		{
			if (del->numb < prev_d->numb) prev_d->left = chan;
			else prev_d->right = chan;
		}
		cout << "delete " << del->info << endl;
		delete del;
	}

	void print_dir(list* inf) {//pref = priamoj
		if (inf) {
			cout << inf->numb << " ";
			print_dir(inf->left);
			print_dir(inf->right);
		}
	}

	void print_incr(list* inf) {//infix = vozrastanie key
		if (inf) {
			print_incr(inf->left);
			cout << inf->numb << " ";
			print_incr(inf->right);
		}
	}

	void print_back(list* inf) {//postf = obratnij
		if (inf) { 
			print_back(inf->left);
			print_back(inf->right);
			cout << inf->numb << " ";
		}
	}

	bool search = false;
	void searchK(list* temp, int key) {
		if (temp) {
			if (temp->numb == key) {
				cout << "Searching information: " << temp->info << endl;
				search = true;
			}
			searchK(temp->left, key);
			searchK(temp->right, key);
		}
	}

	int amount = 0;
	void individ(list* temp, char letter) {
		if (temp) {
			if (letter == temp->info[0]) amount++;
			individ(temp->left, letter);
			individ(temp->right, letter);
		}
	}

	void del_tree(list* temp) {
		if (temp) {
			del_tree(temp->left);
			del_tree(temp->right);
			delete temp;
		}
	}

	void balanceTree() {
		int count = countNodes(root);

		list** nodes = new list * [count];
		int index = 0;

		storeNodesArray(root, nodes, index);
		root = buildBalancedTreeArray(nodes, 0, count - 1);

		delete[] nodes;
	}

	int countNodes(list* node) {
		if (node == NULL) return 0;
		return 1 + countNodes(node->left) + countNodes(node->right);
	}

	void storeNodesArray(list* node, list** nodes, int& index) {
		if (node == NULL) return;

		storeNodesArray(node->left, nodes, index);
		nodes[index++] = node;
		storeNodesArray(node->right, nodes, index);
		node->left = node->right = NULL;
	}

	list* buildBalancedTreeArray(list** nodes, int start, int end) {
		if (start > end) return NULL;

		int mid = (start + end) / 2;
		list* node = nodes[mid];
		node->left = buildBalancedTreeArray(nodes, start, mid - 1);
		node->right = buildBalancedTreeArray(nodes, mid + 1, end);
		return node;
	}

	void printTreeNumbers(list* node, int level = 0, char prefix = ' ') {
		if (node != NULL) {
			printTreeNumbers(node->right, level + 1, '/');
			for (int i = 0; i < level; i++) {
				cout << "    ";
			}
			cout << prefix << "-- " << node->numb << endl;
			printTreeNumbers(node->left, level + 1, '\\');
		}
	}
};

int main() {
	Tree tree;
	int oper; int key;
	while (true) {
		cout << "\n\nchoose operation:\n"
			"0 - add list\n"
			"1 - balance tree\n"
			"2 - search information by key\n"
			"3 - delete information by key\n"
			"4 - prefix print information from tree\n"
			"5 - infix print information from tree\n"
			"6 - postfix print information from tree\n"
			"7 - individual task\n"
			"8 - print tree\n"
			"9 - exit(clear tree)\n";
		cin >> oper;
		switch (oper) {
		case 0: tree.addList();
			break;
		case 1: tree.balanceTree();
			break;
		case 2: cout << "key: ";
			cin >> key;
			tree.searchK(tree.root, key);
			if (tree.search == false) cout << "no key!\n";
			tree.search = false;
			break;
		case 3: cout << "key: ";
			cin >> key;
			tree.deleteK(key);
			break;
		case 4: tree.print_dir(tree.root);
			cout << endl;
			break;
		case 5: tree.print_incr(tree.root);
			cout << endl;
			break;
		case 6: tree.print_back(tree.root);
			cout << endl;
			break;
		case 7: cout << "letter: ";
			char letter;
			cin >> letter;
			tree.individ(tree.root, letter);
			cout << "records in tree begin with this letter: " << tree.amount;
			tree.amount = 0;
			break;
		case 8: tree.printTreeNumbers(tree.root);
			break;
		case 9: tree.del_tree(tree.root);
			return 0;
		default: break;
		}
	}
}