#include "Admin.hpp"
#include "Person.hpp"
#include "Household.hpp"
#include "Host.hpp"

#include <iostream>
#include <iomanip>
#include <string>

#include <queue>
#include <cmath>

#include "DSA/Algorithms.h"
#include "GUI.h"

using namespace std;

extern MyVector<Person*> profiles;
extern MyVector<Household*> Families;
extern HashMap<string, Person*> IDHash;
extern HashMap<string, int> PersonIndex;

Admin::Admin(const string& pID, const string& hID, const string& fName, const string& bDay, bool gend, const string& addr, const string& pnID, const string& job, const double& inc, const string& pwd) 
        : Host(pID, hID, fName, bDay, gend, addr, pnID, job, inc, pwd) {}

Admin::~Admin() {}

bool Admin::banishMember() {
    // Admin can banish any citizen from profiles
    while (true) {
        string id = GuiCin("ID:");
        
        if (id.empty()) return false; 

        auto target = IDHash.find(id);
        if (target == IDHash.end()) {
            string msg = "There were no members with ID: " + id + ". Please type again.";
            GuiCout(msg);
            continue;
        }

        Person* member = target->second;
        string memberName = member->getFullName();

        if (member->getHost() == member) {
            string confirmMsg = "This person is the host. Deleting the host will also delete all members in the household.\nAre you sure? (1: Yes, 0: No)";
            string ch = GuiCin("confirmMsg");
            
            if (ch != "1") {
                GuiCout("command cancelled");
                continue;
            }

            // delete all members in that household
            Household* hh = member->getHost()->getHousehold();
            while (!hh->Member.empty()) {
                Person* m = hh->Member[0];
                hh->removeMember(m);
            }
            for (int i = 0; i < Families.size(); ++i) {
                if (Families[i]->getHouseholdID() == hh->getHouseholdID()) {
                    Families.erase(Families.begin()+i);
                    break;
                }
            }
        }
        else {
            // remove from his/her household and profiles
            Household* hh = member->getHost()->getHousehold();
            hh->removeMember(member);
        }

        string successMsg = id + " " + memberName + " has been removed from profiles successfully";
        GuiCout(successMsg);
        return true;
    }
}

bool Admin::summonMember() {
    GuiCout("The member will be added to the profiles and set as the new household host.");
    
    string name = GuiCin("Full Name:");
    if (name.empty()) return false;

    GuiCout("Please enter Birthday details next:");
    date bDay; 
    cin >> bDay; 
    string bd = bDay.getDate_String();

    bool gd;
    while (true) {
        string gdStr = GuiCin("Gender (male/female):");
        
        if (gdStr.empty()) return false;

        if (gdStr == "male" || gdStr == "Male" || gdStr == "MALE") {
            gd = true;
            break;
        } 
        else if (gdStr == "female" || gdStr == "Female" || gdStr == "FEMALE") {
            gd = false;
            break;
        }
        else {
            GuiCout("Invalid gender format! Please type 'male' or 'female'.");
            continue; 
        }
    }

    string addr;
    while (true) {
        addr = GuiCin("Address (Region/{1 sub-region} .. Region must be Maria/Rose/Sina):");
        
        if (addr.empty()) return false;

        if (addr.find("Maria") != 0 && addr.find("Rose") != 0 && addr.find("Sina") != 0) {
            GuiCout("Invalid region! Please type again.");
            continue;
        }
        break;
    }

    string partnerID = "'null'";
    
    string j = GuiCin("Job:");
    
    string icStr = GuiCin("Income (USD):");
    double ic = 0.0;
    try {
        if (!icStr.empty()) ic = stod(icStr);
    } catch (...) {
        ic = 0.0;
    }

    string rg = addr.substr(0, addr.find('/'));

    string newID = makeUniqueID(name, bd, gd, rg);
    string hhID = newID.substr(0,2)+newID.substr(6,6);
    Host* p = new Host(newID, hhID, name, bd, gd, addr, partnerID, j, ic, "11111111");
    Household* hh = new Household(hhID, addr, newID, newID.substr(0,2));
    p->setHousehold(hh);
    p->setHost(p);
    hh->addMember(p);
    hh->setHost(p);

    // add to global profiles and Families
    profiles.push_back(p);
    Families.push_back(hh);
    IDHash[newID] = p;
    PersonIndex[p->getPersonID()] = profiles.size()-1;

    string msg = p->getFullName() + " has been added successfully with Personal ID: " 
                 + p->getPersonID() + " and Household ID: " + p->getHouseholdID();
    
    GuiCout(msg);
    
    hh->showInfoGUI();
    
    return true;
}

