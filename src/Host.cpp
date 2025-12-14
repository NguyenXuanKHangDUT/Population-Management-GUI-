#include "Host.hpp"

#include "Person.hpp"
#include "Household.hpp"

#include <iostream>
#include <string>

#include "DSA/Algorithms.h"
#include "GUI.h"

using namespace std;

extern MyVector<Person*> profiles;
extern HashMap<string, Person*> IDHash;
extern HashMap<string, int> PersonIndex;

Host::Host(const string& pID, const string& hID, const string& fName, const string& bDay, bool gend, const string& addr, const string& pnID, const string& job, const double& inc, const string& pwd) 
        : Person(pID, hID, fName, bDay, gend, addr, pnID, job, inc, pwd) {
            this->hhPtr = nullptr;
        }
Host::~Host() {
    hhPtr = nullptr;
}
// getter
Household* Host::getHousehold() const {
    return this->hhPtr;
}

// setter
void Host::setHousehold(Household* h) {
    this->hhPtr = h;
}

// functional methods
bool Host::banishMember() {
    while (true) {
        string name = GuiCin("Name:");

        if (name.empty()) {
            return false;
        }

        if (name == this->getFullName()) {
            GuiCout("You cannot banish yourself from the household\nChoose another one!");
            continue;
        }

        Person* member = this->hhPtr->getPersonByName(name);
        if (!member) {
            string msg = "There were no member who name: " + name + "; type again";
            GuiCout(msg);
            continue;
        }

        this->hhPtr->removeMember(member);
        return true;
    }
}

bool Host::summonMember() {
    string name = GuiCin("Full Name:");
    if (name.empty()) return false;

    date bDay;
    cin >> bDay; 
    string bd = bDay.getDate_String();

    string gdStr = GuiCin("Gender (1: Male, 0: Female):");
    bool gd = (gdStr == "1");

    string j = GuiCin("Job:");

    string icStr = GuiCin("Income (USD):");
    double ic = 0.0;
    try {
        if (!icStr.empty()) ic = std::stod(icStr);
    } catch (...) {
        ic = 0.0;
    }

    string newID = makeUniqueID(name, bd, gd, this->Region);

    Person* member = new Person(newID, this->HouseholdID, name, bd, gd, this->Address, "'null'", j, ic, "11111111");
    member->setHost(this);
    this->hhPtr->addMember(member);

    // add to global profiles and IDHash
    IDHash[member->getPersonID()] = member;
    profiles.push_back(member);
    PersonIndex[member->getPersonID()] = profiles.size()-1;
    
    string msg = member->getFullName() + " has been added successfully with Personal ID: " + member->getPersonID() + " to your household.";
    GuiCout(msg);
    return true;
}

ostream& operator<<(ostream& out, const Host& p) {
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