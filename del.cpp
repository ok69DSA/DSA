#include<iostream>
using namespace std;
struct account{
  int num;
  string name;
  int bal;
  bool empty;
  bool deleted;
};
class hash{
  public :
  account *table;
  int size;
  hash(int s)
  {
      size=s;
      table=new account[size];
      for(int i=0;i<size;i++)
      {
         table[i].empty=true;
         table[i].deleted=false;
      }
  }
  int hashfunction(int num)
  {
    return num % size;
  }
  void insert(int num,string name,int bal)
  {
      int index=hashfunction(num);
      int stindex=index;
      do{
        if(table[index].empty || table[index].deleted)
        {
            table[index].name=name;
            table[index].num=num;
            table[index].bal=bal;
            table[index].empty=false;
            table[index].deleted=false;
            return ;
        }
        index=(index+1)%size;
      }while(index!=stindex);
      cout<<"FULL";
  }
  
  void deleteacc(int num)
  {
      int index=hashfunction(num);
      int stindex=index;
      do{
          
          if( !table[index].empty && table[index].num == num)
          {
              table[index].deleted=true;
              table[index].empty=true;
              cout<<"Deletd ";
              return;
          }
          if (table[index].empty && !table[index].deleted) 
			{
                cout << "Account not found!\n";
                return;
            }
          index = (index + 1) % size;
        }while(index!=stindex);
        cout<<"Not found";
  }
  
  void search(int num)
  {
    int index=hashfunction(num);
      int stindex=index;
      do{
          if( table[index].empty && !table[index].deleted)
          {
              cout<<"Not found";
              return;
          }
          
        if( !table[index].empty && table[index].num == num)
        {
            cout<<"["<<table[index].name;
            cout<<table[index].num;
            cout<<table[index].bal<<"]"<<"\n";
            return ;
        }
        index=(index+1)%size;
      }while(index!=stindex);
      cout<<"Not found\n";
  }
  
  void display()
  {
      
      for(int i=0;i<size;i++)
      {
          if(!table[i].empty)
          {
              cout<<"["<<"Name :"<<table[i].name<<"Number:"<<table[i].num<<"Balance:"<<table[i].bal<<"]";
          }
          cout<<endl;
      }
  }
};
int main(){
    int n;
    cout<<"Enter number element :";
    cin>>n;
    hash h(n);
    int ch;
    do{
        cout<<"1.Add\n2.Remove\n3.Seach\n4.display\n0.Exit";
        cout<<"\nEnter chocie :";
        cin>>ch;
        string name;
        int num,bal;
        switch(ch)
        {
            case 0:
                cout<<"Exiting";
                break;
            case 1:
                cout<<"Enter name,account number,bal :";
                cin>>name>>num>>bal;
                h.insert(num,name,bal);
                break;
            case 2:
                cout<<"Enter Number :";
                cin>>num;
                h.deleteacc(num);
                break;
            case 3:
                cout<<"Enter Number  :";
                cin>>num;
                h.search(num);
                break;
            case 4:
                cout<<"List of person:";
                h.display();
                break;
            default:
            cout<<"Invalid";
            break;
            
        }
    }while(ch!=0);
}
