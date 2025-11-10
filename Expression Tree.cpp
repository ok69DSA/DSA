#include <iostream>
#include <stack>
#include <string>
using namespace std;
struct Node {
    char data;
    Node* left;
    Node* right;
    Node(char val) {
        data = val;
        left = right = NULL;
    }
};
bool isOperator(char c) {
    return (c == '+' || c == '-' || c == '*' || c == '/' || c == '^');
}
Node* constructFromPostfix(string postfix) {
    stack<Node*> st;
    for (int i = 0; i < postfix.length(); i++) {
        char c = postfix[i];
        if (c == ' ') continue;
        if (!isOperator(c)) {
            Node* newNode = new Node(c);
            st.push(newNode);
        }
        else {
            Node* newNode = new Node(c);
            newNode->right = st.top(); 
			st.pop();
            newNode->left = st.top(); 
			st.pop();
            st.push(newNode);
        }
    }
    return st.top();
}
Node* constructFromPrefix(string prefix) {
    stack<Node*> st;
    for (int i = prefix.length() - 1; i >= 0; i--) {
        char c = prefix[i];
        if (c == ' ') continue;
        if (!isOperator(c)) {
            Node* newNode = new Node(c);
            st.push(newNode);
        }
        else {
            Node* newNode = new Node(c);
            newNode->left = st.top(); st.pop();
            newNode->right = st.top(); st.pop();
            st.push(newNode);
        }
    }   
    return st.top();
}
void inorderRecursive(Node* root) {
    if (root == NULL) return;
    inorderRecursive(root->left);
    cout << root->data << " ";
    inorderRecursive(root->right);
}
void preorderRecursive(Node* root) {
    if (root == NULL) return;   
    cout << root->data << " ";
    preorderRecursive(root->left);
    preorderRecursive(root->right);
}
void postorderRecursive(Node* root) {
    if (root == NULL) return;   
    postorderRecursive(root->left);
    postorderRecursive(root->right);
    cout << root->data << " ";
}
void inorderNonRecursive(Node* root) {
    if (root == NULL) return;
    stack<Node*> st;
    Node* curr = root;
    while (curr != NULL || !st.empty()) {
        while (curr != NULL) {
            st.push(curr);
            curr = curr->left;
        }
        curr = st.top();
        st.pop();
        cout << curr->data << " ";
        curr = curr->right;
    }
}
void preorderNonRecursive(Node* root) {
    if (root == NULL) return;
    stack<Node*> st;
    st.push(root);
    while (!st.empty()) {
        Node* curr = st.top();
        st.pop();
        cout << curr->data << " ";
        if (curr->right != NULL)
            st.push(curr->right);
        if (curr->left != NULL)
            st.push(curr->left);
    }
}
void postorderNonRecursive(Node* root) {
    if (root == NULL) return;
    stack<Node*> st1, st2;
    st1.push(root);
    while (!st1.empty()) {
        Node* curr = st1.top();
        st1.pop();
        st2.push(curr);
        if (curr->left != NULL)
            st1.push(curr->left);
        if (curr->right != NULL)
            st1.push(curr->right);
    }
    while (!st2.empty()) {
        cout << st2.top()->data << " ";
        st2.pop();
    }
}
int main() {
    int choice;
    string expression;
    Node* root = NULL;
    cout << "Choose input type:\n";
    cout << "1. Postfix Expression\n";
    cout << "2. Prefix Expression\n";
    cout << "Enter choice (1 or 2): ";
    cin >> choice;
    cin.ignore(); 
    
    if (choice == 1) {
        cout << "\nEnter Postfix Expression  "; //(e.g., ab+cd-*):
        getline(cin, expression);
        root = constructFromPostfix(expression);
    }
    else if (choice == 2) {
        cout << "\nEnter Prefix Expression : "; //(e.g., *+ab-cd)
        getline(cin, expression);
        root = constructFromPrefix(expression);
        cout << "\n PREFIX EXPRESSION: " << expression << "\n";
    }
    else {
        cout << "Invalid choice!\n";
        return 1;
    }
    
    cout << "RECURSIVE TRAVERSALS:\n";
    cout << "Inorder:   "; inorderRecursive(root); cout << "\n";
    cout << "Preorder:  "; preorderRecursive(root); cout << "\n";
    cout << "Postorder: "; postorderRecursive(root); cout << "\n\n";
    
    cout << "NON-RECURSIVE TRAVERSALS:\n";
    cout << "Inorder:   "; inorderNonRecursive(root); cout << "\n";
    cout << "Preorder:  "; preorderNonRecursive(root); cout << "\n";
    cout << "Postorder: "; postorderNonRecursive(root); cout << "\n";
    
    return 0;
}
