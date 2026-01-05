#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <cctype> 

using namespace std;

string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

vector<string> getTrigrams(string text) {
    vector<string> trigrams;
    text = toLower(text);
    if (text.length() < 3) {
        if (!text.empty()) trigrams.push_back(text);
        return trigrams;
    }
    for (size_t i = 0; i <= text.length() - 3; i++) {
        trigrams.push_back(text.substr(i, 3));
    }
    return trigrams;
}


enum LifeStatus {
    DEAD = 0,
    ALIVE = 1,
    UNKNOWN = 2
};

class Person {
protected:
    string firstName, middleName, lastName;
    string birthDate, citizenship;

public:
    Person(string fn, string mn, string ln, string bDate, string country)
        : firstName(fn), middleName(mn), lastName(ln), birthDate(bDate), citizenship(country) {
    }

    virtual ~Person() {}

    string getFirstName() const {
        return firstName;
    }
    string getMiddleName() const {
        return middleName;
    }
    string getLastName() const {
        return lastName;
    }
    string getCitizenship() const {
        return citizenship;
    }
    string getBirthDate() const {
        return birthDate;
    }

    virtual string toFullString() const {
        return firstName + " " + lastName + " (" + citizenship + ")";
    }
};

class Criminal : public Person {
private:
    int id;
    string crimeDate, crimeType, noticeColor, alias, lastKnownLocation;
    double Height, Weight;
    LifeStatus status;
    bool isArrested;

public:
    Criminal(int id, string fn, string mn, string ln, string bDate, string cDate,
        string country, string type, string color, string nick, string location,
        double height, double weight, int statusValue, bool arrested)
        : Person(fn, mn, ln, bDate, country),
        id(id), crimeDate(cDate), crimeType(type), noticeColor(color),
        alias(nick), lastKnownLocation(location), Height(height),
        Weight(weight), isArrested(arrested) {
        status = static_cast<LifeStatus>(statusValue);
    }

    int getId() const {
        return id;
    }
    string getCrimeDate() const {
        return crimeDate;
    }
    string getCrimeType() const {
        return crimeType;
    }
    string getNoticeColor() const {
        return noticeColor;
    }
    string getAlias() const {
        return alias;
    }
    string getLastKnownLocation() const {
        return lastKnownLocation;
    }
    double getHeight() const {
        return Height;
    }
    double getWeight() const {
        return Weight;
    }
    LifeStatus getStatus() const {
        return status;
    }
    bool getIsArrested() const {
        return isArrested;
    }

    string getStatusString() const {
        switch (status) {
        case ALIVE:   return "Alive";
        case DEAD:    return "Deceased";
        case UNKNOWN: return "Status Unknown";
        default:      return "Unknown";
        }
    }

    void setNoticeColor(string color) {
        noticeColor = color;
    }
    void setLastKnownLocation(string loc) {
        lastKnownLocation = loc;
    }
    void setStatus(int s) {
        status = static_cast<LifeStatus>(s);
    }
    void setIsArrested(bool a) {
        isArrested = a;
    }

    string toFullString() const override {
        return to_string(id) + "|" + firstName + "|" + middleName + "|" + lastName + "|" +
            birthDate + "|" + crimeDate + "|" + citizenship + "|" + crimeType + "|" +
            noticeColor + "|" + alias + "|" + lastKnownLocation + "|" +
            to_string(Height) + "|" + to_string(Weight) + "|" +
            getStatusString() + "|" + (isArrested ? "Arrested" : "At Large");
    }

    double getSimilarityScore(string fieldData, string query) const {
        if (query.empty() || fieldData.empty()) {
            return 0.0;
        }
        vector<string> queryTrigrams = getTrigrams(query);
        vector<string> dataTrigrams = getTrigrams(fieldData);
        int matches = 0;
        for (const string& qTri : queryTrigrams) {
            for (const string& dTri : dataTrigrams) {
                if (qTri == dTri) { matches++; break; }
            }
        }
        return (double)matches / queryTrigrams.size();
    }
};


enum CommandType {
    GET_ALL,
    SEARCH,
    INRANGE,
    ADD,
    UPDATE,
    UNKNOWN_CMD
};

CommandType getCommandType(string cmd) {
    stringstream ss(cmd);
    string target;
    ss >> target;
    if (target == "GET_ALL") {
        return GET_ALL;
    }
    if (target == "SEARCH") {
        return SEARCH;
    }
    if (target == "INRANGE") {
        return INRANGE;
    }
    if (target == "ADD") {
        return ADD;
    }
    if (target == "UPDATE") {
        return UPDATE;
    }
    return UNKNOWN_CMD;
}

struct SearchQuery {
    string firstName = "", middleName = "", lastName = "";
    string birthDate = "", citizenship = "";

