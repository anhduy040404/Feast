#include <bits/stdc++.h>
#include <windows.h>
using namespace std;
void PrintHyphen(){
 for(int i = 0; i < 50; i += 1) cout << "-";
 cout << endl;
}
string NameSeperation(const string &Name){
    int Temporary = -1;
    for(int i = Name.size() - 1; i >= 0; i -= 1){
        if(Name[i] == ' '){
            Temporary = i;
            break;
        }
    }
    if(Temporary == -1) return Name;
    return Name.substr(Temporary + 1) + ", " + Name.substr(0, Temporary);
}
string NameArrangement(const string &Name){
    int Temporary = -1;
    for(int i = Name.size() - 1; i >= 0; i -= 1){
        if(Name[i] == ' '){
            Temporary = i;
            break;
        }
    }
    if(Temporary == -1) return Name;
    return Name.substr(Temporary + 1) + " " + Name.substr(0, Temporary);
}
string Decapitalize(const string &a){
    string New;
    for(int i = 0; i < a.size(); i += 1){
        if(a[i] <= 'Z' && a[i] >= 'A'){
            char x = a[i] + 32;
            New += x;
        }
        else New += a[i];
    }
    return New;
}
bool KeywordFinder(const string &Name, const string &Keyword){
    if(Keyword.size() > Name.size()) return false;
    auto b = Decapitalize(Name).find(Keyword);
    if(b == string::npos) return false;
    return true;
}
struct customer{
    friend struct CustomerStorage;
public:
    string CustomerCode;
    string Name;
    string PhoneNumber;
    string Email;
    customer() = default;
    customer(string CustomerCode, string Name, string PhoneNumber, string Email){
        this->CustomerCode = CustomerCode;
        this->Name = Name;
        this->PhoneNumber = PhoneNumber;
        this->Email = Email;
    }
    customer& operator=(const customer &r){
        this->CustomerCode = r.CustomerCode;
        this->Name = r.Name;
        this->PhoneNumber = r.PhoneNumber;
        this->Email = r.Email;
        return *this;
    }
    void Save(ofstream& out) const{
        int CustomerCodeSize = CustomerCode.size();
        int NameSize = Name.size();
        int PhoneNumberSize = PhoneNumber.size();
        int EmailSize = Email.size();
        out.write((char*) &CustomerCodeSize, sizeof(CustomerCodeSize));
        out.write((char*) &NameSize, sizeof(NameSize));
        out.write((char*) &PhoneNumberSize, sizeof(PhoneNumberSize));
        out.write((char*) &EmailSize, sizeof(EmailSize));
        out.write((char*) &CustomerCode[0], CustomerCodeSize);
        out.write((char*) &Name[0], NameSize);
        out.write((char*) &PhoneNumber[0], PhoneNumberSize);
        out.write((char*) &Email[0], EmailSize);
    }
private:
};
bool CompareByName(const pair<string, customer> &a, const pair<string, customer> &b){
    return a.first < b.first;
}

