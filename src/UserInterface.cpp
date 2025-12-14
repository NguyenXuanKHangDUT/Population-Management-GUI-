#include "UserInterface.h"
#include "GUI.h"

#include <iostream>
#include <string>
#include <sstream>
// Khong include <vector> nua

using namespace std;

extern MyVector<Person*> profiles;
extern MyVector<Household*> Families;
extern HashMap<string, int> PersonIndex;
extern HashMap<string, Person*> IDHash;

extern Person* User;

// --- Login giu nguyen ---
void login() {
    while (true) {
        string id, pw;
        if (!GuiShowLogin(id, pw)) {
            exit(0);
        }

        if (id.empty()) continue; 

        auto target = IDHash.find(id);
        if (target == IDHash.end()) {
            GuiCout("There were no person with that ID, login again!");
            continue;
        }
        
        User = target->second;

        if (pw != User->getPassword()) {
            GuiCout("Wrong password, type again!");
            continue;
        }

        GuiCout("Welcome " + User->getFullName() + "!");

        if (User->getPassword() == "11111111") {
            GuiCout("First time login detected. Please change your password.");
            while (true) {
                string npw = GuiCin("New password (3 <= length <= 8):");
                
                if (npw == "11111111") {
                    GuiCout("New password cannot be the default password. Type again!!");
                    continue;
                }
                else if (npw.length() >= 3 && npw.length() <= 8) {
                    User->setPassword(npw);
                    GuiCout("Password changed successfully.");
                    break; 
                }
                else {
                    GuiCout("Invalid password length. Type again!!");
                    continue;
                }
            }
        }
        break; 
    }
}

// --- NETIZEN INTERFACE ---
bool NetizenInterface::launch() {
    while (true) {
        // TAO MENU THU CONG BAN TAY
        MyVector<string> opts;
        opts.push_back("1. View my Personal information");   // 0
        opts.push_back("2. View my Household information");  // 1
        opts.push_back("3. Update my Personal Information"); // 2
        opts.push_back("4. Set marriage to someone");        // 3
        opts.push_back("Sign out");                          // 4
        opts.push_back("Exit");                              // 5

        int choice = GuiMenu("Netizen Interface", opts);

        if (choice == 5 || choice == -1) return true;
        else if (choice == 4) return false;
        
        else if (choice == 0) {
            User->showInfoGUI();
        }
        else if (choice == 1) {
            Household* hhTmp = User->getHost()->getHousehold();
            if (hhTmp) {
                stringstream ss; ss << *hhTmp; GuiCout(ss.str());
            } else GuiCout("No Household information.");
        }
        else if (choice == 2) {
            while (true) {
                // TAO SUB-MENU THU CONG
                MyVector<string> subOpts;
                subOpts.push_back("Change Job (Current: " + User->getJob() + ")");
                subOpts.push_back("Change Income (Current: " + to_string((int)User->getIncome()) + ")");
                subOpts.push_back("Back");

                int subChoice = GuiMenu("Update Information", subOpts);
                
                if (subChoice == 2 || subChoice == -1) break;
                else if (subChoice == 0) {
                    string j = GuiCin("Type your new job:");
                    if (!j.empty()) User->setJob(j);
                }
                else if (subChoice == 1) {
                    string icStr = GuiCin("Type your new income:");
                    try { if (!icStr.empty()) User->setIncome(stod(icStr)); } catch (...) {}
                }
            }
        }
        else if (choice == 3) {
            if (User->getPartner()) { GuiCout("You have already got marriage"); continue; }
            while (true) {
                string prompt = "Type " + string(User->getGender() ? "her" : "his") + " Personal ID (or 'back'):";
                string id = GuiCin(prompt.c_str());
                if (id == "back" || id.empty()) break;
                
                auto target = IDHash.find(id);
                if (target == IDHash.end()) { GuiCout("ID not found!"); continue; }
                
                Person* partner = target->second;
                if (partner->getPartner() != nullptr) { GuiCout("Person already married!"); continue; }
                else if (User->getGender() == partner->getGender()) { GuiCout("LGBT not accepted."); continue; }
                else {
                    User->setPartner(partner); partner->setPartner(User);
                    GuiCout("Set marriage successfully!"); break;
                }
            }
        }
    }
    return true;
}

