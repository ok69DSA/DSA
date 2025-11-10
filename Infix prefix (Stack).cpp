#include <iostream>
#include <string>
using namespace std;

class Stack{
    char* arr;
    int size;
    int top;
    
    public:
    Stack(int s){
        size = s;
        arr = new char[size];
        top = -1;
    }
    
    bool isfull(){
        if(top == size-1){
            return true;
        }
        return false;
    }
    
    bool isempty(){
        if(top==-1){
            return true;
        }
        return false;
    }
    
    void push(char data){
        if(!isfull()){
            top++;
            arr[top] = data;
		}
    }
    
    char pop(){
        if(!isempty()){
            char ans = arr[top];
            arr[top] = -1;
            top--;
            return ans;
        }
        return ' ';
    }
    
    void print(){
        if(!isempty()){
            int temp = 0;
            while(true){
                cout<<arr[temp]<<" ";
                if(temp==top) break;
                temp++;
            }
            cout<<"\n";
        }
    }
    
    int preci(char c){
        if(c=='^') return 3;
        if(c=='*' || c=='/') return 2;
        if(c=='+' || c=='-') return 1;
        else return 0;
    }
    
    string infix2postfix(string infix){
        string postfix = "";
        for(int i = 0;i< infix.length();i++){
            char ch = infix[i];
            if(isalnum(ch)){
                postfix+= ch;
            }else if(ch == '('){
                push(ch);
            }else if(ch == ')'){
                while(true){
                    char brac = pop();
                    if(brac == '(') break;
                    postfix+=brac;
                }
            }else{
                while(top!=-1 && preci(arr[top]) >= preci(ch)){
                    postfix+=pop();
                }
                push(ch);
            }
        }
        while(true){
            if(top==-1) break;
            postfix+=pop();
        }
        return postfix;
    }
    
    string string_rev(string s){
        string temp = "";
        for(int i = s.length()-1;i>=0;i--){
            if(s[i] == '(') temp+=')';
            else if(s[i] == ')') temp+='(';
            else temp+=s[i];
        }
        return temp;
    }
    
    string infix2prefix(string infix){
        string prefix = string_rev(infix);
        prefix = infix2postfix(prefix);
        prefix = string_rev(prefix);
        return prefix;
    }
    void print_s(string s){
        for(int i = 0;i<s.length()-1;i++){
            cout<<s[i]<<" ";
        }
        cout<<"\n";
    }
    
};

int main() {
    Stack s(100);
    string infix;
    cout<<"Enter Infix : ";
    cin>>infix;
    string pofix = s.infix2postfix(infix);
    cout<<"Postfix: ";
    s.print_s(pofix);
    string prfix = s.infix2prefix(infix);
    cout<<"Prefix: ";
    s.print_s(prfix);
    return 0;
}

