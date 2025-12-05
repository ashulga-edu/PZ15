#include <iostream>
#include <string>
#include <limits>
#include <io.h>
#include <fcntl.h>
#include <vector>
#include <fstream>
#include <locale>
#include <codecvt>
#include <cstdlib>

#define NOMINMAX
#include <windows.h>

using namespace std;

wstring utf8ToWstring(const string& s)
{
    wstring_convert<codecvt_utf8_utf16<wchar_t>> conv;
    return conv.from_bytes(s);
}

string wstringToUtf8(const wstring& ws)
{
    wstring_convert<codecvt_utf8_utf16<wchar_t>> conv;
    return conv.to_bytes(ws);
}

void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

int readInt()
{
    int x;
    while (true)
    {
        if (wcin >> x)
            return x;
        wcin.clear();
        wcin.ignore(numeric_limits<streamsize>::max(), L'\n');
        wcout << L"Помилка вводу. Спробуйте ще раз: ";
    }
}

double readDouble()
{
    double x;
    while (true)
    {
        if (wcin >> x)
            return x;
        wcin.clear();
        wcin.ignore(numeric_limits<streamsize>::max(), L'\n');
        wcout << L"Помилка вводу. Спробуйте ще раз: ";
    }
}

class Building
{
protected:
    wstring address;
    int floors;
public:
    Building() : address(L""), floors(0) {}
    Building(const wstring& a, int f) : address(a), floors(f) {}
    virtual ~Building() {}
    virtual void print() const
    {
        wcout << L"Будинок: " << address << L", поверхів: " << floors << endl;
    }
    wstring getAddress() const { return address; }
    int getFloors() const { return floors; }
};

class EducationBuilding : public Building
{
    wstring faculty;
    int classrooms;
public:
    EducationBuilding() : Building(), faculty(L""), classrooms(0) {}
    EducationBuilding(const wstring& a, int f, const wstring& fac, int rooms)
        : Building(a, f), faculty(fac), classrooms(rooms) {
    }
    void print() const
    {
        wcout << L"Навчальний корпус: " << address
            << L", поверхів: " << floors
            << L", факультет: " << faculty
            << L", аудиторій: " << classrooms << endl;
    }
    wstring getFaculty() const { return faculty; }
    int getClassrooms() const { return classrooms; }
};

class DigitalDevice
{
protected:
    wstring brand;
    wstring model;
public:
    DigitalDevice() : brand(L""), model(L"") {}
    DigitalDevice(const wstring& b, const wstring& m) : brand(b), model(m) {}
    virtual ~DigitalDevice() {}
    virtual void print() const
    {
        wcout << L"Цифровий пристрій: " << brand << L" " << model << endl;
    }
    wstring getBrand() const { return brand; }
    wstring getModel() const { return model; }
};

class MobilePhone : public DigitalDevice
{
    int memory;
    double price;
public:
    MobilePhone() : DigitalDevice(), memory(0), price(0) {}
    MobilePhone(const wstring& b, const wstring& m, int mem, double p)
        : DigitalDevice(b, m), memory(mem), price(p) {
    }
    void print() const
    {
        wcout << L"Мобільний телефон: " << brand << L" " << model
            << L", пам'ять: " << memory << L" ГБ"
            << L", ціна: " << price << endl;
    }
    int getMemory() const { return memory; }
    double getPrice() const { return price; }
};

template <typename T>
void findInRange(T* arr, int n, T left, T right)
{
    wcout << L"Елементи в діапазоні [" << left << L"; " << right << L"]: ";
    bool found = false;
    for (int i = 0; i < n; i++)
    {
        if (arr[i] >= left && arr[i] <= right)
        {
            wcout << arr[i] << L" ";
            found = true;
        }
    }
    if (!found)
        wcout << L"немає";
    wcout << endl;
}

template <typename T1, typename T2>
class Pair
{
    T1 first;
    T2 second;
public:
    Pair() : first(), second() {}
    Pair(T1 a, T2 b) : first(a), second(b) {}
    T1 getFirst() const { return first; }
    T2 getSecond() const { return second; }
    void setFirst(T1 a) { first = a; }
    void setSecond(T2 b) { second = b; }
    void print() const
    {
        wcout << L"(" << first << L", " << second << L")" << endl;
    }
};

wstring gExeDir;
const char* JSON_FILE = "data.json";

