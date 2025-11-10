#include<iostream>
using namespace std;
class node{
	public :
		int data;
		node * left;
		node* right;
		node(int val)
		{
			data=val;
			left=NULL;
			right=NULL;
		}
};
node* insert (node*root, int val)
{
	node* newnode= new node(val);
	if(root==NULL)
	{
		root=newnode;
		return root;
	}
	else if(root->data < val)
	{
		root->right=insert(root->right,val);
	}
	else if(root->data > val)
	{
		root->left=insert(root->left,val); 
	}
	return root;
}	
bool search(node*root , int key)
{
	if(root==NULL)
	{
		cout<<"Not Found";
		return false;
	}
	if(root->data == key)
	{
		cout<<"Found";
		return true;
	}
	else if(root->data > key)
	{
		return  search(root->left,key);
	}
	else if(root->data < key)
	{
		return  search(root->right,key);
	}
}
node* getinorder(node* root)
	{
		
		while(root->left != NULL)
		{
				root=root->left;
		}
		return root;
	}
node* deleted(node*root , int key)
{
	if(root==NULL)
	{
		return NULL;
	}
	if(root->data > key)
	{
		root->left = deleted(root->left,key);
	}
	else if(root->data < key)
	{
		root->right = deleted(root->right,key);
	}
	else 
	{
		if(root->left==NULL)
		{
			root=root->right;
			return root;	
		}	
		else if(root->right == NULL)
		{
			root=root->left;
			return root;	
		}
		else if(root->left== NULL && root->right == NULL)
		{
			delete root;
			return NULL;
		}
		else 
		{
			node* IS = getinorder(root->right);
            root->data = IS->data;
            root->right = deleted(root->right, IS->data);
		}
	}
	return root;
}
	void inorder(node* root)
	{
		if(root==NULL)
		{
			return;
		}
		inorder(root->left);
		cout<<root->data<<" ";
		inorder(root->right); 
	}

int main()
{
	int ch;
	node*root=NULL;
	do{
		cout<<"\n1.Add\n2.Remove\n3.search\n4.Display\n";
		cout<<"Enter Your choice:";
		cin>>ch;
		int val,key,tar;
		
		switch(ch)
		{
			case 0:
				cout<<"Existing";
				break;
			case 1:
				cout<<"Enter value:";
				cin>>val;
				root=insert(root,val);
				break;
			case 2:
				cout<<"Remove :";
				cin>>key;
				root=deleted(root,key);
				break;
			case 3:
				cout<<"Search num:";
				cin>>tar;
				search(root,tar);
				break;
			case 4:
				inorder(root);
				break;
				
			default:
				cout<<"Invalid choice ...";
				break;
		}
	}while(ch!=0);
}

