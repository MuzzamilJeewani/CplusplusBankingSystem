#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
using namespace std;
void retrieve(string,string [],string [],double[],int); //retrives data from the file
int getsize(string); //Gets number of accounts in the file before getting the data
void update(string,string[],string[],double[],string,string,double,int); //adds all updated values to file
int find(string,string [],int); //find account number from array
int main()
{
    string const filepath="C:\\muz\\2nd semester\\CS 1131\\project\\cplusbank.txt"; //filepath for file
    cout<<"WELCOME TO CPLUS BANK\n";
    char choice;
    string name;
    string num;
    string nline;
    int acci;
    double bal;
    bool goback;
    double amount;
    while (true) //Runs until user wants to exit the program
    {
        int size=getsize(filepath);
        string accnum[size]; //parralel arrays for storing account number,name and balance
        string accname[size];
        double accbal[size];
        retrieve(filepath,accnum,accname,accbal,size); //stores the data extracted into the arrays
        cout<<"\n1)Sign up..\n2)Log in..\nAny key)End..\n";
        cout<<"Enter number to select a choice: \n";       
        cin>>choice;
        
        if (choice!='1'&&choice!='2'){ //if user wants to exit
            break;}        
        else{ 
            goback=false;
            if (choice=='1'){ //user want to sign up
                cout<<"Enter your name: \n";
                cin>>name;
                num=to_string(100+size); //assign new account number
                cout<<"Your account number is "<<num<<endl;
                bal=0.0;}
            else{
                while (true){
                    cout<<"Enter your account number: \n"; //get account number to find
                    cin>>num;
                    acci=find(num,accnum,size);
                    if (acci==-1){ //not found
                        cout<<"\nYour account was not found\n1)Go back..\nAny key)Try again..\n";
                        cout<<"Enter choice: \n";
                        cin>>choice;
                        if (choice=='1'){ //go back to first choice selection
                            goback=true;
                            break;}
                        else{ 
                            continue;}} //try again
                    else{
                        name=accname[acci];
                        bal=accbal[acci];
                        cout<<"Welcome back "<<name<<endl; //welcomes returning user
                        break;}}}}
            if (!goback) //check if user chose to go back to first choice selection
                while (true){
                    cout<<"\n1)Deposit..\n2)Withdraw..\n3)Check balance..\nAny key)Log out..\n";
                    cout<<"Select what action you want to take:\n";
                    cin>>choice;
                    if (choice=='1'){ //adds balance
                        cout<<"PLease enter how much you want to deposit: \n";
                        cin>>amount;
                        bal+=amount;
                        cout<<"Balance added!\n";}
                    else if (choice=='2'){ //deduct balance if possible
                        cout<<"PLease enter how much you want to withdraw: \n";
                        cin>>amount;
                        if (amount>bal){
                            cout<<"Withdraw unsuccesfull! Insuffient balance!\n";}
                        else{    
                            bal-=amount;
                            cout<<amount<<" withdrawn!\n";}}
                    else if (choice=='3'){ //show balance
                        cout<<"Your current balance is: "<<bal<<endl;}
                    else{
                        update(filepath,accnum,accname,accbal,num,name,bal,size); //updates the data in the file
                        cout<<"Account updated!\n";
                        break;}}                    
    }
    cout<<"\nThank you for using our services.";
    return 0;
}
int getsize(string path)
{
    ifstream in;
    ofstream out;
    int size=0;
    in.open(path);
    string l1,l2;
    double l3;
    if (in){ //check if file exists
        while (in>>l1>>l2>>l3)
            size++;
        in.close();}
    else{
        in.close();
        out.open(path);
        out.close();}    
    return size;    
}
void retrieve(string path,string accnum[],string accname[],double accbal[],int size)
{
    ifstream in;
    in.open(path);
    int acci=0;
    string num,name;
    double bal;
    while (acci<size){ //reads all accounts stored in the file
        in>>num>>name>>bal;
        accnum[acci]=num;
        accname[acci]=name;
        accbal[acci]=bal;
        acci++;}
    in.close();
}
void update(string path,string accnum[],string accname[],double accbal[],string num,string name,double bal,int size)
    {
        ofstream out;
        int i;
        out.open(path);
        for (i=0;i<size;i++)
            if (accnum[i]!=num) //check to not add old data of account
                out<<accnum[i]<<endl<<accname[i]<<endl<<accbal[i]<<endl;
        out<<num<<endl<<name<<endl<<bal<<endl; //outputs newly updated data of the account on last line in the file 
        out.close();        
    }
int find(string num,string accnum [],int size)
    {
        int i=0;
        int found=-1;
        while (found==-1&&i<size) //perform linear search
            if (accnum[i]==num)
                found=i;
            else
                i++;
        return found;            
    }    