void initExeDir()
{
    wchar_t buf[MAX_PATH];
    DWORD len = GetModuleFileNameW(NULL, buf, MAX_PATH);
    if (len == 0 || len >= MAX_PATH)
        return;
    wstring path(buf, len);
    size_t pos = path.find_last_of(L"\\/");
    if (pos != wstring::npos)
        path = path.substr(0, pos + 1);
    gExeDir = path;
    SetCurrentDirectoryW(path.c_str());
}

bool fileExists()
{
    ifstream f(JSON_FILE, ios::binary);
    return f.good();
}

string readAll()
{
    ifstream in(JSON_FILE, ios::binary);
    if (!in.is_open())
        return "";
    return string((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
}

vector<Building*> gBuildings;
vector<DigitalDevice*> gDevices;

void freeData()
{
    for (auto* b : gBuildings)
        delete b;
    gBuildings.clear();
    for (auto* d : gDevices)
        delete d;
    gDevices.clear();
}

void createDefaultData()
{
    freeData();
    gBuildings.push_back(new Building(L"Київ, вулиця Першотравнева, 10", 5));
    gBuildings.push_back(new EducationBuilding(L"Київ, вулиця Перемоги, 37", 9, L"ФІТ", 60));
    gBuildings.push_back(new EducationBuilding(L"Київ, вулиця Лісова, 15", 4, L"ФМФ", 25));

    gDevices.push_back(new DigitalDevice(L"Samsung", L"Monitor24"));
    gDevices.push_back(new MobilePhone(L"Apple", L"iPhone 13", 128, 32000));
    gDevices.push_back(new MobilePhone(L"Xiaomi", L"Redmi Note 12", 64, 9000));
}

void saveData()
{
    ofstream out(JSON_FILE, ios::binary);
    if (!out.is_open())
    {
        wcout << L"Не вдалося зберегти дані у файл data.json поруч з exe." << endl;
        return;
    }

    out << "{\n";
    out << "  \"buildings\": [\n";
    for (size_t i = 0; i < gBuildings.size(); ++i)
    {
        auto* eb = dynamic_cast<EducationBuilding*>(gBuildings[i]);
        out << "    {";
        if (eb)
        {
            out << "\"kind\":\"education\",";
            out << "\"address\":\"" << wstringToUtf8(eb->getAddress()) << "\",";
            out << "\"floors\":" << eb->getFloors() << ",";
            out << "\"faculty\":\"" << wstringToUtf8(eb->getFaculty()) << "\",";
            out << "\"classrooms\":" << eb->getClassrooms();
        }
        else
        {
            out << "\"kind\":\"building\",";
            out << "\"address\":\"" << wstringToUtf8(gBuildings[i]->getAddress()) << "\",";
            out << "\"floors\":" << gBuildings[i]->getFloors();
        }
        out << "}";
        if (i + 1 < gBuildings.size())
            out << ",";
        out << "\n";
    }
    out << "  ],\n";

    out << "  \"devices\": [\n";
    for (size_t i = 0; i < gDevices.size(); ++i)
    {
        auto* mp = dynamic_cast<MobilePhone*>(gDevices[i]);
        out << "    {";
        if (mp)
        {
            out << "\"kind\":\"phone\",";
            out << "\"brand\":\"" << wstringToUtf8(mp->getBrand()) << "\",";
            out << "\"model\":\"" << wstringToUtf8(mp->getModel()) << "\",";
            out << "\"memory\":" << mp->getMemory() << ",";
            out << "\"price\":" << mp->getPrice();
        }
        else
        {
            out << "\"kind\":\"device\",";
            out << "\"brand\":\"" << wstringToUtf8(gDevices[i]->getBrand()) << "\",";
            out << "\"model\":\"" << wstringToUtf8(gDevices[i]->getModel()) << "\"";
        }
        out << "}";
        if (i + 1 < gDevices.size())
            out << ",";
        out << "\n";
    }
    out << "  ]\n";
    out << "}\n";
}

string getStringField(const string& obj, const string& key)
{
    string pat = "\"" + key + "\"";
    size_t pos = obj.find(pat);
    if (pos == string::npos) return "";
    pos = obj.find(':', pos);
    if (pos == string::npos) return "";
    pos = obj.find('"', pos);
    if (pos == string::npos) return "";
    size_t end = obj.find('"', pos + 1);
    if (end == string::npos) return "";
    return obj.substr(pos + 1, end - pos - 1);
}

int getIntField(const string& obj, const string& key)
{
    string pat = "\"" + key + "\"";
    size_t pos = obj.find(pat);
    if (pos == string::npos) return 0;
    pos = obj.find(':', pos);
    if (pos == string::npos) return 0;
    ++pos;
    while (pos < obj.size() && obj[pos] == ' ')
        ++pos;
    size_t end = pos;
    while (end < obj.size() && (isdigit((unsigned char)obj[end]) || obj[end] == '-'))
        ++end;
    string num = obj.substr(pos, end - pos);
    try { return stoi(num); }
    catch (...) { return 0; }
}

double getDoubleField(const string& obj, const string& key)
{
    string pat = "\"" + key + "\"";
    size_t pos = obj.find(pat);
    if (pos == string::npos) return 0.0;
    pos = obj.find(':', pos);
    if (pos == string::npos) return 0.0;
    ++pos;
    while (pos < obj.size() && obj[pos] == ' ')
        ++pos;
    size_t end = pos;
    while (end < obj.size() && (isdigit((unsigned char)obj[end]) || obj[end] == '-' || obj[end] == '.'))
        ++end;
    string num = obj.substr(pos, end - pos);
    try { return stod(num); }
    catch (...) { return 0.0; }
}

vector<string> extractObjects(const string& text, const string& arrayName)
{
    vector<string> res;
    string key = "\"" + arrayName + "\"";
    size_t pos = text.find(key);
    if (pos == string::npos) return res;
    pos = text.find('[', pos);
    if (pos == string::npos) return res;
    ++pos;

    int brace = 0;
    size_t start = string::npos;

    for (size_t i = pos; i < text.size(); ++i)
    {
        char c = text[i];
        if (c == '{')
        {
            if (brace == 0)
                start = i;
            ++brace;
        }
        else if (c == '}')
        {
            --brace;
            if (brace == 0 && start != string::npos)
            {
                res.push_back(text.substr(start, i - start + 1));
                start = string::npos;
            }
        }
        else if (c == ']' && brace == 0)
        {
            break;
        }
    }
    return res;
}

void loadData()
{
    freeData();
    string content = readAll();
    if (content.empty())
    {
        wcout << L"Файл data.json порожній або недоступний. Створюємо стандартні дані." << endl;
        createDefaultData();
        saveData();
        return;
    }

    auto bObjs = extractObjects(content, "buildings");
    auto dObjs = extractObjects(content, "devices");

    for (auto& obj : bObjs)
    {
        string kind = getStringField(obj, "kind");
        string addrUtf8 = getStringField(obj, "address");
        int floors = getIntField(obj, "floors");
        if (kind == "education")
        {
            string facUtf8 = getStringField(obj, "faculty");
            int rooms = getIntField(obj, "classrooms");
            gBuildings.push_back(new EducationBuilding(
                utf8ToWstring(addrUtf8), floors,
                utf8ToWstring(facUtf8), rooms));
        }
        else
        {
            gBuildings.push_back(new Building(utf8ToWstring(addrUtf8), floors));
        }
    }

    for (auto& obj : dObjs)
    {
        string kind = getStringField(obj, "kind");
        string brandUtf8 = getStringField(obj, "brand");
        string modelUtf8 = getStringField(obj, "model");
        if (kind == "phone")
        {
            int mem = getIntField(obj, "memory");
            double price = getDoubleField(obj, "price");
            gDevices.push_back(new MobilePhone(
                utf8ToWstring(brandUtf8),
                utf8ToWstring(modelUtf8),
                mem, price));
        }
        else
        {
            gDevices.push_back(new DigitalDevice(
                utf8ToWstring(brandUtf8),
                utf8ToWstring(modelUtf8)));
        }
    }

    if (gBuildings.empty() && gDevices.empty())
    {
        wcout << L"Не вдалося прочитати дані з JSON. Створюємо стандартні." << endl;
        createDefaultData();
        saveData();
    }
}

void demoBuildings()
{
    try
    {
        if (gBuildings.empty())
        {
            wcout << L"Список будинків порожній." << endl;
            return;
        }
        wcout << L"Ієрархія Будинок / Навчальний корпус:" << endl;
        for (size_t i = 0; i < gBuildings.size(); i++)
        {
            wcout << i + 1 << L". ";
            gBuildings[i]->print();
        }
    }
    catch (const exception& e)
    {
        wcout << L"Помилка: " << e.what() << endl;
    }
    catch (...)
    {
        wcout << L"Невідома помилка в demoBuildings." << endl;
    }
}

void demoDevices()
{
    try
    {
        if (gDevices.empty())
        {
            wcout << L"Список пристроїв порожній." << endl;
            return;
        }
        wcout << L"Ієрархія Цифровий пристрій / Мобільний телефон:" << endl;
        for (size_t i = 0; i < gDevices.size(); i++)
        {
            wcout << i + 1 << L". ";
            gDevices[i]->print();
        }
    }
    catch (const exception& e)
    {
        wcout << L"Помилка: " << e.what() << endl;
    }
    catch (...)
    {
        wcout << L"Невідома помилка в demoDevices." << endl;
    }
}

void demoFindRange()
{
    try
    {
        wcout << L"Оберіть тип масиву:" << endl;
        wcout << L"1 - int" << endl;
        wcout << L"2 - double" << endl;
        wcout << L"Ваш вибір: ";
        int type = readInt();

        if (type == 1)
        {
            wcout << L"Введіть кількість елементів: ";
            int n = readInt();
            if (n <= 0)
            {
                wcout << L"Некоректний розмір масиву." << endl;
                return;
            }
            vector<int> a(n);
            for (int i = 0; i < n; i++)
            {
                wcout << L"Елемент " << i + 1 << L": ";
                a[i] = readInt();
            }
            wcout << L"Ліва межа: ";
            int l = readInt();
            wcout << L"Права межа: ";
            int r = readInt();
            findInRange(a.data(), n, l, r);
        }
        else if (type == 2)
        {
            wcout << L"Введіть кількість елементів: ";
            int n = readInt();
            if (n <= 0)
            {
                wcout << L"Некоректний розмір масиву." << endl;
                return;
            }
            vector<double> a(n);
            for (int i = 0; i < n; i++)
            {
                wcout << L"Елемент " << i + 1 << L": ";
                a[i] = readDouble();
            }
            wcout << L"Ліва межа: ";
            double l = readDouble();
            wcout << L"Права межа: ";
            double r = readDouble();
            findInRange(a.data(), n, l, r);
        }
        else
        {
            wcout << L"Невірний вибір типу." << endl;
        }
    }
    catch (const exception& e)
    {
        wcout << L"Помилка: " << e.what() << endl;
    }
    catch (...)
    {
        wcout << L"Невідома помилка в demoFindRange." << endl;
    }
}

void demoPair()
{
    try
    {
        wcout << L"Перша пара (int, double)" << endl;
        wcout << L"Перше значення (int): ";
        int a1 = readInt();
        wcout << L"Друге значення (double): ";
        double b1 = readDouble();
        Pair<int, double> p1(a1, b1);

        wcout << L"Друга пара (double, int)" << endl;
        wcout << L"Перше значення (double): ";
        double a2 = readDouble();
        wcout << L"Друге значення (int): ";
        int b2 = readInt();
        Pair<double, int> p2(a2, b2);

        wcout << L"Пара 1: ";
        p1.print();
        wcout << L"Пара 2: ";
        p2.print();

        wcout << L"Змінимо першу пару." << endl;
        wcout << L"Нове значення (int): ";
        int na = readInt();
        wcout << L"Нове значення (double): ";
        double nb = readDouble();
        p1.setFirst(na);
        p1.setSecond(nb);
        wcout << L"Оновлена пара 1: ";
        p1.print();
    }
    catch (const exception& e)
    {
        wcout << L"Помилка: " << e.what() << endl;
    }
    catch (...)
    {
        wcout << L"Невідома помилка в demoPair." << endl;
    }
}

wstring buildAddressFromUser()
{
    wstring city;
    wstring street;
    wstring house;

    wcout << L"Місто: ";
    getline(wcin, city);

    wcout << L"Вулиця: ";
    getline(wcin, street);

    if (street.find(L"вул") == wstring::npos &&
        street.find(L"Вул") == wstring::npos &&
        street.find(L"вулиця") == wstring::npos &&
        street.find(L"Вулиця") == wstring::npos)
    {
        street = L"вулиця " + street;
    }

    wcout << L"Номер будинку: ";
    getline(wcin, house);

    wstring full = city;
    if (!city.empty())
        full += L", ";
    full += street;
    if (!house.empty())
    {
        full += L", ";
        full += house;
    }
    return full;
}

void addBuilding()
{
    wcout << L"Додавання будинку / навчального корпусу" << endl;
    wcout << L"1 - Звичайний будинок" << endl;
    wcout << L"2 - Навчальний корпус" << endl;
    wcout << L"Ваш вибір: ";
    int type = readInt();
    wcin.ignore(numeric_limits<streamsize>::max(), L'\n');

    if (type == 1)
    {
        wstring address = buildAddressFromUser();
        wcout << L"Кількість поверхів: ";
        int floors = readInt();
        gBuildings.push_back(new Building(address, floors));
        saveData();
        wcout << L"Будинок додано." << endl;
    }
    else if (type == 2)
    {
        wstring address = buildAddressFromUser();
        wcout << L"Кількість поверхів: ";
        int floors = readInt();
        wcin.ignore(numeric_limits<streamsize>::max(), L'\n');
        wstring faculty;
        wcout << L"Факультет: ";
        getline(wcin, faculty);
        wcout << L"Кількість аудиторій: ";
        int classrooms = readInt();
        gBuildings.push_back(new EducationBuilding(address, floors, faculty, classrooms));
        saveData();
        wcout << L"Навчальний корпус додано." << endl;
    }
    else
    {
        wcout << L"Невірний вибір." << endl;
        return;
    }

    wcout << L"\nПоточний список будинків:" << endl;
    demoBuildings();
}

void addDevice()
{
    wcout << L"Додавання пристрою / мобільного телефону" << endl;
    wcout << L"1 - Звичайний цифровий пристрій" << endl;
    wcout << L"2 - Мобільний телефон" << endl;
    wcout << L"Ваш вибір: ";
    int type = readInt();
    wcin.ignore(numeric_limits<streamsize>::max(), L'\n');

    if (type == 1)
    {
        wstring brand, model;
        wcout << L"Бренд: ";
        getline(wcin, brand);
        wcout << L"Модель: ";
        getline(wcin, model);
        gDevices.push_back(new DigitalDevice(brand, model));
        saveData();
        wcout << L"Пристрій додано." << endl;
    }
    else if (type == 2)
    {
        wstring brand, model;
        wcout << L"Бренд: ";
        getline(wcin, brand);
        wcout << L"Модель: ";
        getline(wcin, model);
        wcout << L"Пам'ять (ГБ): ";
        int memory = readInt();
        wcout << L"Ціна: ";
        double price = readDouble();
        gDevices.push_back(new MobilePhone(brand, model, memory, price));
        saveData();
        wcout << L"Телефон додано." << endl;
    }
    else
    {
        wcout << L"Невірний вибір." << endl;
        return;
    }

    wcout << L"\nПоточний список пристроїв:" << endl;
    demoDevices();
}

void showMenu()
{
    wcout << L"===== МЕНЮ =====" << endl;
    wcout << L"1 - Додати будинок / навчальний корпус" << endl;
    wcout << L"2 - Переглянути будинок / навчальний корпус" << endl;
    wcout << L"3 - Додати пристрій / мобільний телефон" << endl;
    wcout << L"4 - Переглянути цифровий пристрій / мобільний телефон" << endl;
    wcout << L"5 - Шаблонна функція пошуку в діапазоні" << endl;
    wcout << L"6 - Шаблонний клас Pair" << endl;
    wcout << L"0 - Вихід" << endl;
    wcout << L"Ваш вибір: ";
}

int main()
{
    _setmode(_fileno(stdout), _O_U16TEXT);
    _setmode(_fileno(stdin), _O_U16TEXT);

    initExeDir();

    try
    {
        if (!fileExists())
        {
            wcout << L"Файл data.json не знайдено поруч з програмою. Буде створено файл з початковими даними." << endl;
            createDefaultData();
            saveData();
        }
        else
        {
            loadData();
        }

        int choice;
        while (true)
        {
            clearScreen();
            showMenu();
            choice = readInt();
            if (choice == 0)
                break;

            clearScreen();
            switch (choice)
            {
            case 1:
                addBuilding();
                break;
            case 2:
                demoBuildings();
                break;
            case 3:
                addDevice();
                break;
            case 4:
                demoDevices();
                break;
            case 5:
                demoFindRange();
                break;
            case 6:
                demoPair();
                break;
            default:
                wcout << L"Невірний пункт меню." << endl;
                break;
            }

            wcout << endl << L"Натисніть Enter для повернення в меню...";
            wcin.ignore(numeric_limits<streamsize>::max(), L'\n');
            wcin.get();
        }

        clearScreen();
        wcout << L"Програма завершена." << endl;
    }
    catch (const exception& e)
    {
        wcout << L"Критична помилка: " << e.what() << endl;
    }
    catch (...)
    {
        wcout << L"Невідома критична помилка." << endl;
    }

    freeData();
    return 0;
}