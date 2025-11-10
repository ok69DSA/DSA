#include<iostream>
using namespace std;
class node
	{
		public :
		int ID;
		string title;
		string name;
		node*next;
		node(int id,string t,string author){
			ID=id;
			title=t;
			name=author;
			next=NULL;
		}
	};
class list{
	public:
	node*head;
	node*tail;
	list()
	{
		head=tail=NULL;
	}
	void add_head (int id,string title,string author)
	{
		node*newnode=new node(id,title,author);
		if(head==NULL)
		{
			head=tail=newnode;
			return;
		}
		newnode->next=head;
		head=newnode;
	}
	void add_tail(int id,string title,string author)
	{
		node*newnode=new node(id,title,author);
		if(head==NULL)
		{
			head=tail=newnode;
			return;
		}
		tail->next=newnode;
		tail=newnode;
	}
	void atinsert(int id,string title,string author,int key)
	{
		node*newnode=new node(id,title,author);
		if(head==NULL)
		{
			head=tail=newnode;
			return;
		}
		node*temp=head;
		while(temp!=NULL && temp->ID != key)
		{
			temp=temp->next;
		}
		if(temp == NULL) {
        cout << "Key ID not found!\n";
        delete newnode;
        return;
    	}
		newnode->next=temp->next;
		temp->next=newnode;
	}
/*	void delete_head()
	{
		if(root==NULL)
		{
			cout<<"Empty";
			return;
		}
		node*temp=head;
		head=head->next;
		temp->next=NULL;
	} */
	void deleted(int id)
	{
		if(head==NULL)
		{
			cout<<"Empty";
			return;
		}
		if (head->ID == id) {
            node* temp = head;
            head = head->next;
            delete temp;
            return;
        }
		node*temp=head;
		while(temp->next!=NULL && temp->next->ID != id)
		{
			temp=temp->next;
		}
		if(temp->next==NULL)
		{
			cout<<"Not found";
			return;
		}
		node*curr=temp->next;
		temp->next=temp->next->next;
		curr->next=NULL;
		delete curr;
	}
	void search(int id)
	{
		if(head==NULL)
		{
			cout<<"Not Found";
			return;
		}
		if(head->ID == id)
		{
			cout<<"Found";
			return;
		}
		node*curr=head;
		while(curr!=NULL && curr->ID != id)
		{
			curr=curr->next;
		}
		if(curr == NULL)
		{
			cout<<"\n Not Found";
			return;
		}
		cout<<"\nFound";
	}
	
	void display()
	{
		if(head==NULL)
		{
			cout<<"NULL";
			return;
		}
		node*temp=head;
		while(temp!=NULL)
		{
			cout<<"\nName of Author:"<<temp->name;
			cout<<"\nTitle:"<<temp->title;
			cout<<"\nID"<<temp->ID;
			temp=temp->next;
		}
	}
};
int main()
{
	list ll;
	int ch;
	do{
		cout << "1. Insert Book at Beginning\n";
        cout << "2. Insert Book at End\n";
        cout << "3. Insert Book at Specific Position\n";
        cout << "4. Delete Book by ID\n";
        cout << "5. Search Book by ID\n";
        cout << "6. Display All Books\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> ch;
        int ID,key;
		string title;
		string name;
        switch(ch)
        {
        	case 1:
        		cout<<"\nEnter ID:";
        		cin>>ID;
        		cout<<"\nEnter Title:";
        		cin>>title;
        		cout<<"\nEnter Author name:";
        		cin>>name;
				ll.add_head(ID,title,name);
				break;
			case 2:
				cout<<"\nEnter ID:";
        		cin>>ID;
        		cout<<"\nEnter Title:";
        		cin>>title;
        		cout<<"\nEnter Author name:";
        		cin>>name;
        		ll.add_tail(ID,title,name);
        		break;
        	case 3:
        		cout<<"\nEnter ID:";
        		cin>>ID;
        		cout<<"\nEnter Title:";
        		cin>>title;
        		cout<<"\nEnter Author name:";
        		cin>>name;
        		cout<<"\nInsert After:";
        		cin>>key;
        		ll.atinsert(ID,title,name,key);
        		break;
        	case 4:
        		cout<<"\nEnter ID to delete :";
        		cin>>key;
        		ll.deleted(key);
        		break;
        	case 5:
        		cout<<"\nEnter ID to search :";
        		cin>>key;
        		ll.search(key);
        		break;
        	case 6:
        		ll.display();
        		break;
        	case 0:
        		cout<<"\nExiting";
				break;
			default :
				cout<<"Invalid choice ";
				break;
		}
	}while(ch != 0);
}
