#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include <windows.h>

using namespace std;

struct PhoneRecord {
    char phone[3];       
    int room;            
    string employees[4]; 
    int empCount;        
};

void Create(PhoneRecord*& p, int& N);
void Print(PhoneRecord* p, const int N);
void AddRecord(PhoneRecord*& p, int& N);
void DeleteRecord(PhoneRecord*& p, int& N, int index);
void EditRecord(PhoneRecord* p, int index);
void SaveToFile(PhoneRecord* p, const int N, const char* filename);
void LoadFromFile(PhoneRecord*& p, int& N, const char* filename);

int FindByPhone(PhoneRecord* p, int N, const char* phone);
int FindByRoom(PhoneRecord* p, int N, int room);
int FindByLastName(PhoneRecord* p, int N, string lastName, int& empIndex);

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int N = 0;
    PhoneRecord* p = nullptr;
    char filename[100];
    int menuItem;

    do {
        cout << "[1] Сформувати нову базу" << endl;
        cout << "[2] Вивести всю базу" << endl;
        cout << "[3] Додати запис" << endl;
        cout << "[4] Вилучити запис за номером телефону" << endl;
        cout << "[5] Редагувати запис" << endl;
        cout << "[6] Пошук за номером телефону" << endl;
        cout << "[7] Пошук за номером приміщення" << endl;
        cout << "[8] Пошук за прізвищем службовця" << endl;
        cout << "[9] Запис у файл" << endl;
        cout << "[10] Зчитування з файлу" << endl;
        cout << "[0] Вихід" << endl;
        cout << "Виберіть дію: "; cin >> menuItem;

        switch (menuItem) {
        case 1:
            Create(p, N);
            break;
        case 2:
            Print(p, N);
            break;
        case 3:
            AddRecord(p, N);
            break;
        case 4: {
            char searchPhone[3];
            cout << "Введіть номер телефону для видалення: "; cin >> searchPhone;
            int idx = FindByPhone(p, N, searchPhone);
            if (idx != -1) DeleteRecord(p, N, idx);
            else cout << "Запис не знайдено!" << endl;
            break;
        }
        case 5: {
            char searchPhone[3];
            cout << "Введіть номер телефону для редагування: "; cin >> searchPhone;
            int idx = FindByPhone(p, N, searchPhone);
            if (idx != -1) EditRecord(p, idx);
            else cout << "Запис не знайдено!" << endl;
            break;
        }
        case 6: {
            char searchPhone[3];
            cout << "Введіть номер телефону: "; cin >> searchPhone;
            int idx = FindByPhone(p, N, searchPhone);
            if (idx != -1) {
                cout << "Приміщення: " << p[idx].room << "\nСлужбовці: ";
                for (int i = 0; i < p[idx].empCount; i++) cout << p[idx].employees[i] << " ";
                cout << endl;
            }
            else cout << "Не знайдено!" << endl;
            break;
        }
        case 7: {
            int searchRoom;
            cout << "Введіть номер приміщення: "; cin >> searchRoom;
            int idx = FindByRoom(p, N, searchRoom);
            if (idx != -1) cout << "Номер телефону: " << p[idx].phone << endl;
            else cout << "Не знайдено!" << endl;
            break;
        }
        case 8: {
            string name; int empIdx;
            cout << "Введіть прізвище: "; cin >> name;
            int idx = FindByLastName(p, N, name, empIdx);
            if (idx != -1) cout << "Телефон: " << p[idx].phone << ", Приміщення: " << p[idx].room << endl;
            else cout << "Не знайдено!" << endl;
            break;
        }
        case 9:
            cout << "Ім'я файлу: "; cin >> filename;
            SaveToFile(p, N, filename);
            break;
        case 10:
            cout << "Ім'я файлу: "; cin >> filename;
            LoadFromFile(p, N, filename);
            break;
        }
    } while (menuItem != 0);

    if (p) delete[] p;
    return 0;
}


void Create(PhoneRecord*& p, int& N) {
    if (p) delete[] p;
    cout << "Кількість номерів: "; cin >> N;
    p = new PhoneRecord[N];
    for (int i = 0; i < N; i++) {
        cout << "Запис №" << i + 1 << endl;
        cout << " Номер (2 цифри): "; cin >> p[i].phone;
        cout << " Приміщення: "; cin >> p[i].room;
        cout << " Кількість людей (1-4): "; cin >> p[i].empCount;
        for (int j = 0; j < p[i].empCount; j++) {
            cout << "  Прізвище " << j + 1 << ": "; cin >> p[i].employees[j];
        }
    }
}

