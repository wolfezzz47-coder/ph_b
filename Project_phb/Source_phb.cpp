#include<iostream>
#include<Windows.h>
#include<cstring>
#include<fstream>
using namespace std;

const int MAX_CONTACTS = 100;
const char* FILENAME = "phonebook.dat";

class phone_book
{
private:
    char id[100];
    long long home_phone;
    long long phone;
    char additional_contact_information[100];
public:
    void input()
    {
        cout << "Введіть ПІБ: ";
        cin.getline(id, 100);
        cout << "Введіть домашній телефон: ";
        cin >> home_phone;
        cout << "Введіть мобільний телефон: ";
        cin >> phone;
        cin.ignore();
        cout << "Введіть додаткову інформацію: ";
        cin.getline(additional_contact_information, 100);
    }

    void print() const
    {
        cout << "-------------------------------\n";
        cout << "ПІБ: " << id << "\n";
        cout << "Домашній телефон: " << home_phone << "\n";
        cout << "Мобільний телефон: " << phone << "\n";
        cout << "Додаткова інформація: " << additional_contact_information << "\n";
        cout << "--------------------------------\n";
    }

    bool matchName(const char* name) const
    {
        int i = 0;
        while (id[i] && name[i]) {
            char a = (id[i] >= 'A' && id[i] <= 'Z') ? id[i] + 32 : id[i];
            char b = (name[i] >= 'A' && name[i] <= 'Z') ? name[i] + 32 : name[i];
            if (a != b) return false;
            i++;
        }
        return id[i] == '\0' && name[i] == '\0';
    }

    const char* getName() const { return id; }

    void writeToFile(ofstream& out) const
    {
        out.write(reinterpret_cast<const char*>(this), sizeof(phone_book));
    }

    void readFromFile(ifstream& in)
    {
        in.read(reinterpret_cast<char*>(this), sizeof(phone_book));
    }
};

class PhoneBookManager
{
private:
    phone_book contacts[MAX_CONTACTS];
    int count;

public:
    PhoneBookManager() : count(0) {}

    void addContact()
    {
        if (count >= MAX_CONTACTS)
        {
            cout << "Телефонна книга повна!\n";
            return;
        }
        cin.ignore();
        contacts[count].input();
        count++;
        cout << "Абонента додано!\n";
    }

    void showAll() const
    {
        if (count == 0)
        {
            cout << "Телефонна книга порожня.\n";
            return;
        }
        cout << "\n===== УСІ АБОНЕНТИ (" << count << ") =====\n";
        for (int i = 0; i < count; i++)
        {
            cout << "[" << i + 1 << "] ";
            contacts[i].print();
        }
    }

    void searchByName() const
    {
        char name[100];
        cin.ignore();
        cout << "Введіть ПІБ для пошуку: ";
        cin.getline(name, 100);

        bool found = false;
        for (int i = 0; i < count; i++)
        {
            if (contacts[i].matchName(name))
            {
                contacts[i].print();
                found = true;
            }
        }
        if (!found)
            cout << "Абонента \"" << name << "\" не знайдено.\n";
    }

    void deleteByName()
    {
        char name[100];
        cin.ignore();
        cout << "Введіть ПІБ для видалення: ";
        cin.getline(name, 100);

        int removed = 0;
        for (int i = 0; i < count; i++)
        {
            if (contacts[i].matchName(name))
            {
                for (int j = i; j < count - 1; j++)
                    contacts[j] = contacts[j + 1];
                count--;
                i--;
                removed++;
            }
        }

        if (removed > 0)
            cout << "Видалено записів: " << removed << "\n";
        else
            cout << "Абонента \"" << name << "\" не знайдено.\n";
    }

    void saveToFile() const
    {
        ofstream out(FILENAME, ios::binary);
        if (!out)
        {
            cout << "Помилка відкриття файлу для запису!\n";
            return;
        }
        out.write(reinterpret_cast<const char*>(&count), sizeof(count));
        for (int i = 0; i < count; i++)
            contacts[i].writeToFile(out);
        out.close();
        cout << "Збережено " << count << " абонент(ів) у файл.\n";
    }


    void loadFromFile()
    {
        ifstream in(FILENAME, ios::binary);
        if (!in)
        {
            cout << "Файл не знайдено. Починаємо з порожньої книги.\n";
            return;
        }
        in.read(reinterpret_cast<char*>(&count), sizeof(count));
        for (int i = 0; i < count; i++)
            contacts[i].readFromFile(in);
        in.close();
        cout << "Завантажено " << count << " абонент(ів).\n";
    }
};

void printMenu()
{
    cout << "\n========== ТЕЛЕФОННА КНИГА ==========\n";
    cout << "1. Додати абонента\n";
    cout << "2. Показати всіх абонентів\n";
    cout << "3. Пошук за ПІБ\n";
    cout << "4. Видалити абонента за ПІБ\n";
    cout << "5. Зберегти у файл\n";
    cout << "6. Завантажити з файлу\n";
    cout << "0. Вийти\n";
    cout << "=====================================\n";
    cout << "Ваш вибір: ";
}

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    PhoneBookManager manager;
    manager.loadFromFile();

    int choice;
    do
    {
        printMenu();
        cin >> choice;

        switch (choice)
        {
        case 1: manager.addContact();   break;
        case 2: manager.showAll();      break;
        case 3: manager.searchByName(); break;
        case 4: manager.deleteByName(); break;
        case 5: manager.saveToFile();   break;
        case 6: manager.loadFromFile(); break;
        case 0:
            manager.saveToFile();
            cout << "До побачення!\n";
            break;
        default:
            cout << "Невірний вибір.\n";
        }
    } while (choice != 0);

    return 0;
}
