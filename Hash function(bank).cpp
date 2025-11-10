#include<iostream>
using namespace std;
struct account {
	int num;   // Account number 
	string name ;	// name of coustmer
	float bal;	// Balance 
	bool deleted; //Delete bool 
	bool empty;	// Space availabitity
};
class hash{
	account* table;
	int size;
	public :
		hash(int s)
		{
			size=s;
			table=new account[size];
			for(int i=0;i<size;i++)
			{
				table[i].deleted=false;
				table[i].empty=true;
			}
		}
		int hashfunction(int key)
		{
			return key%size;
		}
		void insert(int num,string name,float bal)
		{
			int index=hashfunction(num);
			int st=index;
			do{
				if(table[index].empty ||  table[ index].deleted )
				{
					table[index].name=name;
					table[index].num=num;
					table[index].bal=bal;
					table[index].empty = false;    // FIXED: Now occupied
					table[index].deleted = false; 
					return;
				}
				index=(index+1)%size; // Linear probabing 
			}while(index!=st);
			cout<<"Full";
		}
		void deleteAcc(int num)
		{
			int index=hashfunction(num);
			int st=index;
			do{
				if (table[index].empty && !table[index].deleted) 
				{
                cout << "Account not found!\n";
                return;
            	}
				if(!table[index].empty && table[index].num == num) // learn
				{
					table[index].empty=true;
					table[index].deleted=true;
					return;
				}
				index=(index+1) % size;
			} while( index!= st );
			cout<<"\nNot found\n";
			
		}
		
		void search(int num)
		{
			int index=hashfunction(num);
			int st=index;
			do{
				if ( table[index].empty && !table[index].deleted) // learn this condition
				{
                cout << "Account not found!\n";
                return;
            	}
				if( !table[index].empty && table[index].num == num)  
        	{
            	cout<<"\nFound:";
            	cout<<table[index].name<<"\n";
            	cout<<table[index].num<<"\n";
            	cout<<table[index].bal<<"\n";
           		return;
        	}					
				index = (index + 1 ) % size; 
			}while(index!=st);
			cout<<"not found";
		}
		
		
		void display() 
		{
        	cout << "\n----- Hash Table -----\n";
        	for (int i = 0; i < size; i++) {
            	if ( !table[i].empty) {
                	cout << "[AccNo: " << table[i].num
                    << ", Name: " << table[i].name
                    << ", Balance: " << table[i].bal << "]";
            	}
            cout << endl;
    	}
		}
};
int main()
{
	int n;
	cout<<"Enter size :";
	cin>>n;
	hash h(n);
	int ch;
	do{
		cout<<"\n1.Add\n2.Remove.\n3.display\n4.Search\n0.Exit";
		cin>>ch;
		
		int num,bal;
		string name;
		switch(ch)
		{
			case 1:
				cout<<"Enter name , acc_number,balance :";
				cin>>name>>num>>bal;
				h.insert(num,name,bal);
				break;
			case 2:
				cout<<"Removed";
				cout<<"Enter account number :";
				cin>>num;
				h.deleteAcc(num);
				break;
			case 3:
				h.display();
				break;
			case 4:
				cout<<"Enter account :";
				cin>>num;
				h.search(num);
				break;
			case 0:
				cout<<"Exiting";
				break;
			default:	
				cout<<"invalid";
				break;
		}
	}while(ch!=0);
}
