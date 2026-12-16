#include <windows.h>
#include <string>
#include <sstream>

using namespace std;

enum {
    ID_BTN_TASK1 = 101,
    ID_BTN_TASK2 = 102,
    ID_BTN_TASK3 = 103,
    ID_BTN_TASK4 = 104,
    ID_EDIT_OUT = 105
};


wstring u8(const string& str) {
    if (str.empty()) return L"";
    int size = MultiByteToWideChar(CP_UTF8, 0, str.c_str(), (int)str.size(), nullptr, 0);
    wstring res(size, 0);
    MultiByteToWideChar(CP_UTF8, 0, str.c_str(), (int)str.size(), &res[0], size);
    return res;
}


class Building {
protected:
    string address;
    int floors;

public:
    Building(const string& addr, int fl) : address(addr), floors(fl) {}
    virtual ~Building() = default;

    virtual string getInfo() const {
        return "Будинок | Адреса: " + address + ", поверхів: " + to_string(floors);
    }
};

class AcademicBuilding : public Building {
private:
    string faculty;
    int classrooms;

public:
    AcademicBuilding(const string& addr, int fl, const string& fac, int rooms)
        : Building(addr, fl), faculty(fac), classrooms(rooms) {
    }

    string getInfo() const override {
        return "Навчальний корпус | Адреса: " + address +
            ", поверхів: " + to_string(floors) +
            ", факультет: " + faculty +
            ", аудиторій: " + to_string(classrooms);
    }
};

wstring runTask1() {
    ostringstream out;
    out << "=== Завдання 1: Ієрархія класів «Будинок» — «Навчальний корпус» ===\r\n\r\n";

    const int SIZE = 3;
    Building* buildings[SIZE];

    buildings[0] = new Building("вул. Хрещатик, 10", 5);
    buildings[1] = new AcademicBuilding("просп. Перемоги, 37", 4, "ІПЗ та кібербезпеки", 42);
    buildings[2] = new AcademicBuilding("вул. Володимирська, 60", 3, "Фізико-математичний", 28);

    for (int i = 0; i < SIZE; ++i) {
        out << "[" << (i + 1) << "] " << buildings[i]->getInfo() << "\r\n";
    }

    for (int i = 0; i < SIZE; ++i) {
        delete buildings[i];
    }

    return u8(out.str());
}


class DigitalDevice {
protected:
    string brand;
    int batteryCapacity;

public:
    DigitalDevice(const string& br, int battery)
        : brand(br), batteryCapacity(battery) {
    }
    virtual ~DigitalDevice() = default;

    virtual string getInfo() const {
        return "Цифровий пристрій | Бренд: " + brand +
            ", батарея: " + to_string(batteryCapacity) + " мА·год";
    }
};

class MobilePhone : public DigitalDevice {
private:
    string model;
    double screenSize;

public:
    MobilePhone(const string& br, int battery, const string& mod, double screen)
        : DigitalDevice(br, battery), model(mod), screenSize(screen) {
    }

    string getInfo() const override {
        ostringstream ss;
        ss << "Мобільний телефон | Бренд: " << brand
            << ", модель: " << model
            << ", екран: " << screenSize << "\""
            << ", батарея: " << batteryCapacity << " мА·год";
        return ss.str();
    }
};

wstring runTask2() {
    ostringstream out;
    out << "=== Завдання 2: Ієрархія класів «Цифровий пристрій» — «Мобільний телефон» ===\r\n\r\n";

    const int SIZE = 3;
    DigitalDevice* devices[SIZE];

    devices[0] = new DigitalDevice("Sony", 2500);
    devices[1] = new MobilePhone("Apple", 3561, "iPhone 15 Pro", 6.1);
    devices[2] = new MobilePhone("Samsung", 5000, "Galaxy S24 Ultra", 6.8);

    for (int i = 0; i < SIZE; ++i) {
        out << "[" << (i + 1) << "] " << devices[i]->getInfo() << "\r\n";
    }

    for (int i = 0; i < SIZE; ++i) {
        delete devices[i];
    }

    return u8(out.str());
}


template <typename T>
string findInRange(const T arr[], int size, T minVal, T maxVal) {
    ostringstream ss;
    ss << "Діапазон [" << minVal << "; " << maxVal << "] -> знайдено: ";
    bool found = false;

    for (int i = 0; i < size; ++i) {
        if (arr[i] >= minVal && arr[i] <= maxVal) {
            ss << arr[i] << "  ";
            found = true;
        }
    }

    if (!found) {
        ss << "елементів немає";
    }
    return ss.str();
}

