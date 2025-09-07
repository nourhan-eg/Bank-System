#ifndef CLIENT_H
#define CLIENT_H
#include"Person.h"
#pragma once

#include<iostream>
using namespace std ;

class Client:public Person
{
private:
       double balance;
public:
    Client();
    ~Client();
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