    int id = -1;
    string crimeDate = "", crimeType = "", noticeColor = "", alias = "", lastKnownLocation = "";
    double height = -1.0, weight = -1.0;
    int status = -1;
    int arrestedStatus = -1;

    double threshold = 0.5;

    bool isMatch(const Criminal& c) const {

        if (!firstName.empty() && c.getSimilarityScore(c.getFirstName(), firstName) < threshold) {
            return false;
        }
        if (!middleName.empty() && c.getSimilarityScore(c.getMiddleName(), middleName) < threshold) {
            return false;
        }
        if (!lastName.empty() && c.getSimilarityScore(c.getLastName(), lastName) < threshold) {
            return false;
        }
        if (!birthDate.empty() && c.getSimilarityScore(c.getBirthDate(), birthDate) < threshold) {
            return false;
        }
        if (!citizenship.empty() && c.getSimilarityScore(c.getCitizenship(), citizenship) < threshold) {
            return false;
        }


        if (id != -1 && c.getId() != id) {
            return false;
        }
        if (!crimeDate.empty() && c.getSimilarityScore(c.getCrimeDate(), crimeDate) < threshold) {
            return false;
        }
        if (!crimeType.empty() && c.getSimilarityScore(c.getCrimeType(), crimeType) < threshold) {
            return false;
        }
        if (!noticeColor.empty() && c.getSimilarityScore(c.getNoticeColor(), noticeColor) < threshold) {
            return false;
        }
        if (!alias.empty() && c.getSimilarityScore(c.getAlias(), alias) < threshold) {
            return false;
        }
        if (!lastKnownLocation.empty() && c.getSimilarityScore(c.getLastKnownLocation(), lastKnownLocation) < threshold) {
            return false;
        }
        if (height != -1.0 && c.getHeight() != height) {
            return false;
        }
        if (weight != -1.0 && c.getWeight() != weight) {
            return false;
        }
        if (status != -1 && static_cast<int>(c.getStatus()) != status) {
            return false;
        }
        if (arrestedStatus != -1) {
            bool target = (arrestedStatus == 1);
            if (c.getIsArrested() != target) {
                return false;
            }
        }

        return true;
    }
};

vector<Criminal> loadDatabase() {
    vector<Criminal> db;

    ifstream file("database.txt");
    if (!file.is_open()) {
        ofstream outputFile("output.txt");
        outputFile << "DATABASE_FILE_ERROR" << endl;
        return db;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        stringstream ss(line);
        string f[15];
        for (int i = 0; i < 15; i++) {
            getline(ss, f[i], ';');
        }
        if (!f[0].empty()) {
            db.push_back(Criminal(stoi(f[0]), f[1], f[2], f[3], f[4], f[5], f[6], f[7], f[8], f[9], f[10], stod(f[11]), stod(f[12]), stoi(f[13]), stoi(f[14]) == 1));
        }
    }
    return db;
}