void Print(PhoneRecord* p, const int N) {
    string line = "-----------------------------------------------------------------";

    cout << line << endl;
    cout << "| " << setw(10) << left << "Телефон"
        << " | " << setw(12) << left << "Приміщення"
        << " | " << setw(35) << left << "Службовці" << " |" << endl;
    cout << line << endl;

    for (int i = 0; i < N; i++) {
        cout << "| " << setw(10) << left << p[i].phone
            << " | " << setw(12) << left << p[i].room
            << " | ";

        string list = "";
        for (int j = 0; j < p[i].empCount; j++) {
            list += p[i].employees[j] + (j == p[i].empCount - 1 ? "" : ", ");
        }

        if (list.length() > 35) list = list.substr(0, 32) + "...";

        cout << setw(35) << left << list << " |" << endl;
    }
    cout << line << endl;
}

void AddRecord(PhoneRecord*& p, int& N) {
    PhoneRecord* temp = new PhoneRecord[N + 1];
    for (int i = 0; i < N; i++) temp[i] = p[i];
    cout << "Новий запис:" << endl;
    cout << " Номер: "; cin >> temp[N].phone;
    cout << " Приміщення: "; cin >> temp[N].room;
    cout << " Кількість людей: "; cin >> temp[N].empCount;
    for (int j = 0; j < temp[N].empCount; j++) {
        cout << "  Прізвище " << j + 1 << ": "; cin >> temp[N].employees[j];
    }
    delete[] p;
    p = temp;
    N++;
}

void DeleteRecord(PhoneRecord*& p, int& N, int index) {
    PhoneRecord* temp = new PhoneRecord[N - 1];
    for (int i = 0, j = 0; i < N; i++) {
        if (i != index) temp[j++] = p[i];
    }
    delete[] p;
    p = temp;
    N--;
}

void EditRecord(PhoneRecord* p, int index) {
    cout << "Нові дані для телефону " << p[index].phone << ":" << endl;
    cout << " Нове приміщення: "; cin >> p[index].room;
    cout << " Нова кількість людей: "; cin >> p[index].empCount;
    for (int j = 0; j < p[index].empCount; j++) {
        cout << "  Прізвище " << j + 1 << ": "; cin >> p[index].employees[j];
    }
}

void SaveToFile(PhoneRecord* p, const int N, const char* filename) {
    ofstream fout(filename, ios::binary);
    fout.write((char*)&N, sizeof(N));
    for (int i = 0; i < N; i++) {
        fout.write(p[i].phone, 3);
        fout.write((char*)&p[i].room, sizeof(int));
        fout.write((char*)&p[i].empCount, sizeof(int));
        for (int j = 0; j < 4; j++) {
            size_t len = p[i].employees[j].size();
            fout.write((char*)&len, sizeof(len));
            fout.write(p[i].employees[j].c_str(), len);
        }
    }
    fout.close();
}

void LoadFromFile(PhoneRecord*& p, int& N, const char* filename) {
    ifstream fin(filename, ios::binary);
    if (!fin) return;
    if (p) delete[] p;
    fin.read((char*)&N, sizeof(N));
    p = new PhoneRecord[N];
    for (int i = 0; i < N; i++) {
        fin.read(p[i].phone, 3);
        fin.read((char*)&p[i].room, sizeof(int));
        fin.read((char*)&p[i].empCount, sizeof(int));
        for (int j = 0; j < 4; j++) {
            size_t len;
            fin.read((char*)&len, sizeof(len));
            char* buf = new char[len + 1];
            fin.read(buf, len);
            buf[len] = '\0';
            p[i].employees[j] = buf;
            delete[] buf;
        }
    }
    fin.close();
}

int FindByPhone(PhoneRecord* p, int N, const char* phone) {
    for (int i = 0; i < N; i++) if (strcmp(p[i].phone, phone) == 0) return i;
    return -1;
}

int FindByRoom(PhoneRecord* p, int N, int room) {
    for (int i = 0; i < N; i++) if (p[i].room == room) return i;
    return -1;
}

int FindByLastName(PhoneRecord* p, int N, string lastName, int& empIndex) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < p[i].empCount; j++) {
            if (p[i].employees[j] == lastName) {
                empIndex = j;
                return i;
            }
        }
    }
    return -1;
}