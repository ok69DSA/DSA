#include<iostream>
using namespace std;
class node{
	public :
	int ID;
	string name;
	string track;
	node*next;
	node*prev;
		node(int id,string n,string t)
		{
			ID=id;
			name=n;
			track=t;
			next=NULL;	
			prev=NULL;
		}
};
class queue{
	public :
	node*head;
	node*tail;
	queue()
	{
		head=tail=NULL;
	}
	void enqueue(int id,string name,string track)
	{
		node* newnode=new node(id,name,track);
		if(head== NULL && tail == NULL)   
		{
			head=tail=newnode;
			newnode->next=head;
			newnode->prev=head;
			return;
		}
		newnode->next=head;
		newnode->prev=tail;
		tail->next=newnode;
		head->prev=newnode;
		head=newnode;	
	}
	void insertat(int id,string name,string track,int key)
	{
		node* newnode=new node(id,name,track);
	
		if (head == NULL) {
            cout << "\nPlaylist is empty! Adding as first song.\n";
            enqueue(id, name, track);
            return;
        }
	
		node* temp=head;

		bool found = false;
		do {
			if(temp->ID == key) {
				found = true;
				break;
			}
			temp = temp->next;
		} while(temp != head);
		if(!found)
		{
			cout<<"\n Not found";
			return;
		}
	
		newnode->next=temp->next;
		newnode->prev=temp;

		temp->next->prev=newnode;
		temp->next=newnode;
		
		if (temp == tail) {
            tail = newnode;
        }
	}
	void deleted(int key)
	{
		if(head== NULL && tail == NULL)   
		{
			cout<<"\nEmpty\n";
			return;
		}
		node*temp=head;

		bool found = false;
		do {
			if(temp->ID == key) {
				found = true;
				break;
			}
			temp = temp->next;
		} while(temp != head);
		

		if(!found)
		{
			cout<<"Not found";
			return;
		}
		
		if(temp->next==temp) //only one node
		{
			head=tail=NULL;
			delete temp;
			return;
		}
		if(temp==head) //if we have to delete head
		{
			head=head->next;
			head->prev=tail;
			tail->next=head;
			delete temp;
			return;
		}
		if(temp==tail)
		{
			tail=tail->prev;
			tail->next=head;
			head->prev=tail;
			delete temp;
			return;
		}
        temp->prev->next = temp->next;
        temp->next->prev = temp->prev;
        delete temp; 
	}
	void display_forward()
	{
		if(head==NULL && tail==NULL)
		{
			cout<<"\nEmpty\n";
			return;
		}
		node*temp=head;
		do
		{
			cout<<"["<<temp->ID<<" "<<temp->name<<" "<<temp->track<<" "<<"]"<<endl;
			temp=temp->next;
		}while(temp!=head);
	}
	
	void display_backward()
	{
		if(head==NULL && tail==NULL)
		{
			cout<<"\nEmpty\n";
			return;
		}
		node*temp=tail;
		do
		{
			cout<<"["<<temp->ID<<" "<<temp->name<<" "<<temp->track<<" "<<"]"<<endl;
			temp=temp->prev;
		}while(temp!=tail);
	}
};
int main()
{
	queue q;
	
	int ch;
	do{
		cout<<"\n0.Add at Beginning\n1.Add\n2.remove\n3.display forward\n4.display backward\n5.Exit\n";
		cout<<"Enter choice: "; 
		cin>>ch;
		string name,track;
		int id,key;
		
		switch(ch)
		{
			case 0:
				cout<<"\nEnter name , track , ID: "; 
				cin>>name>>track>>id;
				q.enqueue(id,name,track);
				break;				
			case 1:
				cout<<"\nEnter name , track , ID: ";
				cin>>name>>track>>id;
				cout<<"\nInsert After ID: "; 
				cin>>key;
				q.insertat(id,name,track,key);
				break;
			case 2:
				cout<<"\nEnter ID to Delete: ";
				cin>>key;
				q.deleted(key);
				break;
			case 3:
				q.display_forward();
				break;
			case 4:
				q.display_backward();
				break;
			case 5:
				cout<<"\nExiting...\n";
				break;
			default :
				cout<<"\nInvalid choice\n";
				break;	
		}
	}while(ch != 5);
	
	return 0; 
}
