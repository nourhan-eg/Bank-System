#pragma once
#include "DataSourceInterface.h"
#include "FilesHelper.h"


class FileManager :: public DataSourceInterface
{

public:


    // get methods

    void getAllClients(){
        // I will make the simple choices
        // I hope it's the right ones
        // cus we already have a similar function that does the job
        // I need to learn how to program =(


        FilesHelper::getClients();
    }

    void getAllEmployees(){
        // I miss emad <3

        FilesHelper::getEmployees();
    }

    void getAllAdmins(){
        
        FilesHelper::getAdmins();

    }
};