wstring runTask3() {
    ostringstream out;
    out << "=== Завдання 3: Шаблонна функція пошуку елементів у діапазоні ===\r\n\r\n";

    int intArr[] = { 3, 12, 7, 25, 18, 9, 40 };
    int intSize = sizeof(intArr) / sizeof(intArr[0]);
    out << "Вихідний масив int: { 3, 12, 7, 25, 18, 9, 40 }\r\n";
    out << findInRange(intArr, intSize, 8, 20) << "\r\n\r\n";

    double doubleArr[] = { 1.5, 4.2, 6.8, 9.1, 3.7, 11.4 };
    int doubleSize = sizeof(doubleArr) / sizeof(doubleArr[0]);
    out << "Вихідний масив double: { 1.5, 4.2, 6.8, 9.1, 3.7, 11.4 }\r\n";
    out << findInRange(doubleArr, doubleSize, 3.5, 7.0) << "\r\n";

    return u8(out.str());
}


template <typename T1, typename T2>
class NumberPair {
private:
    T1 first;
    T2 second;

public:
    NumberPair(T1 f, T2 s) : first(f), second(s) {}

    T1 getFirst() const { return first; }
    T2 getSecond() const { return second; }

    void setFirst(T1 f) { first = f; }
    void setSecond(T2 s) { second = s; }

    string toString() const {
        ostringstream ss;
        ss << "(" << first << ", " << second << ")";
        return ss.str();
    }
};

wstring runTask4() {
    ostringstream out;
    out << "=== Завдання 4: Шаблон класу для пари чисел різних типів ===\r\n\r\n";

    NumberPair<int, double> pair1(10, 3.14);
    out << "Пара 1 <int, double>: " << pair1.toString() << "\r\n";

    NumberPair<long, float> pair2(100500L, 2.5f);
    out << "Пара 2 <long, float>: " << pair2.toString() << "\r\n\r\n";

    pair1.setFirst(42);
    out << "Після зміни першого елемента Пари 1: " << pair1.toString() << "\r\n";

    return u8(out.str());
}

// =========================================================
// Оконная процедура Win32 GUI
// =========================================================
HWND hEditOutput = nullptr;
HFONT hAppFont = nullptr;

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_CREATE: {
        hAppFont = CreateFontW(
            -16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI"
        );

        const string btnTitles[4] = {
            "1. Будинок / Корпус",
            "2. Пристрій / Телефон",
            "3. Пошук у діапазоні",
            "4. Пара чисел"
        };

        for (int i = 0; i < 4; ++i) {
            wstring title = u8(btnTitles[i]);
            HWND hBtn = CreateWindowExW(
                0, L"BUTTON", title.c_str(),
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                20 + i * 185, 20, 175, 38,
                hwnd, (HMENU)(INT_PTR)(ID_BTN_TASK1 + i), nullptr, nullptr
            );
            SendMessageW(hBtn, WM_SETFONT, (WPARAM)hAppFont, TRUE);
        }

        hEditOutput = CreateWindowExW(
            WS_EX_CLIENTEDGE, L"EDIT", L"",
            WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_READONLY,
            20, 75, 730, 260,
            hwnd, (HMENU)ID_EDIT_OUT, nullptr, nullptr
        );
        SendMessageW(hEditOutput, WM_SETFONT, (WPARAM)hAppFont, TRUE);

        SetWindowTextW(hEditOutput, runTask1().c_str());
        return 0;
    }

    case WM_COMMAND: {
        int id = LOWORD(wParam);
        if (id == ID_BTN_TASK1) {
            SetWindowTextW(hEditOutput, runTask1().c_str());
        }
        else if (id == ID_BTN_TASK2) {
            SetWindowTextW(hEditOutput, runTask2().c_str());
        }
        else if (id == ID_BTN_TASK3) {
            SetWindowTextW(hEditOutput, runTask3().c_str());
        }
        else if (id == ID_BTN_TASK4) {
            SetWindowTextW(hEditOutput, runTask4().c_str());
        }
        return 0;
    }

    case WM_DESTROY:
        if (hAppFont) DeleteObject(hAppFont);
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(hwnd, uMsg, wParam, lParam);
}

int main() {
    FreeConsole();

    HINSTANCE hInstance = GetModuleHandleW(nullptr);
    const wchar_t CLASS_NAME[] = L"Tema15WindowClass";

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    RegisterClassExW(&wc);

    wstring winTitle = u8("Тема 15 — Питання для самостійного опрацювання");
    HWND hwnd = CreateWindowExW(
        0, CLASS_NAME, winTitle.c_str(),
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 786, 395,
        nullptr, nullptr, hInstance, nullptr
    );

    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);

    MSG msg = {};
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return 0;
}