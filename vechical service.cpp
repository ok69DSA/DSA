#include<iostream>
using namespace std;
class node{
	public :
		int vechical;
		string name;
		string type;
		node*prev;
		node*next;
		node(int vechical_no,string o_name,string s_type){
			vechical=vechical_no;
			name=o_name;
			type=s_type;
			prev=NULL;
			next=NULL;	
		}
};
class list{
	public :
		node* head;
		node* tail;
		list()
		{
			head=NULL;
			tail=NULL;
			return;
		}
		void add_head(int vechical_no,string o_name,string s_type)
		{
			node *newnode=new node(vechical_no,o_name, s_type);
			if(head==NULL)
			{
				head=tail=newnode;
			}
			newnode->next=head;
			head->prev=newnode;
			head=newnode;
		}
		
		void add_tail(int vechical_no,string o_name,string s_type)
		{
			node *newnode=new node(vechical_no,o_name, s_type);
			if(head==NULL){
				head=tail=newnode;
				return;
			}
			tail->next=newnode;
			newnode->prev=tail;
			tail=newnode;
		}
		
		void remove_head()
		{
			if(head==NULL)
			{
				cout<<"Empty";
				return ;
			}
			node* temp=head;
			head=head->next;
			head->prev=NULL;
			temp->next=NULL;
			delete temp;
		}
		void remove_tail()
		{
			if(head==NULL)
			{
				cout<<"Empty";
				return;
			}
			node *temp=tail;
			tail=tail->prev;
			tail->next=NULL;
			temp->prev=NULL;
			delete temp;
		}
		void display_forward()
		{
			if(head==NULL)
			{
				cout<<"Empty";
			}
			node*temp=head;
			while(temp!=NULL)
			{
				cout<<"\nVechical no:"<<temp->vechical;
				cout<<"\nName:"<<temp->name;
				cout<<"\ntype :"<<temp->type;
				temp=temp->next;
			}
		}
		void display_backward()
		{
			if(head==NULL)
			{
				cout<<"Empty";
			}
			node*temp=tail;
			while(temp!=NULL)
			{
				cout<<"\nVechical no:"<<temp->vechical;
				cout<<"\nName:"<<temp->name;
				cout<<"\ntype :"<<temp->type;
				temp=temp->prev;
			}
		}
		void insertat(int vechical_no,string o_name,string s_type,int key)
		{
			node *newnode=new node(vechical_no,o_name, s_type);
			if(head==NULL){
				cout<<"Empty";
				return;
			}
			node*temp=head;
			while(temp!=NULL && temp->vechical != key)
			{
				temp=temp->next;	
			}
			if(temp==NULL)
			{
				cout<<"Not found";
				return ;
			}
			node*p=temp->next;
			newnode->next=temp->next;
			p->prev=newnode;
			temp->next=newnode;
			newnode->prev=temp;
		}
		void search(int key)
		{
			if(head==NULL)
			{
				cout<<"Empty";
				return ;
			}
			node*temp = head;
			while(temp!=NULL && temp->vechical != key)
			{
				temp=temp->next;
			}
			if(temp==NULL)
			{
				cout<<"\nNot found";
				temp=temp->next;
				return;
			}
			cout<<"\nName :"<<temp->name;
			cout<<"\nvechical no :"<<temp->vechical;
			cout<<"\ntype :"<<temp->type;
		}
};

int main()
{
	list ll;
	int ch;
	do{
		cout << "\n=== Vehicle Service Center Menu ===\n";
        cout << "1. Add Vehicle at Beginning\n";
        cout << "2. Add Vehicle at End\n";
        cout << "3. Remove Vehicle from Beginning\n";
        cout << "4. Remove Vehicle from End\n";
        cout << "5. Display Vehicles (Forward)\n";
        cout << "6. Display Vehicles (Backward)\n";
        cout << "7. Insert Vehicle After Specific Number\n";
        cout << "8. Search Vehicle by Number\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: "; 
        cin >> ch;
			
		int no, key;
        string name, type;
        
		switch(ch)
		{
			case 1:
            cout << "Enter Vehicle No, Owner Name, Service Type: ";
            cin >> no >> name >> type;
            ll.add_head(no, name, type);
            break;
        case 2:
            cout << "Enter Vehicle No, Owner Name, Service Type: ";
            cin >> no >> name >> type;
            ll.add_tail(no, name, type);
            break;
        case 3:
            ll.remove_head();
            break;
        case 4:
            ll.remove_tail();
            break;
        case 5:
            ll.display_forward();
            break;
        case 6:
            ll.display_backward();
            break;
        case 7:
            cout << "Enter new Vehicle No, Owner Name, Service Type, and Vehicle No after which to insert: ";
            cin >> no >> name >> type >> key;
            ll.insertat(no, name, type, key);
            break;
        case 8:
            cout << "Enter Vehicle No to search: ";
            cin >> key;
            ll.search(key);
            break;
        case 0:
            cout << "Exiting program.\n";
            break;
        default:
            cout << "Invalid choice.\n";
		}
	}while(ch != 0);
	return 0;
}
