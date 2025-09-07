#ifndef CLIENT_H
#define CLIENT_H
#include"Person.h"
#include<iostream>
#include <string>

#pragma once



const double Client::MIN_BALANCE =1500.0;

class Client:public Person
{
    private:

       //Attributes
       double balance;
       static const double MIN_BALANCE;
public:

    //Default Constructor
    Client() = default;

    //Destractor
    ~Client() = default;

    //para constructor
    Client(int ID, const string& name, string password,double balance)
    :Person(ID,name,password),balance(balance){}

//setters
void set_balance(double balance)
{
     this->balance=balance;
}

//getters
double get_balance()
{
    return balance;
}

//deposit method
void deposit(double amount)
{
     if(amount>0){
       balance+=amount;
       cout<<"Deposit successfully.";
     }
     else
       cout<< "invalid amount.";
}

//Withdraw Method

void withdraw(double amount)
{
  if(amount<=0)
  {
    cout<<"Invalid amount";
    return; 
  }
  
  if(amount>balance)
  {
     cout<<"Insufficient balance";
     return;
  }

  if(balance-amount<MIN_BALANCE)
  {
     cout<<"This transaction cannot be completed. it would leave your account with less than the minimum balance "
     <<MIN_BALANCE;
     return;
  }

  else
  {
      balance-=amount;
      cout<<"Withdrawn: "<<amount;
  }

}

  //Transfer to Method

  void transferTo(double amount,Client& recipient)
 {
    if(amount<=0)
    {
       cout<<"Invalid amount";
       return; 
    }

    else if(balance-amount<MIN_BALANCE)
    {
        cout<<"This transaction cannot be completed. it would leave your account with less than the minimum balance "
         <<MIN_BALANCE;
        return;
    }

    else
    {
        balance-=amount;
        recipient.balance+=amount;
        cout<<"Transferred: "<<amount<<" to "<<recipient.name;
    }

  }

  //Check Balance Method

  void checkBalance()const{
    cout<<"Current Balance: "<<balance<<"\n";
  }

  // Display_info Method

 string Display_info()
 {
  return Person::Display_info()
  +"\nBalance: "+to_string(balance);
 }


};

#endif