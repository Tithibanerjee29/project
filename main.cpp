#include<iostream>
#include<string>
#include<vector>
using namespace std;
class Customer{
    public:
        int customerID;
        string name;
        string phone;
        string address;

        void getData(){
            cout<<"\nEnter Customer ID:";
            cin>>customerID;
            cin.ignore();
            cout<<"Enter Name:";
            getline(cin,name);
            cout<<"Enter Phone:";
            getline(cin,phone);
            cout<<"Enter Address:";
            getline(cin,address);
        }
        void displayData(){
            cout<<"\n Customer Details:\n";
            cout<<"Customer ID:"<<customerID<<"\n";
            cout<<"Name:"<<name<<"\n";
            cout<<"Phone:"<<phone<<"\n";
            cout<<"Address:"<<address<<"\n";
        }
};
class Account{
    public:
        long long accountNumber;
        int customerID;
        string accountType;
        double balance;
        void OpenAccount(){
            cout<<"\nEnter Account Number:";
            cin>>accountNumber;
            cout<<"Enter Customer ID:";
            cin>>customerID;
            cin.ignore();
            cout<<"Enter Account Type (Savings/Current):";
            getline(cin,accountType);
            cout<<"Enter Initial Balance:";
            cin>>balance;
        }
        void DepositMoney(double amount){
            balance+=amount;
            cout<<"\nAmount Deposited Successfully.\n";
        }
        bool WithdrawMoney(double amount){
            if(amount>balance){
                cout<<"\nInsufficient Balance.\n";
                return false;
            }
            else{
                balance-=amount;
                cout<<"\nAmount Withdrawn Successfully.\n";
                return true;
            }
        }
        void displayAccountDetails(){
            cout<<"\n Account Details:\n";
            cout<<"Account Number:"<<accountNumber<<"\n";
            cout<<"Customer ID:"<<customerID<<"\n";
            cout<<"Account Type:"<<accountType<<"\n";
            cout<<"Balance:"<<balance<<"\n";
        }
};
class Transaction{
    public:
        int transactionID;
        long long accountNumber;
        string transactionType;
        double amount;
        string date;