// --- HOST INTERFACE ---
bool HostInterface::launch() {
    Host* hostUser = dynamic_cast<Host*>(User);
    
    while (true) {
        // TAO MENU THU CONG
        MyVector<string> opts;
        opts.push_back("1. View my Personal info");       // 0
        opts.push_back("2. View Household info");         // 1
        opts.push_back("3. Update Personal info");        // 2
        opts.push_back("4. Set marriage");                // 3
        opts.push_back("5. Add member to family");        // 4
        opts.push_back("6. Banish member");               // 5
        opts.push_back("Sign out");                       // 6
        opts.push_back("Exit");                           // 7

        int choice = GuiMenu("Host Interface", opts);

        if (choice == 7 || choice == -1) return true;
        else if (choice == 6) return false;
        
        else if (choice == 0) hostUser->showInfoGUI();
        else if (choice == 1) {
            Household* hh = hostUser->getHousehold();
            if(hh) { stringstream ss; ss << *hh; GuiCout(ss.str()); }
        }
        else if (choice == 2) {
            while (true) {
                MyVector<string> subOpts;
                subOpts.push_back("Change Job: " + hostUser->getJob());
                subOpts.push_back("Change Income: " + to_string((int)hostUser->getIncome()));
                subOpts.push_back("Back");
                
                int c = GuiMenu("Update Info", subOpts);
                if (c == 2 || c == -1) break;
                if (c == 0) { string j = GuiCin("New job:"); if(!j.empty()) hostUser->setJob(j); }
                if (c == 1) { string i = GuiCin("New income:"); try{ if(!i.empty()) hostUser->setIncome(stod(i));}catch(...){} }
            }
        }
        else if (choice == 3) {
             if (User->getPartner()) { GuiCout("Already married!"); continue; }
             while(true) {
                 string id = GuiCin("Partner ID (or 'back'):");
                 if(id=="back"||id.empty()) break;
                 auto t = IDHash.find(id);
                 if(t==IDHash.end()){GuiCout("Not found"); continue;}
                 Person* p = t->second;
                 if(p->getPartner()){GuiCout("Married already"); continue;}
                 if(hostUser->getGender()==p->getGender()){GuiCout("LGBT no"); continue;}
                 hostUser->setPartner(p); p->setPartner(hostUser);
                 GuiCout("Success!"); break;
             }
        }
        else if (choice == 4) {
            if (!hostUser->summonMember()) GuiCout("Add failed/cancelled.");
        }
        else if (choice == 5) {
            if (!hostUser->banishMember()) GuiCout("Banish failed/cancelled.");
        }
    }
    return true;
}

// --- ADMIN INTERFACE ---
bool AdminInterface::launch() {
    Admin* adminUser = dynamic_cast<Admin*>(User);

    while (true) {
        // TAO MENU THU CONG
        MyVector<string> opts;
        opts.push_back("1. View my Info");              // 0
        opts.push_back("2. View Household Info");       // 1
        opts.push_back("3. Set marriage");              // 2
        opts.push_back("4. Add Host Household");        // 3
        opts.push_back("5. Banish Person");             // 4
        opts.push_back("6. Search by Name");            // 5
        opts.push_back("7. Search by ID");              // 6
        opts.push_back("--- STATS ---");                // 7
        opts.push_back("8. Population Pyramid");        // 8
        opts.push_back("9. Marriage Rate");             // 9
        opts.push_back("10. Average Income");           // 10
        opts.push_back("11. Six Degrees Separation");   // 11
        opts.push_back("Sign out");                     // 12
        opts.push_back("Exit");                         // 13

        int choice = GuiMenu("Admin Interface", opts);

        if (choice == 13 || choice == -1) return true; 
        else if (choice == 12) return false; 
        
        else if (choice == 0) adminUser->showInfoGUI();
        else if (choice == 1) {
            Household* hh = adminUser->getHousehold();
            if(hh){ stringstream ss; ss << *hh; GuiCout(ss.str()); }
        }
        else if (choice == 2) {
            if (User->getPartner()) { GuiCout("Already married!"); continue; }
             while(true) {
                 string id = GuiCin("Partner ID (or 'back'):");
                 if(id=="back"||id.empty()) break;
                 auto t = IDHash.find(id);
                 if(t==IDHash.end()){GuiCout("Not found"); continue;}
                 Person* p = t->second;
                 if(p->getPartner()){GuiCout("Married already"); continue;}
                 if(adminUser->getGender()==p->getGender()){GuiCout("LGBT no"); continue;}
                 adminUser->setPartner(p); 
                 GuiCout("Success!"); break;
             }
        }
        else if (choice == 3) {
            if(!adminUser->summonMember()) GuiCout("Cancelled.");
        }
        else if (choice == 4) {
            if(!adminUser->banishMember()) GuiCout("Cancelled.");
        }
        else if (choice == 5) adminUser->searchName();
        else if (choice == 6) adminUser->searchID();
        else if (choice == 7) { /* Do nothing for header */ }
        else if (choice == 8) adminUser->populationPyramid();
        else if (choice == 9) adminUser->marriageRate();
        else if (choice == 10) adminUser->averageIncome();
        else if (choice == 11) adminUser->sixDegreesOfSeparation();
    }
    return true;
}