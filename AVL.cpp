#include <iostream>
using namespace std;
class node {
public:
    int id;
    string name, dept;
    node *left, *right;
    int height;
    node(int i, string n, string d) {
        id = i;
        name = n;
        dept = d;
        left = NULL;
        right = NULL;
        height = 1;
    }
};
int height(node *n) {
    if (n == NULL){
        return 0;
    }
    else{
        return n->height;
	}
}
int getBalance(node *n) {
    if (n == NULL){
        return 0;
	}
	else{
        return height(n->left) - height(n->right);
	}	
}
node* rightRotate(node *y) {
    node *x = y->left;
    node *T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;

    return x;
}

node* leftRotate(node *x) {
    node *y = x->right;
    node *T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;

    return y;
}

node* insert(node *root, int id, string name, string dept) {
    if (root == NULL)
        return new node(id, name, dept);

    if (id < root->id)
    {
        root->left = insert(root->left, id, name, dept);
	}
	else if (id > root->id)
    {
	    root->right = insert(root->right, id, name, dept);
	}
	else
        return root;

    root->height = 1 + max(height(root->left), height(root->right));
    int balance = getBalance(root);

    // LL
    if (balance > 1 && id < root->left->id)
        return rightRotate(root);
    // RR
    if (balance < -1 && id > root->right->id)
        return leftRotate(root);
    // LR
    if (balance > 1 && id > root->left->id) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    // RL
    if (balance < -1 && id < root->right->id) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

node* minValueNode(node* n) {
    node* cur = n;
    while (cur->left != NULL){
        cur = cur->left;
    }
    return cur;
}

node* deleteNode(node* root, int id) {
    if (root == NULL)
        return root;

    if (id < root->id)
        root->left = deleteNode(root->left, id);
    else if (id > root->id){
        root->right = deleteNode(root->right, id);
    }
    else {
        if (root->left == NULL || root->right == NULL) {
            node* temp;
            if (root->left != NULL)
                temp = root->left;
            else
                temp = root->right;

            if (temp == NULL) {
                temp = root;
                root = NULL;
            } else {
                *root = *temp;
            }
            delete temp;
        } else {
            node* temp = minValueNode(root->right);
            root->id = temp->id;
            root->name = temp->name;
            root->dept = temp->dept;
            root->right = deleteNode(root->right, temp->id);
        }
    }
    if (root == NULL)
        return root;

    root->height = 1 + max(height(root->left), height(root->right));
    int balance = getBalance(root);

    // LL
    if (balance > 1 && getBalance(root->left) >= 0){
        return rightRotate(root);
    }
    // LR
    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    // RR
    if (balance < -1 && getBalance(root->right) <= 0) {
        return leftRotate(root);
    }
    // RL
    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

void search(node* root, int id) {
    if (root == NULL) {
        cout << "Employee not found\n";
        return;
    }
    if (id == root->id) {
        cout << "Found: " << root->id << " " << root->name <<root->dept << "\n";
    } else if (id < root->id) {
        search(root->left, id);
    } else {
        search(root->right, id);
    }
}

void inorder(node* root) {
    if (root == NULL)
        return;
    inorder(root->left);
    cout << root->id << " " << root->name << " " << root->dept << endl;
    inorder(root->right);
}

int main() {
    node* root = NULL;
    int choice, id;
    string name, dept;

    while (1) {
        cout << "1. Add Employee\n";
        cout << "2. Delete Employee\n";
        cout << "3. Search Employee\n";
        cout << "4. Display Employees (Inorder)\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "Enter ID, Name, Department: ";
            cin >> id >> name >> dept;
            root = insert(root, id, name, dept);
        }
        else if (choice == 2) {
            cout << "Enter Employee ID to delete: ";
            cin >> id;
            root = deleteNode(root, id);
        }
        else if (choice == 3) {
            cout << "Enter Employee ID to search: ";
            cin >> id;
            search(root, id);
        }
        else if (choice == 4) {
            cout << "\nEmployee Records (Inorder):\n";
            inorder(root);
        }
        else if (choice == 5) {
            cout << "Exiting...\n";
            break;
        }
        else {
            cout << "Invalid choice! Try again.\n";
        }
    }
    return 0;
}
