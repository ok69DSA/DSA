#include<iostream>
using namespace std;
struct person{
	int id;
	string name;
	string type;
};
class queue{
	
	person *table;
	int size;
	int front;
	int rear;
	public :
		queue(int s)
		{
			size=s;
			table=new person[size];
			front=-1;
			rear=-1;
		}
		void enqueue(int id,string name,string type)
		{
			if(rear==size-1)
			{
				cout<<"FULL";
				return;
			}
			if(rear==-1 &&front==-1)
			{
				front=0;
			}
			rear++;
			table[rear].id= id;
			table[rear].name=name;
			table[rear].type=type;
		}
		void dequeue()
		{
			if(front>rear || front==-1)
			{
				cout<<"Empty";
				return;
			}
			front++;
			cout<<"Element Removed";
			if(front>rear)
			{
				front=rear=-1;
			}
		}
		void display()
		{
			if( front > rear || front==-1)
			{
				cout<<"Empty ";
				return;
			}
			for(int i=front;i<=rear;i++)
			{
				cout<<"[ Name :"<<table[i].name<<" ID :"<<table[i].id<<" Type :"<<table[i].type<<"]"<<endl;
			}
		}
};
int main()
{
	int size;
	cout<<"Enter size of Queue:";
	cin>>size;
	queue q(size);
	
	int ch;
	do{
		cout<<"\n1.enqueue\n2.dequeue\n3.display\n0.Exit";
		cout<<"Enter choice Number  :";
		cin>>ch;
		int id;
		string name,type;
		switch(ch){
			case 1:
				cout<<"\nEnter ID,Name,and type:";
				cin>>id>>name>>type;
				q.enqueue(id,name,type);
				break;
			case 2:
				q.dequeue();
				
				break;
			case 3:
				cout<<"=== List ===";
				q.display();
				break;
			case 0:
				cout<<"Exit";
				break;
			default :
				cout<<"Invalid choice ";
				break;
				
		}
	}while(ch!=0);
}