int main() {

    ifstream inputFile("input.txt");
    if (!inputFile.is_open()) {
        ofstream outputFile("output.txt");
        outputFile << "INPUT_FILE_ERROR" << endl;
        return 0;
    }
    string command;
    getline(inputFile, command);
    inputFile.close();

    vector<Criminal> database = loadDatabase();
    ofstream outputFile("output.txt");

    switch (getCommandType(command)) {

    case GET_ALL:
        for (const auto& c : database) outputFile << c.toFullString() << endl;
        break;

    case SEARCH: {
        stringstream ss(command);
        string cmd, fieldName, fieldValue;
        ss >> cmd;

        SearchQuery query;

        while (ss >> fieldName >> fieldValue) {
            if (fieldName == "ID")
                query.id = stoi(fieldValue);
            else if (fieldName == "FIRSTNAME")
                query.firstName = fieldValue;
            else if (fieldName == "MIDDLENAME")
                query.middleName = fieldValue;
            else if (fieldName == "LASTNAME")
                query.lastName = fieldValue;
            else if (fieldName == "BIRTHDATE")
                query.birthDate = fieldValue;
            else if (fieldName == "CITIZENSHIP")
                query.citizenship = fieldValue;


            else if (fieldName == "CRIMEDATE")
                query.crimeDate = fieldValue;
            else if (fieldName == "CRIMETYPE")
                query.crimeType = fieldValue;
            else if (fieldName == "NOTICECOLOR")
                query.noticeColor = fieldValue;
            else if (fieldName == "ALIAS")
                query.alias = fieldValue;
            else if (fieldName == "LOCATION")
                query.lastKnownLocation = fieldValue;
            else if (fieldName == "WEIGHT")
                query.weight = stod(fieldValue);
            else if (fieldName == "HEIGHT")
                query.height = stod(fieldValue);
            else if (fieldName == "STATUS")
                query.status = stoi(fieldValue);
            else if (fieldName == "ISARRESTED")
                query.arrestedStatus = stoi(fieldValue);
        }

        int foundCount = 0;
        for (const auto& c : database) {
            if (query.isMatch(c)) {
                outputFile << c.toFullString() << endl;
                foundCount++;
            }
        }

        if (foundCount == 0) {
            outputFile << "NOT_FOUND" << endl;
        }
        break;
    }

    case INRANGE: {
        stringstream ss(command);
        string cmd, field, from, to;
        ss >> cmd >> field >> from >> to;
        int found = 0;
        for (const auto& c : database) {
            bool ok = false;
            if (field == "HEIGHT") { if (c.getHeight() >= stod(from) && c.getHeight() <= stod(to)) ok = true; }
            else if (field == "WEIGHT") { if (c.getWeight() >= stod(from) && c.getWeight() <= stod(to)) ok = true; }
            else if (field == "ID") { if (c.getId() >= stoi(from) && c.getId() <= stoi(to)) ok = true; }
            else if (field == "BIRTHDATE") { if (c.getBirthDate() >= from && c.getBirthDate() <= to) ok = true; }

            if (ok) { outputFile << c.toFullString() << endl; found++; }
        }
        if (found == 0) outputFile << "NOT_FOUND" << endl;
        break;
    }

    case ADD: {
        string rowData = command.substr(4);

        stringstream ss(rowData);
        string idStr;
        getline(ss, idStr, ';');
        int newId = stoi(idStr);

        bool idExists = false;
        for (const auto& c : database) {
            if (c.getId() == newId) {
                idExists = true;
                break;
            }
        }

        if (idExists) {
            outputFile << "ERROR: ID_" << newId << "_ALREADY_EXISTS" << endl;
        }
        else {
            ifstream checkFile("database.txt", ios::ate);
            bool needsNewline = (checkFile.tellg() > 0);
            checkFile.close();

            ofstream dbFile("database.txt", ios::app);
            if (dbFile.is_open()) {
                if (needsNewline) dbFile << endl;
                dbFile << rowData;
                dbFile.close();
                outputFile << "SUCCESS: Record added" << endl;
                return 0;
            }
            else {
                outputFile << "ERROR: Access denied" << endl;
            }
        }
        break;
    }

    case UPDATE: {
        stringstream ss(command);
        string cmd, fieldName, newValue;
        int targetId;

        ss >> cmd >> targetId >> fieldName;
        getline(ss, newValue);

        if (!newValue.empty() && newValue[0] == ' ')
            newValue.erase(0, 1);

        bool found = false;
        for (auto& c : database) {
            if (c.getId() == targetId) {
                found = true;
                if (fieldName == "NOTICECOLOR") 
                    c.setNoticeColor(newValue);
                else if (fieldName == "LOCATION") 
                    c.setLastKnownLocation(newValue);
                else if (fieldName == "STATUS") {
                    try {
                        int s = stoi(newValue);
                        if (s < 0 || s > 2) {
                            outputFile << "ERROR: STATUS must be 0,1,2" << endl;
                            return 0;
                        }
                        c.setStatus(s);
                    }
                    catch (...) {
                        outputFile << "ERROR: STATUS must be numeric" << endl;
                        return 0;
                    }
                }
                else if (fieldName == "ISARRESTED") {
                    try {
                        int a = stoi(newValue);
                        if (a != 0 && a != 1) {
                            outputFile << "ERROR: ISARRESTED must be 0 or 1" << endl;
                            return 0;
                        }
                        c.setIsArrested(a == 1);
                    }
                    catch (...) {
                        outputFile << "ERROR: ISARRESTED must be numeric" << endl;
                        return 0;
                    }
                }
                break;
            }
        }

        if (found) {
            ofstream dbFile("database.txt", ios::trunc);
            for (const auto& c : database) {
                dbFile << c.getId() << ";" << c.getFirstName() << ";" << c.getMiddleName() << ";"
                    << c.getLastName() << ";" << c.getBirthDate() << ";" << c.getCrimeDate() << ";"
                    << c.getCitizenship() << ";" << c.getCrimeType() << ";" << c.getNoticeColor() << ";"
                    << c.getAlias() << ";" << c.getLastKnownLocation() << ";" << c.getHeight() << ";"
                    << c.getWeight() << ";" << (int)c.getStatus() << ";" << (c.getIsArrested() ? 1 : 0) << endl;
            }
            dbFile.close();

            outputFile << "SUCCESS: Record updated" << endl;
            outputFile.close();
            return 0;
        }
        else {
            outputFile << "ERROR: ID not found" << endl;
            outputFile.close();
            return 0;
        }
        break;
    }
    default:
        outputFile << "ERROR: Unknown command" << endl;
    }
    return 0;
}