        void displayTransactionData(){
            cout<<"\n Transaction Details:\n";
            cout<<"Transaction ID:"<<transactionID<<"\n";
            cout<<"Account Number:"<<accountNumber<<"\n";
            cout<<"Transaction Type:"<<transactionType<<"\n";
            cout<<"Amount:"<<amount<<"\n";
            cout<<"Date:"<<date<<"\n";
        }
};
int main(){
    int choice;
    vector<Customer> customers;
    vector<Account> accounts;
    vector<Transaction> transactions;
    do{
        cout<<"\n BANK MANAGEMENT SYSTEM \n";
        cout<<"1.Create Customer\n";
        cout<<"2.Open Account\n";
        cout<<"3.Deposit Money\n";
        cout<<"4.Withdraw Money\n";
        cout<<"5.Balance Inquiry\n";
        cout<<"6.Transaction History\n";
        cout<<"7.Search Customer\n";
        cout<<"8.Display All Customers\n";
        cout<<"9.Update Customer\n";
        cout<<"10.Delete Customer\n";
        cout<<"11.Exit\n";

        cout<<"Enter your Choice:";
        cin>>choice;

        switch(choice){
            case 1:
            {
                Customer temp;
                temp.getData();
                customers.push_back(temp);
                cout<<"\nCustomer Added Successfully.\n";
                break;
            }
            case 2:
                {
                    Account temp;
                    temp.OpenAccount();
                    accounts.push_back(temp);
                    cout<<"\nAccount Opened Successfully.\n";
                    break;
                }
            case 3:
                {
                    long long accNum;
                    double amount;
                    bool found=false;
                    cout<<"Enter Account Number:";
                    cin>>accNum;
                    cout<<"Enter Amount to Deposit:";
                    cin>>amount;
                    for(int i=0;i<accounts.size();i++){
                        if(accounts[i].accountNumber == accNum){
                            found=true;
                            accounts[i].DepositMoney(amount);
                            Transaction t;
                            t.transactionID = transactions.size() + 1;
                            t.accountNumber = accNum;
                            t.transactionType = "Deposit";
                            t.amount = amount;
                            t.date = "2024-06-01"; // Placeholder date
                            transactions.push_back(t);
                            break;
                        }
                    }
                    if(!found){
                        cout<<"\nAccount not found.\n";
                    }
                    break;
                }
            case 4:
                {
                    long long accNum;
                    double amount;
                    bool found=false;
                    cout<<"Enter Account Number:";
                    cin>>accNum;
                    cout<<"Enter Amount to Withdraw:";
                    cin>>amount;
                    for(int i=0;i<accounts.size();i++){
                        if(accounts[i].accountNumber == accNum){
                            found=true;
                            if(accounts[i].WithdrawMoney(amount)){
                            Transaction t;
                            t.transactionID = transactions.size() + 1;
                            t.accountNumber = accNum;
                            t.transactionType = "Withdraw";
                            t.amount = amount;
                            t.date = "2024-06-01"; // Placeholder date
                            transactions.push_back(t);
                            }
                            break;
                        }
                    }
                    if(!found){
                        cout<<"\nAccount not found.\n";
                    }
                    break;
                }
            case 5:
                {
                    long long accNum;
                    bool found=false;
                    cout<<"Enter Account Number:";
                    cin>>accNum;
                    for(int i=0;i<accounts.size();i++){
                        if(accounts[i].accountNumber == accNum){
                            found=true;
                            accounts[i].displayAccountDetails();
                            break;
                        }
                    }
                    if(!found){
                        cout<<"\nAccount not found.\n";
                    }
                    break;
                }
            case 6:
            {
                long long accNum;
                bool found=false;
                cout<<"Enter Account Number:";
                cin>>accNum;
                for(int i=0;i<transactions.size();i++){
                    if(transactions[i].accountNumber == accNum){
                        transactions[i].displayTransactionData();
                        found=true;
                    }
                }
                if(!found){
                    cout<<"\nNo transactions found for this account.\n";
                }
                break;
            }
            case 7:
                {
                    long long id;
                    cout<<"Enter Customer ID to Search:";
                    cin>>id;
                    bool found = false;
                    for(int i=0;i<customers.size();i++){
                        if(customers[i].customerID == id){
                            customers[i].displayData();
                            found = true;
                            break;
                        }
                    }
                    if(!found){
                        cout<<"\nCustomer not found.\n";
                    }
                    break;
                }
            case 8:
            {
                if(customers.empty()){
                    cout<<"\nNo customers found.\n";
                }
                else
                {
                    cout<<"\nCustomer List:\n";
                    for(int i=0;i<customers.size();i++){
                    customers[i].displayData();
                    }
                }
                break;
            }
            case 9:
            {
                long long id;
                cout<<"Enter Customer ID to Update:";
                cin>>id;
                bool found = false;
                for(int i=0;i<customers.size();i++){
                    if(customers[i].customerID == id){
                        found = true;
                        cin.ignore();
                    cout << "Enter New Name: ";
                    getline(cin, customers[i].name);
                    cout << "Enter New Phone: ";
                    getline(cin, customers[i].phone);
                    cout << "Enter New Address: ";
                    getline(cin, customers[i].address);
                    cout<<"\nCustomer Updated Successfully.\n";
                    break;
                }
            }
            if(!found){
                    cout<<"\nCustomer not found.\n";
                }
                break;
            }
            case 10:
            {
                long long id;
                cout<<"Enter Customer ID to Delete:\n";
                cin>>id;
                bool found=false;
                for(int i=0;i<customers.size();i++){
                    if(customers[i].customerID==id){
                        found=true;
                        customers.erase(customers.begin()+i);
                        cout<<"\nCustomer Deleted Successfully.\n";
                        break;  
                    }
                }
                if(!found){
                    cout<<"\nCustomer not found.\n";
                }
            }
            break;
            case 11:
                cout<<"Exiting the program.\n";
                break;
            default:
                cout<<"Invalid Choice.\n";
        }

    }
    while(choice!=11);
    return 0;
}