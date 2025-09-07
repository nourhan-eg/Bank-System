#ifndef CLIENT_H
#define CLIENT_H
#include"Person.h"
#pragma once


class Client:public Person
{
private:

       //Attributes
       double balance;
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


};

#endif