#include <iostream>
using namespace std;
class brow_his
{
public:
    string web[100];
    int top=-1;

    void push()
    {
        string url;
        cout<<" ENTER THE URL: ";
        cin>>url;
        cout<<"\n";
        web[++top]=url;
    }
    void pop()
    {
        if (top==-1) cout<<"NO PREVIOUS PAGE";
        else
        {
            cout<<"POPPING...\t"<<web[top--];

        }
    }
    void display()
    {
        if (top==-1) cout<<"STACK EMPTY";
        for(int i=top; i>=0; i--)
        {
            cout<<"\n";
            cout<<web[i]<<endl;
        }
    }
};
int main()
{
    brow_his bh;
    int ch;
    do{
        cout<<"\n\n-----MENU-----\n1.Add new page\n2.Remove page\n3.Display pages \n4.Exit\n Enter choice: ";
        cout<<"\n\n";
        cin>>ch;
        switch (ch)
        {
        case 1:
            bh.push();
            break;
        case 2:
            bh.pop();
            break;
        case 3:
            bh.display();
            break;
        case 4:
            cout<<"EXITING......"<<endl;
            break;
        default:
            cout<<"INVALID CHOICE"<<endl;
        }
    }while(ch!=4);

    return 0;
}


