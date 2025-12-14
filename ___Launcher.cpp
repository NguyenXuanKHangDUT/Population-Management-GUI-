#include <windows.h>

#include "Database.h"
#include "UserInterface.h"
#include "GUI.h"

#include <iostream>
#include <string>

MyVector<Person*> profiles;
HashMap<string, Person*> IDHash;
HashMap<string, int> PersonIndex;

MyVector<Household*> Families;

Person* User = nullptr;

/*
g++ ___Launcher.cpp src/*.cpp -Iinclude -Iinclude/DSA -o app.exe -mwindows
*/
// 111654714251 admin xk
// 101026170669 host kiet

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    Database* db = Database::Instance();

    profiles = db->getProfiles();
    Families = db->getFamilies();
    PersonIndex = db->getPersonIndex();
    IDHash = db->getIDHash();

    while (true) {
        login(); 
        
        UserInterface* UI = nullptr;
        if (User->getJob() == "admin")
            UI = new AdminInterface();
        else if (User->getPersonID().substr(7,5) == User->getHouseholdID().substr(3,5))
            UI = new HostInterface();
        else
            UI = new NetizenInterface();
        
        bool isExit = UI->launch();
        delete UI;

        if (isExit) break;
        else User = nullptr;
    }

    // reassign global containers before updating
    db->getProfiles() = profiles;
    db->getFamilies() = Families;
    db->getPersonIndex() = PersonIndex;
    db->getIDHash() = IDHash;
    
    GuiCout("Updating data ...");
    delete db;
    GuiCout("Data updated!");
    
    return 0;
}