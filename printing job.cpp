#include<iostream>
using namespace std;
class queue {
	public :
	int *arr;
	int size;
	int rear;
	int front;
	int count; 
	queue(int s)
	{
		size=s;
		arr=new int[size];
		rear=-1;
		front=0;
		count=0;
	}
	int enqueue(int id)
	{
		if( count == size )
		{
			cout<<"full";
			return -1;
		}
		rear=(rear+1) % size; 	
		arr[rear]=id;
		count++;
	}
	int dequeue()
	{
		if(count == 0)
		{
			cout<<"Empty";
			return -1;
		}
		front=(front+1) % size;
		count--;
	}
	int display()
	{
		if( count == 0)
		{
			cout<<"Empty";
			return -1;
		}
		int curr=front;
		cout<<"Print IDs :";
		for(int i=0;i<count;i++)
		{
			cout<<arr[curr]<<"\n";
			curr=(curr+1) % size;
		}
	}
};
int main()
{
	int n;
	cout<<"Enter the size of queue :";
	cin >> n;
	queue q(n);
	int ch;
	do{
		cout<<"\n1.Add\n2.remove\n3.display\n0.Exit\n";
		cin>>ch;
		switch(ch) {
			case 1:
				int ids;
				cout<<"Enter print id";
				cin>>ids;
				
				q.enqueue(ids);
				break;	
			case 2:
				q.dequeue();
				break;
			case 3:
				q.display();
				break;
			case 0:
				cout<<"exiting";
				break;
			default :
				cout<<"Wrong choice ";	
		}
	}while(ch!=0);
}

