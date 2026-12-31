#include <iostream>
#include <string>
#include <fstream>

using namespace std;

const char* FILENAME = "PhoneBook.txt";

class Abonent
{
private:
    string PIB;
    string PersonalNum;
    string workNum;
    string additionalInfo;
    static int count;
public:
    static int getCount() { return count; }
    
    Abonent() :PIB("No PIB"), PersonalNum("No info"), workNum("No info"), additionalInfo("No info") { count++; }

    Abonent(string pib) :Abonent()
    {
        this->PIB = pib;
    }
    Abonent(string pib, string PersonalNum) :Abonent(pib)
    {
        this->PersonalNum = PersonalNum;
    }
    Abonent(string pib, string PersonalNum, string workNum) :Abonent(pib, PersonalNum)
    {
        this->workNum = workNum;
    }
    Abonent(string pib, string PersonalNum, string workNum, string additinalInfo) :Abonent(pib, PersonalNum, workNum)
    {
        this->additionalInfo = additinalInfo;
    }

    string getPIB() { return PIB; }
    string getPersonalNum() { return PersonalNum; }
    string getWorkNum() { return workNum; }

    void Print()
    {
        cout << "--- Abonent Info ---" << endl;
        cout << "PIB : " << PIB << endl;
        cout << "Personal number : " << PersonalNum << endl;
        cout << "Word number : " << workNum << endl;
        cout << "Additional info : " << additionalInfo << endl << endl;
    }
    void Fill()
    {
        cout << "Enter PIB : ";
        getline(cin, PIB);
        cout << "Enter personal number : ";
        getline(cin, PersonalNum);
        cout << "Enter work number : ";
        getline(cin, workNum);
        cout << "Enter additional info : ";
        getline(cin, additionalInfo);
    }
    void SaveToFile()
    {
        ofstream f_out(FILENAME, ios_base::app);
        f_out << PIB << ";";
        f_out << PersonalNum << ";";
        f_out << workNum << ";";
        f_out << additionalInfo << "|";

        f_out.close();
    }
    void FillFromFile(string PIB, string workNum, string PersonalNum)
    {
        this->PIB = PIB;
        this->workNum = workNum;
        this->PersonalNum = PersonalNum;
    }
    ~Abonent()
    {
        count--;
    }
};

class PhoneBook
{
private:
    Abonent* abonents;
    int countAbonent;
public:
    PhoneBook() : abonents(nullptr), countAbonent(0) {}
    int getCountAbonent() { return countAbonent; }
    void Add(Abonent a)
    {
        Abonent* temp = new Abonent[countAbonent + 1];
        for (int i = 0; i < countAbonent; i++)
        {
            temp[i] = abonents[i];
        }
        temp[countAbonent] = a;

        delete[] abonents;
        abonents = temp;
        countAbonent++;
    }
    void Delete(string phone)
    {
        int delIndex = -1;
        if (delIndex == -1)
        {
            cout << "Abonent not found\n";
            return;
        }
        if (countAbonent == 1)
        {
            delete[] abonents;
            abonents = nullptr;
            countAbonent = 0;
            cout << "Abonent deleted\n";
            return;
        }
        for (int i = 0; i < countAbonent; i++)
        {
            if (abonents[i].getPersonalNum() == phone || abonents[i].getWorkNum() == phone)
            {
                delIndex = i;
                break;
            }
        }

        Abonent* temp = new Abonent[countAbonent - 1];
        for (int i = 0; i < delIndex; i++)
        {
            temp[i] = abonents[i];
        }
        for (int i = delIndex; i < countAbonent - 1; i++)
        {
            temp[i] = abonents[i + 1];
        }

        delete[] abonents;
        abonents = temp;
        countAbonent--;
        cout << "Abonent deleted\n";
    }
    void SearchByName(string name)
    {
        for (int i = 0; i < countAbonent; i++)
        {
            if (abonents[i].getPIB() == name)
            {
                abonents[i].Print();
            }
        }
    }
    void SearchByPhone(string phone)
    {
        for (int i = 0; i < countAbonent; i++)
        {
            if (abonents[i].getPersonalNum() == phone || abonents[i].getWorkNum() == phone)
            {
                abonents[i].Print();
            }
        }
    }

    void ShowAll()
    {
        for (int i = 0; i < countAbonent; i++)
        {
            abonents[i].Print();
        }
    }
    void SaveAllToFile()
    {
        ofstream clear(FILENAME);
        clear.close();
        for (int i = 0; i < countAbonent; i++)
        {
            abonents[i].SaveToFile();
        }
    }

    void ReadFromFile()
    {
        ifstream f_in(FILENAME);
        if (!f_in.is_open())
        {
            cout << "Failed to open file!" << endl;
            return;
        }
        int count = 0;
        string buff_name, buff_workNum, buff_perNum;

        while (!f_in.eof() && count < countAbonent)
        {
            getline(f_in, buff_name, ';');
            getline(f_in, buff_workNum, ';');
            getline(f_in, buff_name, '|');

            abonents[count].FillFromFile(buff_name, buff_perNum, buff_perNum);
            count++;
        }
        for (int i = 0; i < countAbonent; i++)
        {
            abonents[i].Print();
        }
        f_in.close();
    }
    ~PhoneBook()
    {
        delete[] abonents;
    }
};


int Abonent::count = 0;

int main()
{
    Abonent a1("Dmytro Mykolayovych", "+380679845313", "+380679845313", "Student");
    a1.Print();

    Abonent a2("Petro", "+380984704561", "+380675315792", "Worker");
    a2.Print();

    Abonent a3("Tania", "+380981684354", "+380679845313", "Recent abonent");
    a3.Print();

    PhoneBook PB;
    PB.Add(a1);
    PB.Add(a2);
    PB.Add(a3);

    cout << "Count of Abonents = " << Abonent::getCount();
    PB.ShowAll();


    int operNum;
    do
    {
        cout << "\n************ Menu ************" << endl;
        cout << "[1] - Show all " << endl;
        cout << "[2] - Add abonent " << endl;
        cout << "[3] - Delete abonent " << endl;
        cout << "[4] - Search by name " << endl;
        cout << "[5] - Search by phone " << endl;
        cout << "[6] - Save to file " << endl;
        cout << "[7] - Read from file " << endl;
        cout << "[0] - Exit " << endl;
        cout << "Your option : ";
        cin >> operNum;
        cin.ignore();
        switch (operNum)
        {
        case 1:
            PB.ShowAll();
            break;
        case 2:
        {
            Abonent newAbonent;
            newAbonent.Fill();
            PB.Add(newAbonent);
            cout << "Abonent added.\n\n";
            break;
        }
        case 3:
        {
            string phone;
            cout << "Enter phone to delete : ";
            getline(cin, phone);
            PB.Delete(phone);
            break;
        }
        case 4:
        {
            string name;
            cout << "Enter PIB to search : ";
            getline(cin, name);
            PB.SearchByName(name);
            break;
        }
        case 5:
        {
            string phone;
            cout << "Enter PIB to search : ";
            getline(cin, phone);
            PB.SearchByPhone(phone);
            break;
        }
        case 6:
            PB.SaveAllToFile();
            break;
        case 7:
            PB.ReadFromFile();
            break;
        case 0:
            cout << "Good luck :)" << endl;
            break;
        default:
            cout << "Enter correct operations [1-6, 0]" << endl;
            break;
        }
    } while (operNum != 0);
}