void Admin::searchName() {
    string name = GuiCin("Type the name to search:");
    
    if (name.empty()) return;

    MyVector<Person*> _list;
    
    for (Person* p : profiles) {
        if (p->getFullName() == name)
            _list.push_back(p);
    }

    if (_list.size() == 0) {
        GuiCout("There were no person with that name!");
    }
    else {
        std::stringstream ss;
        ss << "Found " << _list.size() << " person(s) named: " << name << "\n";
        
        for (Person* p : _list) {
            ss << *p;
        }
        
        ss << "-----------------------------------";
        
        GuiCout(ss.str());
    }
}

void Admin::searchID() {
    string id = GuiCin("Type ID to search:");
    
    if (id.empty()) return;

    auto target = IDHash.find(id);
    if (target == IDHash.end()) {
        string msg = "There were no person id by " + id;
        GuiCout(msg);
    }
    else {
        target->second->showInfoGUI();
    }
}

void Admin::populationPyramid() {
    MyVector<int> maleCount(200, 0), femaleCount(200, 0);
    int maxAge = 0, M = 0, R = 0, S = 0;

    for (Person* p : profiles) {
        string addr = p->getAddress();
        if (addr.length() >= 4) {
            if (addr.substr(0,4) == "Sina") S++;
            else if (addr.substr(0,4) == "Rose") R++;
            else M++;
        } else {
            M++; 
        }

        int age = p->getAge();
        if (age > maxAge) maxAge = age;
        
        if (p->getGender()) maleCount[age]++;
        else femaleCount[age]++;
    }

    MyVector<int> maleGroup(18, 0), femaleGroup(18, 0);
    for (int i = 0; i <= maxAge; ++i) {
        int j;
        if (i >= 85) j = 17;
        else j = i/5;
        if (j < 18) {
            maleGroup[j] += maleCount[i];
            femaleGroup[j] += femaleCount[i];
        }
    }

    int totalPop = 0;
    for (int i = 0; i < 18; ++i)
        totalPop += maleGroup[i] + femaleGroup[i];
    
    if (totalPop == 0) {
        GuiCout("No population data to display.");
        return;
    }

    GuiShowPopulationPyramid(maleGroup, femaleGroup, totalPop);

    std::string regionInfo = "REGIONS STATS:\nSina (Capital): " + std::to_string(S) +
                             "\nRose (Urban): " + std::to_string(R) +
                             "\nMaria (Rural): " + std::to_string(M);
    GuiCout(regionInfo);
}

void Admin::marriageRate() {
    MyVector<MyPair<int,int>> maleCount(200, {0,0}), femaleCount(200, {0,0});
    int maxAge = 0;

    for (Person* p : profiles) {
        int age = p->getAge();
        if (age > maxAge) maxAge = age;
        
        if (p->getGender()) { // Male
            maleCount[age].first++;
            if (p->getPartner() != nullptr) maleCount[age].second++;
        }
        else { // Female
            femaleCount[age].first++;
            if (p->getPartner() != nullptr) femaleCount[age].second++;
        }
    }

    MyVector<MyPair<int,int>> maleGroup(15, {0,0}), femaleGroup(15, {0,0});
    for (int i = 15; i <= maxAge; ++i) {
        int j = -1;
        if (i >= 15 && i <= 84) j = (i-15) / 5; 
        else if (i >= 85) j = 14;
        
        if (j != -1 && j < 15) {
            maleGroup[j].first += maleCount[i].first;
            maleGroup[j].second += maleCount[i].second;
            
            femaleGroup[j].first += femaleCount[i].first;
            femaleGroup[j].second += femaleCount[i].second;
        }
    }

    MyVector<double> guiMaleRates;
    MyVector<double> guiFemaleRates;

    for (int i = 0; i < 15; ++i) {
        double mRate = 0.0;
        if (maleGroup[i].first > 0) {
            mRate = (double)maleGroup[i].second / maleGroup[i].first * 100.0;
        }
        guiMaleRates.push_back(mRate);

        double fRate = 0.0;
        if (femaleGroup[i].first > 0) {
            fRate = (double)femaleGroup[i].second / femaleGroup[i].first * 100.0;
        }
        guiFemaleRates.push_back(fRate);
    }

    GuiShowMarriageChart(guiMaleRates, guiFemaleRates);
}