struct CustomerStorage{
    friend struct customer;
public:
    unordered_map<string, customer> CodeStorage;
    void Export(){
        int StorageSize = CodeStorage.size();
        ofstream out("G:\\C++\\New folder\\Customers.dat", ios::binary);
        out.write((char*) &StorageSize, sizeof(StorageSize));
        for(const auto &i : CodeStorage){
            i.second.Save(out);
        }
        out.close();
    }
    void DisplayCustomers(string InputName){
        vector<pair<string, customer>> NameContainer;
        for(const auto &i : CodeStorage){
            string Temporary = NameArrangement(i.second.Name);
            if(KeywordFinder(Temporary, InputName)){
                NameContainer.push_back({Temporary, i.second});
            }
        }
        if(!NameContainer.size()) cout << "No one matches the search criteria!" << endl;
        else{
            sort(NameContainer.begin(), NameContainer.end(), CompareByName);
            PrintHyphen();
            cout << "Code   |Customer name              |Phone      |Email" << endl;
            PrintHyphen();
            for(int i = 0; i < NameContainer.size(); i += 1){
                cout << NameContainer[i].second.CustomerCode << "  |" << NameSeperation(NameContainer[i].second.Name);
                for(int j = 0; j <= 26 - NameSeperation(NameContainer[i].second.Name).size(); j += 1) cout << ' ';
                cout << '|' << NameContainer[i].second.PhoneNumber << " |" << NameContainer[i].second.Email << endl;
            }
            PrintHyphen();
        }
    }
    void DisplayAll(){
        if(CodeStorage.size()){
            vector<pair<string, customer>> NameContainer;
            for(const auto &i : CodeStorage){
                string Temporary = NameArrangement(i.second.Name);
                NameContainer.push_back({Temporary, i.second});
            }
            sort(NameContainer.begin(), NameContainer.end(), CompareByName);
            PrintHyphen();
            cout << "Code   |Customer name               |Phone      |Email" << endl;
            PrintHyphen();
            for(int i = 0; i < NameContainer.size(); i += 1){
                cout << NameContainer[i].second.CustomerCode << "  |" << NameSeperation(NameContainer[i].second.Name);
                for(int j = 0; j <= 26 - NameSeperation(NameContainer[i].second.Name).size(); j += 1) cout << ' ';
                cout << '|' << NameContainer[i].second.PhoneNumber << " |" << NameContainer[i].second.Email << endl;
            }
            PrintHyphen();
        }
        else cout << "Does not have any customer information" << endl;
    }
    void Import(){
        ifstream in("G:\\C++\\New folder\\Customers.dat", ios::binary);
        if(!in) return;
        int StorageSize = 0;
        in.read((char*) &StorageSize, sizeof(StorageSize));
        for(int i = 1; i <= StorageSize; i += 1){
            int CustomerCodeSize; int NameSize; int PhoneNumberSize; int EmailSize;
            string TemporaryCustomerCode; string TemporaryName; string TemporaryPhoneNumber; string TemporaryEmail;
            in.read((char*) &CustomerCodeSize, sizeof(CustomerCodeSize));
            in.read((char*) &NameSize, sizeof(NameSize));
            in.read((char*) &PhoneNumberSize, sizeof(PhoneNumberSize));
            in.read((char*) &EmailSize, sizeof(EmailSize));
            TemporaryCustomerCode.resize(CustomerCodeSize);
            TemporaryName.resize(NameSize);
            TemporaryPhoneNumber.resize(PhoneNumberSize);
            TemporaryEmail.resize(EmailSize);
            in.read((char*) &TemporaryCustomerCode[0], CustomerCodeSize);
            in.read((char*) &TemporaryName[0], NameSize);
            in.read((char*) &TemporaryPhoneNumber[0], PhoneNumberSize);
            in.read((char*) &TemporaryEmail[0], EmailSize);
            CodeStorage[TemporaryCustomerCode] = {TemporaryCustomerCode, TemporaryName, TemporaryPhoneNumber, TemporaryEmail};
        }
        in.close();
    }
private:
};
bool EmailChecker(const string &Email){
    if(Email.size() < 7){
        return false;
    }
    else{
        int AtCounter = 0;
        string tmp;
        if(Email[0] == '@') return false;
        for(int i = 0; i < Email.size() - 3; i += 1){
            if((Email[i] <= 'z' && Email[i] >= 'a') || (Email[i] <= '9' && Email[i] >= '0') || (Email[i] <= 'Z' && Email[i] >= 'A')){
                tmp += Email[i];
            }
            else if(Email[i] == '@'){
                tmp = "";
                AtCounter += 1;
            }
            else if(Email[i] == '.' && AtCounter == 0) tmp += Email[i];
            else if(Email[i] == '.' && AtCounter == 1) break;
            else return false;
        }
        if(tmp.size() == 0) return false;
        tmp = "";
        for(int i = Email.size() - 4; i < Email.size(); i += 1){
            tmp += Email[i];
        }
        if(tmp == ".com"){
            if(AtCounter == 1) return true;
            else return false;
        }
        else return false;
    }
}
bool CodeChecker(const string &CustomerCode){
    if(CustomerCode.size() != 5) return false;
    if(CustomerCode[0] == 'C' || CustomerCode[0] == 'G' || CustomerCode[0] == 'K'){
        for(int i = 1; i < CustomerCode.size(); i += 1){
            if(CustomerCode[i] > '9' || CustomerCode[i] < '0') return false;
        }
        return true;
    }
    return false;
}
bool NameChecker(const string &Name){
    int Recheck = 0;
    for(int i = 0; i < Name.size(); i += 1){
        if(Name[i] != ' ') Recheck += 1;
    }
    if(Recheck == 0) return false;
    if(Name.size() >= 2 && Name.size() <= 25) return true;
    return false;
}
bool PhoneNumberChecker(const string &PhoneNumber){
    if(PhoneNumber.size() != 10) return false;
    int rck = 0;
    for(int i = 0; i < 10; i += 1){
        if(PhoneNumber[i] > '9' || PhoneNumber[i] < '0') rck += 1;
    }
    if(rck != 0) return false;
    int Temporary = (PhoneNumber[1] - '0') * 10 + PhoneNumber[2] - '0';
    if((Temporary <= 39 && Temporary >= 32) || (Temporary <= 98 && Temporary >= 96) || (Temporary >= 81 && Temporary <= 88) || (Temporary == 94) || (Temporary == 91)) return true;
    else if((Temporary == 70) || (Temporary <= 79 && Temporary >= 76) || (Temporary == 89) || (Temporary == 90) || (Temporary == 93)) return true;
    else if((Temporary == 52) || (Temporary == 58) || (Temporary == 92) || (Temporary == 56) || (Temporary == 59) || (Temporary == 99)) return true;
    return false;
}
string NameStrip(const string &Name){
    string NewName;
    int FirstPosition = 0;
    for(int i = 0; i < Name.size(); i += 1){
        if(Name[i] != ' '){
            FirstPosition = i;
            break;
        }
    }
    int LastPosition = 0;
    for(int i = Name.size() - 1; i >= 0; i -= 1){
        if(Name[i] != ' '){
            LastPosition = i;
            break;
        }
    }
    for(int i = FirstPosition; i <= LastPosition; i += 1) NewName += Name[i];
    return NewName;
}
struct Menu{
    friend struct MenuStorage;
public:
    string MenuCode;
    string MenuName;
    int Price;
    string Appetizer;
    string MainCourse;
    string Dessert;
private:
};
bool cmp(const pair<int, Menu> &a, const pair<int, Menu> &b){
    return a.first < b.first;
}
vector<string> MenuDivision(string a){
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    int Counter = 0;
    string Temporary;
    vector<string> Container;
    a += ',';
    int rck = 0;
    for(int i = 0; i < a.size(); i += 1){
        if(a[i] == ',' && Counter % 2 == 0){
            if(rck == 0){
                int NewPos = 0;
                for(int i = 0; i < Temporary.size(); i += 1){
                    if((Temporary[i] <= 'z' && Temporary[i] >= 'a') || (Temporary[i] <= 'Z' && Temporary[i] >= 'A') || (Temporary[i] <= '9' && Temporary[i] >= '0')){
                        NewPos = i; break;
                    }
                }
                string Temporary2;
                for(int i = NewPos; i < Temporary.size(); i += 1){
                    Temporary2 += Temporary[i];
                }
                Container.push_back(NameStrip(Temporary2));
                Temporary = "";
            }
            else{
                Container.push_back(NameStrip(Temporary));
                Temporary = "";
            }
        }
        else if(a[i] == '"'){
            Counter += 1;
        }
        else{
            Temporary += a[i];
        }
    }
    return Container;
}
struct MenuStorage{
    friend struct Menu;
    friend struct OrderList;
public:
    vector<pair<int, Menu>> MenuCompilation;
    unordered_map<string, Menu> MenuList;
    void Import(){
        int MenuStorageSize;
        ifstream in("G:\\C++\\New folder\\feastMenu.csv");
        if(in){
            string Temporary;
            SetConsoleCP(65001);
            SetConsoleOutputCP(65001);
            while(getline(in, Temporary)){
                vector<string> Container = MenuDivision(Temporary);
                if(Container.size() == 6){
                    cout << Container[0].size() << endl;
                    Menu StoredMenu = {NameStrip(Container[0]), Container[1], stoi(Container[2]), Container[3], Container[4], Container[5]};
                    MenuCompilation.push_back({stoi(Container[2]), StoredMenu});
                    MenuList[NameStrip(Container[0])] = StoredMenu;
                }
            }
            in.close();
            sort(MenuCompilation.begin(), MenuCompilation.end(), cmp);
        }
    }
    void DisplayMenus(){
        SetConsoleOutputCP(65001);
        ifstream in("G:\\C++\\New folder\\feastMenu.csv");
        if(in){
            PrintHyphen();
            cout << "List of Set Menus for ordering party: " << endl;
            PrintHyphen();
            for(int i = 0; i < MenuCompilation.size(); i += 1){
                cout << "Code       : " << MenuCompilation[i].second.MenuCode << endl;
                cout << "Name       : " << MenuCompilation[i].second.MenuName << endl;
                cout << "Price      : " << MenuCompilation[i].second.Price << endl;
                cout << "Ingredients:" << endl;
                cout << "+ Khai vị: " << MenuCompilation[i].second.Appetizer << endl;
                cout << "+ Món chính: " << MenuCompilation[i].second.MainCourse << endl;
                cout << "+ Tráng miệng: " << MenuCompilation[i].second.Dessert << endl;
                PrintHyphen();
            }
        }
        else cout << "Cannot read data from feastMenu.csv. Please check it." << endl;
        in.close();
    }
private:
};
pair<pair<int, int>, int> ReturnDate(){
    time_t OriginalTime = time(0);
    tm* Calendar = localtime(&OriginalTime);
    return {{Calendar->tm_mday, Calendar->tm_mon + 1}, Calendar->tm_year + 1900};
}
bool CompareDate(const pair<pair<int, int>, int> &a, const pair<pair<int, int>, int> &b){
    if(a.second != b.second) return a.second > b.second;
    if(a.first.second != b.first.second) return a.first.second > b.first.second;
    if(a.first.first != b.first.first) return a.first.first > b.first.first;
    return false;
}
bool DateChecker(const string &a){
    if(a.size() != 10) return false;
    if(a[2] != '/' || a[5] != '/') return false;
    if(a[0] >= '0' && a[0] <= '9' && a[1] >= '0' && a[1] <= '9' && a[3] >= '0' && a[3] <= '9' && a[4] >= '0' && a[4] <= '9' && a[6] >= '0' && a[6] <= '9' && a[7] >= '0' && a[7] <= '9' && a[8] >= '0' && a[8] <= '9' && a[9] >= '0' && a[9] <= '9' ){
        int Day = (a[0] - '0') * 10 + a[1] - '0';
        int Month = (a[3] - '0') * 10 + a[4] - '0';
        int Year = (a[6] - '0') * 1000 + (a[7] - '0') * 100 + (a[8] - '0') * 10 + a[9] - '0';
        if(Month == 0 || Month > 12) return false;
        if((Month == 1 || Month == 3 || Month == 5 || Month == 7 || Month == 8 || Month == 10 || Month == 12) && (Day == 0 || Day > 31)) return false;
        if((Month == 4 || Month == 6 || Month == 9 || Month == 11) && (Day == 0 || Day > 30)) return false;
        if(Month == 2 && ((Year % 4 == 0 && Year % 100 != 0) || Year % 400 == 0) && (Day == 0 || Day > 29)) return false;
        if(Month == 2 && (Year % 4 != 0 || (Year % 100 == 0 && Year % 400 != 0)) && (Day == 0 || Day > 28)) return false;
        return true;
    }
    return false;
}
pair<pair<int, int>, int> DateConverter(const string &a){
    int Day = (a[0] - '0') * 10 + a[1] - '0';
    int Month = (a[3] - '0') * 10 + a[4] - '0';
    int Year = (a[6] - '0') * 1000 + (a[7] - '0') * 100 + (a[8] - '0') * 10 + a[9] - '0';
    pair<pair<int, int>, int> b;
    b.first = {Day, Month};
    b.second = Year;
    return b;
}
void DateWriter(const pair<pair<int, int>, int> &a){
    cout << a.first.first << '/' << a.first.second << '/' << a.second;
}
string DateConverter2(const pair<pair<int, int>, int> &a){
    string Temporary;
    if(to_string(a.first.first).size() == 1){
        Temporary += '0';
    }
    Temporary += to_string(a.first.first);
    Temporary += '/';
    if(to_string(a.first.second).size() == 1){
        Temporary += '0';
    }
    Temporary += to_string(a.first.second); Temporary += '/';
    Temporary += to_string(a.second);
    return Temporary;
}
struct Order{
    friend struct OrderList;
public:
    string CustomerCode;
    string CodeOfSetMenu;
    int NumberOfTables;
    pair<pair<int, int>, int> PreferredEventDate;
    Order(string CustomerCode, string CodeOfSetMenu, int NumberOfTables, pair<pair<int,int>,int> PreferredEventDate){
        this->CustomerCode = CustomerCode;
        this->CodeOfSetMenu = CodeOfSetMenu;
        this->NumberOfTables = NumberOfTables;
        this->PreferredEventDate = PreferredEventDate;
    }
    Order() = default;
    Order& operator=(const Order &o){
        this->CustomerCode = o.CustomerCode;
        this->CodeOfSetMenu = o.CodeOfSetMenu;
        this->NumberOfTables = o.NumberOfTables;
        this->PreferredEventDate = o.PreferredEventDate;
        return *this;
    }
    void Save(ofstream &out) const{
        int CustomerCodeSize = CustomerCode.size();
        int CodeOfSetMenuSize = CodeOfSetMenu.size();
        string PreferredEventDate2 = DateConverter2(PreferredEventDate);
        int EventDateSize = PreferredEventDate2.size();
        out.write((char*) &CustomerCodeSize, sizeof(int));
        out.write((char*) &CodeOfSetMenuSize, sizeof(int));
        out.write((char*) &EventDateSize, sizeof(int));
        out.write((char*) &CustomerCode[0], CustomerCodeSize);
        out.write((char*) &CodeOfSetMenu[0], CodeOfSetMenuSize);
        out.write((char*) &NumberOfTables, sizeof(int));
        out.write((char*) &PreferredEventDate2[0], EventDateSize);
    }
private:
};
MenuStorage b;
struct OrderList{
    friend struct Order;
    friend struct MenuStorage;
public:
    unordered_map<string, Order> OrderStorage;
    string OrderIDGenerator(){
        string OrderID;
        while(OrderID == "" || OrderStorage.find(OrderID) != OrderStorage.end()){
            OrderID = "";
            for(int i = 0; i < 14; i += 1){
                OrderID += char(rand() % 10 + '0');
            }
        }
        return OrderID;
    }
    void Import(){
        int Temporary = 0;
        ifstream in("G:\\C++\\New folder\\Feast Order Service.dat", ios::binary);
        if(!in) return;
        in.read((char*) &Temporary, sizeof(int));
        for(int i = 0; i < Temporary; i += 1){
            string OrderID; int CustomerCodeSize; int CodeOfSetMenuSize; int EventDateSize;
            string StoredCustomerCode; string StoredCodeOfSetMenu; int StoredNumberOfTables; string StoredEventDate;
            OrderID.resize(14);
            in.read((char*) &OrderID[0], 14);
            in.read((char*) &CustomerCodeSize, sizeof(int));
            in.read((char*) &CodeOfSetMenuSize, sizeof(int));
            in.read((char*) &EventDateSize, sizeof(int));
            StoredCustomerCode.resize(CustomerCodeSize);
            StoredCodeOfSetMenu.resize(CodeOfSetMenuSize);
            StoredEventDate.resize(EventDateSize);
            in.read((char*) &StoredCustomerCode[0], CustomerCodeSize);
            in.read((char*) &StoredCodeOfSetMenu[0], CodeOfSetMenuSize);
            in.read((char*) &StoredNumberOfTables, sizeof(int));
            in.read((char*) &StoredEventDate[0], EventDateSize);
            OrderStorage[OrderID] = {StoredCustomerCode, StoredCodeOfSetMenu, StoredNumberOfTables, DateConverter(StoredEventDate)};
        }
        in.close();
    }
    void Export(){
        int Temporary = OrderStorage.size();
        ofstream out("G:\\C++\\New folder\\Feast Order Service.dat", ios::binary);
        out.write((char*) &Temporary, sizeof(int));
        for(const auto &i : OrderStorage){
            out.write((char*) &i.first[0], 14);
            i.second.Save(out);
        }
        out.close();
    }
    void DisplayAll(){
        if(OrderStorage.size()){
            for(int i = 0; i < 15; i += 1) cout << '-'; PrintHyphen();
            cout << "ID    |Event Date|Customer ID |Set Menu |Price      |Tables | Cost       " << endl;
            for(int i = 0; i < 15; i += 1) cout << '-'; PrintHyphen();
            for(const auto &i : OrderStorage){
                cout << i.second.CustomerCode << " |"; DateWriter(i.second.PreferredEventDate);
                cout << " |" << i.second.CustomerCode << "       |" << i.second.CodeOfSetMenu << "    |";
                int Temporary = b.MenuList[i.second.CodeOfSetMenu].Price;
                int Counter = 0;
                while(Temporary > 0){
                    Temporary /= 10;
                    Counter += 1;
                }
                cout << b.MenuList[i.second.CodeOfSetMenu].Price; for(int j = 0; j < 11 - Counter; j += 1) cout << " ";
                cout << "|"; Temporary = i.second.NumberOfTables; Counter = 0;
                while(Temporary > 0){
                    Counter += 1;
                    Temporary /= 10;
                }
                for(int j = 0; j < 7 - Counter; j += 1) cout << " ";
                cout << i.second.NumberOfTables << "|" << i.second.NumberOfTables * b.MenuList[i.second.CodeOfSetMenu].Price << endl;
            }
        }
        else cout << "Does not have any customer information." << endl;
    }
private:
};
CustomerStorage a;
OrderList c;
void PrintHomeScreen(){
    int Number = 1;
    while(Number >= 1 && Number <= 8){
        system("cls");
        cout << "MAIN MENU" << endl;
        cout << "1. Register customers" << endl;
        cout << "2. Update customer information" << endl;
        cout << "3. Search for customer information by name" << endl;
        cout << "4. Display feast menus" << endl;
        cout << "5. Place a feast order" << endl;
        cout << "6. Update order information" << endl;
        cout << "7. Save data to file" << endl;
        cout << "8. Display Customer or Order lists" << endl;
        cout << "Others-Quit." << endl;
        Number = 0; cin >> Number;
        if(Number == 1){
            string Temporary = "1";
            while(Temporary == "1"){
                system("cls");
                string TemporaryCode;
                string TemporaryName;
                string TemporaryPhoneNumber;
                string TemporaryEmail;
                cout << "Enter your customer code: "; cin >> TemporaryCode;
                while(!CodeChecker(TemporaryCode) || a.CodeStorage.find(TemporaryCode) != a.CodeStorage.end()){
                    cout << "Invalid customer code. Please follow the right format and ensure the code is not in use!" << endl;
                    cout << "Enter your customer code: "; cin >> TemporaryCode;
                }
                cout << "Enter your name (between 2 and 25 characters long): "; cin.ignore(); getline(cin, TemporaryName);
                while(!NameChecker(NameStrip(TemporaryName))){
                    cout << "Invalid name. Please follow the right format!" << endl;
                    cout << "Enter your name: "; getline(cin, TemporaryName);
                }
                TemporaryName = NameStrip(TemporaryName);
                cout << "Enter your phone number: "; cin >> TemporaryPhoneNumber;
                while(!PhoneNumberChecker(TemporaryPhoneNumber)){
                    cout << "Invalid phone number. Please follow the right format!" << endl;
                    cout << "Enter your phone number: "; cin >> TemporaryPhoneNumber;
                }
                cout << "Enter your email address: "; cin >> TemporaryEmail;
                while(!EmailChecker(TemporaryEmail)){
                    cout << "Invalid email. Please follow the right format!" << endl;
                    cout << "Enter your email address: "; cin >> TemporaryEmail;
                }
                a.CodeStorage[TemporaryCode] = {TemporaryCode, TemporaryName, TemporaryPhoneNumber, TemporaryEmail};
                cout << "Customer successfully registered!" << endl;
                cout << "Menu" << endl;
                cout << "1. Enter new customers" << endl;
                cout << "Others - Return to main menu" << endl;
                cin >> Temporary;
            }
        }
        else if(Number == 2){
            string Temporary = "1";
            while(Temporary == "1"){
                system("cls");
                string TemporaryCode;
                string TemporaryName;
                string TemporaryPhoneNumber;
                string TemporaryEmail;
                cout << "Enter your customer code you want to update: "; cin >> TemporaryCode;
                while(!CodeChecker(TemporaryCode) || a.CodeStorage.find(TemporaryCode) == a.CodeStorage.end()){
                    cout << "Invalid customer code. Please follow the right format and ensure the code is in use!" << endl;
                    cout << "Enter your customer code: "; cin >> TemporaryCode;
                }
                cout << "Enter your name (between 2 and 25 characters long): "; cin.ignore(); getline(cin, TemporaryName);
                while(!NameChecker(NameStrip(TemporaryName))){
                    cout << "Invalid name. Please follow the right format!" << endl;
                    cout << "Enter your name: "; getline(cin, TemporaryName);
                }
                TemporaryName = NameStrip(TemporaryName);
                cout << "Enter your phone number: "; cin >> TemporaryPhoneNumber;
                while(!PhoneNumberChecker(TemporaryPhoneNumber)){
                    cout << "Invalid phone number. Please follow the right format!" << endl;
                    cout << "Enter your phone number: "; cin >> TemporaryPhoneNumber;
                }
                cout << "Enter your email address: "; cin >> TemporaryEmail;
                while(!EmailChecker(TemporaryEmail)){
                    cout << "Invalid email. Please follow the right format!" << endl;
                    cout << "Enter your email address: "; cin >> TemporaryEmail;
                }
                a.CodeStorage[TemporaryCode] = {TemporaryCode, TemporaryName, TemporaryPhoneNumber, TemporaryEmail};
                cout << "Customer successfully updated!" << endl;
                cout << "Menu" << endl;
                cout << "1. Update new customers" << endl;
                cout << "Others - Return to main menu" << endl;
                cin >> Temporary;
            }
        }
        else if(Number == 3){
            system("cls");
            string Temporary; cout << "Type in the name you want to search: ";
            cin.ignore(); getline(cin, Temporary);
            a.DisplayCustomers(Decapitalize(Temporary));
            cout << "Press any key to return to the main menu." << endl;
            cin.get();
        }
        else if(Number == 4){
            system("cls");
            b.DisplayMenus();
            cout << "Press any key to return to the main menu." << endl;
            cin.ignore();
            cin.get();
        }
        else if(Number == 5){
            string Temporary = "1";
            while(Temporary == "1"){
                system("cls");
                string TemporaryCode;
                string TemporaryCodeOfSetMenu;
                int TemporaryNumberOfTables;
                string TemporaryDate;
                cout << "Enter your customer code: "; cin >> TemporaryCode;
                while(!CodeChecker(TemporaryCode) || a.CodeStorage.find(TemporaryCode) == a.CodeStorage.end()){
                    cout << "Invalid customer code. Please follow the right format and ensure the code is in use!" << endl;
                    cout << "Enter your customer code: "; cin >> TemporaryCode;
                }
                cout << "Enter the set menu code: "; cin >> TemporaryCodeOfSetMenu;
                while(b.MenuList.find(TemporaryCodeOfSetMenu) == b.MenuList.end()){
                    cout << "Invalid menu code. Please ensure that the menu code exists!" << endl;
                    cout << "Enter the menu code: "; cin >> TemporaryCodeOfSetMenu;
                }
                cout << "Enter the number of tables: "; cin >> TemporaryNumberOfTables;
                while(TemporaryNumberOfTables <= 0){
                    cout << "Invalid number. Please ensure that the number of tables is higher than 0!" << endl;
                    cout << "Enter the number of tables: "; cin >> TemporaryNumberOfTables;
                }
                cout << "Enter your preferred event date: "; cin >> TemporaryDate;
                while(!DateChecker(TemporaryDate) || !CompareDate(DateConverter(TemporaryDate), ReturnDate())){
                    cout << "Invalid date. Please follow the right format DD/MM/YYYY!" << endl;
                    cout << "Enter your preferred event date: "; cin >> TemporaryDate;
                }
                int rck = 0;
                for(const auto &i : c.OrderStorage){
                    if(i.second.CustomerCode == TemporaryCode && DateConverter2(i.second.PreferredEventDate) == TemporaryDate && i.second.NumberOfTables == TemporaryNumberOfTables && i.second.CodeOfSetMenu == TemporaryCodeOfSetMenu){
                        rck += 1;
                        break;
                    }
                }
                if(rck == 0){
                    string TemporaryOrderID = c.OrderIDGenerator();
                    c.OrderStorage[TemporaryOrderID] = {TemporaryCode, TemporaryCodeOfSetMenu, TemporaryNumberOfTables, DateConverter(TemporaryDate)};
                    PrintHyphen();
                    cout << "Customer Order Information [Order ID: " << TemporaryOrderID << "]" << endl;
                    PrintHyphen();
                    cout << "Customer code : " << TemporaryCode << endl;
                    cout << "Customer name : " << a.CodeStorage[TemporaryCode].Name << endl;
                    cout << "Phone number  : " << a.CodeStorage[TemporaryCode].PhoneNumber << endl;
                    cout << "Email         : " << a.CodeStorage[TemporaryCode].Email << endl;
                    PrintHyphen();
                    cout << "Code of Set Menu : " << TemporaryCodeOfSetMenu << endl;
                    cout << "Set menu name    : " << b.MenuList[TemporaryCodeOfSetMenu].MenuName << endl;
                    cout << "Event date       : " << TemporaryDate << endl;
                    cout << "Number of tables : " << TemporaryNumberOfTables << endl;
                    cout << "Price            : " << b.MenuList[TemporaryCodeOfSetMenu].Price << endl;
                    SetConsoleOutputCP(65001);
                    cout << "Ingredients:" << endl;
                    cout << "+ Khai vị:" << b.MenuList[TemporaryCodeOfSetMenu].Appetizer << endl;
                    cout << "+ Món chính:" << b.MenuList[TemporaryCodeOfSetMenu].MainCourse << endl;
                    cout << "+ Tráng miệng:" << b.MenuList[TemporaryCodeOfSetMenu].Dessert << endl;
                    PrintHyphen();
                    cout << "Total cost       : " << TemporaryNumberOfTables * b.MenuList[TemporaryCodeOfSetMenu].Price << endl;
                    PrintHyphen();
                    cout << "Successfully ordered!" << endl;
                }
                else{
                    cout << "Duplicate data!" << endl;
                }
                cout << "Menu" << endl;
                cout << "1. Place a new feast order" << endl;
                cout << "Others - Return to main menu" << endl;
                cin >> Temporary;
            }
        }
        else if(Number == 6){
            string Temporary = "1";
            while(Temporary == "1"){
                system("cls");
                string TemporaryOrderID;
                string TemporaryCodeOfSetMenu;
                int TemporaryNumberOfTables;
                string TemporaryDate;
                cout << "Enter your order ID: "; cin >> TemporaryOrderID;
                while(c.OrderStorage.find(TemporaryOrderID) == c.OrderStorage.end()){
                    cout << "Invalid order ID. Please follow the right format and ensure the ID exists!" << endl;
                    cout << "Enter your order ID: "; cin >> TemporaryOrderID;
                }
                cout << "Enter the set menu code: "; cin >> TemporaryCodeOfSetMenu;
                while(b.MenuList.find(TemporaryCodeOfSetMenu) == b.MenuList.end()){
                    cout << "Invalid menu code. Please ensure that the menu code exists!" << endl;
                    cout << "Enter the menu code: "; cin >> TemporaryCodeOfSetMenu;
                }
                cout << "Enter the number of tables: "; cin >> TemporaryNumberOfTables;
                while(TemporaryNumberOfTables <= 0){
                    cout << "Invalid number. Please ensure that the number of tables is higher than 0!" << endl;
                    cout << "Enter the number of tables: "; cin >> TemporaryNumberOfTables;
                }
                cout << "Enter your preferred event date: "; cin >> TemporaryDate;
                while(!DateChecker(TemporaryDate) || !CompareDate(DateConverter(TemporaryDate), ReturnDate())){
                    cout << "Invalid date. Please follow the right format DD/MM/YYYY!" << endl;
                    cout << "Enter your preferred event date: "; cin >> TemporaryDate;
                }
                c.OrderStorage[TemporaryOrderID] = {c.OrderStorage[TemporaryOrderID].CustomerCode, TemporaryCodeOfSetMenu, TemporaryNumberOfTables, DateConverter(TemporaryDate)};
                cout << "Order successfully updated!" << endl;
                cout << "Menu" << endl;
                cout << "1. Place a new first order" << endl;
                cout << "Others - Return to main menu" << endl;
                cin >> Temporary;
            }
        }
        else if(Number == 7){
            system("cls");
            a.Export();
            c.Export();
            cout << "The data is successfully saved!" << endl;
            cout << "Press any key to go back to the main menu" << endl;
            cin.ignore();
            cin.get();
        }
        else if(Number == 8){
            int Temporary;
            system("cls");
            cout << "Menu" << endl;
            cout << "1. Display customers data" << endl;
            cout << "2. Display orders data" << endl;
            cin >> Temporary;
            if(Temporary == 1) a.DisplayAll();
            else if(Temporary == 2) c.DisplayAll();
            cout << "Press any key to go back to the main menu" << endl;
            cin.ignore();
            cin.get();
        }
        else{
            exit(0);
        }
    }
}
