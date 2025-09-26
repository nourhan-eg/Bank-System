#ifndef CLIENT_H
#define CLIENT_H
#include"Person.h"
#include<iostream>
#include <string>
#include"Validation.h"

#pragma once

// testttttttttttt 
class Client:public Person
{
private:
       //Attributes
       double balance;

public:

    //Default Constructor
    Client() = default;

    //Destructor
    ~Client() = default;

    //para constructor
    Client(int id, const string& name,const string& password,double balance)
    :Person(id,name,password)
    {
      set_balance(balance);
    }

//setters
void set_balance(double balance)
{
    Validation::validate_balance(balance);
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
        cout << "Deposit successful, New balance: " << balance << "✅" << "\n";

      }
     else
        cout<< "Invalid deposit amount ❌\n";
}

//Withdraw Method

void withdraw(double amount)
{
  if(amount<=0)
  {
    cout << "Invalid withdraw amount ❌\n";
    return; 
  }
  
  if(amount>balance)
  {
     cout<<"Insufficient balance to withdraw ❌\n";
     return;
  }

  else
  {
      balance-=amount;
      Validation::validate_balance(balance);
      
      cout << "Withdrawn: " << amount 
     << " ✅\nNew balance: " << balance << "\n";

  }

}

  //Transfer to Method

  void transferTo(double amount,Client& recipient)
  {
    if(amount<=0)
    {
        cout<<"Invalid transfer amount ❌\n";
        return; 
    }

    else if (amount > balance) 
    {
      cout << "Insufficient balance to transfer ❌\n";
    } 
    else
    {
        balance-=amount;
        Validation::validate_balance(balance);
        recipient.balance+=amount;
        cout << "Transferred: " << amount << " to " << recipient.name << "✅" 
          << "\nYour new balance: " << balance << "\n";
    }

  }

  //Check Balance Method

  void checkBalance()const{

    cout<<"Current Balance: "<<balance<<"\n";
  }

  // Display_info Method

  string Display_info () const {
    return "Client info \n"
      +Person::Display_info()
        +"Balance: "+to_string(balance)
          +"\n";
  }
 // Convert client data into a single line string for saving in client.txt file 
 string toString() const {

    return to_string(id) + "|" + name + "|" + password + "|" + to_string(balance);
 }

};

#endif