void Admin::averageIncome() {
    MyVector<MyPair<int,double>> age_income(200, {0,0.0});
    MyPair<int, double> M(0,0.0), R(0,0.0), S(0,0.0);
    int maxAge = 0;

    for (Person* p : profiles) {
        int age = p->getAge();
        if (age > maxAge) maxAge = age;
        
        age_income[age].first++;
        age_income[age].second += p->getIncome();

        string addr = p->getAddress();
        if (addr.length() >= 4) {
            if (addr.substr(0,4) == "Sina") { S.first++; S.second += p->getIncome(); }
            else if (addr.substr(0,4) == "Rose") { R.first++; R.second += p->getIncome(); }
            else { M.first++; M.second += p->getIncome(); }
        } else { M.first++; M.second += p->getIncome(); }
    }

    MyVector<MyPair<int,double>> ageGroup(11, {0,0.0});
    for (int i = 15; i <= maxAge; ++i) {
        int j = -1;
        if (i >= 15 && i <= 64) j = (i-15) / 5; 
        else if (i >= 65) j = 10;
        
        if (j != -1 && j < 11) {
            ageGroup[j].first += age_income[i].first;
            ageGroup[j].second += age_income[i].second;
        }
    }

    MyVector<double> avgIncomes(11, 0.0);
    double maxIncomeValue = 0.0;

    for (int i = 0; i < 11; ++i) {
        if (ageGroup[i].first > 0) {
            avgIncomes[i] = ageGroup[i].second / ageGroup[i].first;
        }
        if (avgIncomes[i] > maxIncomeValue) {
            maxIncomeValue = avgIncomes[i];
        }
    }

    if (maxIncomeValue == 0) {
        GuiCout("No income data available to display.");
        return;
    }

    // 3. Hien thi Bieu do (Cua so nay se block code lai cho den khi tat di)
    GuiShowIncomeChart(avgIncomes, maxIncomeValue);

    // 4. Hien thi Thong ke chi tiet (Sau khi tat bieu do)
    stringstream ss;
    ss << fixed << setprecision(2);
    
    // --- GDP Section ---
    ss << "TOTAL INCOME (GDP):\n";
    ss << "Total: " << (M.second + R.second + S.second) * 12 << " USD/year\n";
    ss << " - Sina: " << S.second * 12 << "\n";
    ss << " - Rose: " << R.second * 12 << "\n";
    ss << " - Maria: " << M.second * 12 << "\n";
    
    ss << "Highest GDP: ";
    if (M.second >= R.second && M.second >= S.second) ss << "Maria\n";
    else if (R.second >= M.second && R.second >= S.second) ss << "Rose\n";
    else ss << "Sina\n";

    ss << "\n-----------------------------\n\n";

    // --- Per Capita Section ---
    ss << "INCOME PER CAPITA:\n";
    double totalPop = profiles.size();
    if (totalPop > 0)
        ss << "Average: " << (M.second + R.second + S.second) / totalPop << " USD/person/month\n";
    
    if (S.first > 0) ss << " - Sina: " << S.second / S.first << "\n";
    if (R.first > 0) ss << " - Rose: " << R.second / R.first << "\n";
    if (M.first > 0) ss << " - Maria: " << M.second / M.first << "\n";

    ss << "Highest per capita: ";
    double mPer = (M.first > 0) ? M.second/M.first : 0;
    double rPer = (R.first > 0) ? R.second/R.first : 0;
    double sPer = (S.first > 0) ? S.second/S.first : 0;

    if (mPer >= rPer && mPer >= sPer) ss << "Maria";
    else if (rPer >= mPer && rPer >= sPer) ss << "Rose";
    else ss << "Sina";

    GuiCout(ss.str());
}

void Admin::sixDegreesOfSeparation() {
    string idA = GuiCin("Person header ID:");
    if (idA.empty()) return;

    string targetID = GuiCin("Person target ID:");
    if (targetID.empty()) return;

    auto targetA = IDHash.find(idA);
    auto targetB = IDHash.find(targetID);

    if (targetA == IDHash.end()) {
        GuiCout("There were no person ID by " + idA);
        return;
    }
    if (targetB == IDHash.end()) {
        GuiCout("There were no person ID by " + targetID);
        return;
    }

    Person* header = targetA->second;
    Person* target = targetB->second;

    if (header == target) {
        string msg = "Both IDs belong to the same person: " + header->getFullName();
        GuiCout(msg);
        return;
    }
    
    // init adjacency list
    HashMap<string, MyVector<string>> adj; 
    for (Person* p : profiles) {
        string pID = p->getPersonID();
        Person* partner = p->getPartner();

        if (partner) {
            adj[pID].push_back(partner->getPersonID());
            adj[partner->getPersonID()].push_back(pID);
        }

        Household* hh = p->getHost()->getHousehold();
        for (Person* member : hh->Member) {
            if (member == p) continue;
            adj[pID].push_back(member->getPersonID());
            adj[member->getPersonID()].push_back(pID);
        }
    }

    // BFS initialization
    queue<string> q;
    HashMap<string, string> parent;
    MyVector<Person*> path;

    q.push(header->getPersonID());
    parent[header->getPersonID()] = ""; 

    bool found = false;

    while (!q.empty()) {
        string curID = q.front();
        q.pop();

        MyVector<string>& neighbors = adj[curID];
        for (const string& eachID : neighbors) {
            if (parent.find(eachID) == parent.end()) {
                parent[eachID] = curID;

                if (eachID == targetID) {
                    // FOUND
                    found = true;
                    // Reconstruct path (Backtracking)
                    string nextID = targetID;
                    while (nextID != "") {
                        Person* p = IDHash[nextID];
                        path.push_back(p);
                        nextID = parent[nextID];
                    }

                    // Reverse path (Target -> Header ===> Header -> Target)
                    MyVector<Person*> reversed;
                    for (int i = path.size()-1; i >= 0; --i) {
                        reversed.push_back(path[i]);
                    }
                    path = reversed;
                    break;
                }
                q.push(eachID);
            }
        }
        if (found) break;
    }

    // Display result
    if (found) {
        stringstream ss;
        ss << "Path found! Degrees of separation: " << (path.size() - 1) << "\n\n";
        
        for (int i = 0; i < path.size(); ++i) {
            if (i > 0) {
                ss << "      |\n      v\n";
            }

            if (i == 0) ss << "[START] ";
            else if (i == path.size() - 1) ss << "[TARGET] ";
            else ss << "        ";

            ss << path[i]->getFullName() << " (ID: " << path[i]->getPersonID() << ")\n";
        }

        GuiCout(ss.str());
    } else {
        string msg = "No connection found between\n" + header->getFullName() + 
                     "\nand\n" + target->getFullName();
        GuiCout(msg);
    }
}

ostream& operator<<(ostream& out, const Admin& p) {
    out << "\n----------------------------------" << endl;
    out << "Personal information:" << endl;
    out << "Person ID: " << p.PersonID << endl;
    out << "Full Name: " << p.FullName << endl;
    out << "Birthday: " << p.Birthday << " (Age: " << p.Age << ")" << endl;
    out << "Gender: " << (p.Gender?"Male":"Female") << endl;
    out << "Address: " << p.Address << endl;
    out << "Job: " << p.Job << " (Income: (per month) " << p.Income << " USD)" << endl;
    out << "Marriage: ";
    if (p.Partner != nullptr)
        out << p.Partner->getFullName() << "    ID: " << p.Partner->getPersonID() << (p.Gender?" (Wife)":" (Husband)") << endl;
    else out << "Single" << endl;
    out << "Household ID: " << p.HouseholdID << endl;
    // if (p.Host != nullptr)
    out << "Host of Household: " << p.HostPtr->getFullName() << "    ID: " << p.HostPtr->getPersonID() << endl;
    out << "Region: " << p.Region << endl;
    out << "\n----------------------------------" << endl;
    return out;
}