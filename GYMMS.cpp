#include <windows.h>
#include <string>
#include <fstream>
#include <cstdio>
#include <vector>

// Unique IDs for our UI elements
#define ID_NAME_IN 101
#define ID_AGE_IN 102
#define ID_HEIGHT_IN 103
#define ID_WEIGHT_IN 104
#define ID_GENDER_M 105
#define ID_GENDER_F 106
#define ID_DAYS_IN 107
#define ID_BTN_GENERATE 108
#define ID_BTN_VIEW_DATA 109

// C Structure for Data Storage
struct Member {
    char name[50];
    int age;
    float height;
    float weight;
    int days;
    char gender;
};

//UI elements
HWND hName, hAge, hHeight, hWeight, hDays, hMale, hFemale, hOutput;

// Core Logic
void GenerateFitnessPlan() {
    Member m;
    char buffer[256], outBuffer[2048];

    // 1 GET DATA FROM GUI
    GetWindowTextA(hName, m.name, 50);
    GetWindowTextA(hAge, buffer, 10); m.age = atoi(buffer);
    GetWindowTextA(hHeight, buffer, 10); m.height = atof(buffer);
    GetWindowTextA(hWeight, buffer, 10); m.weight = atof(buffer);
    GetWindowTextA(hDays, buffer, 10); m.days = atoi(buffer);
    m.gender = (IsDlgButtonChecked(GetParent(hName), ID_GENDER_M)) ? 'M' : 'F';

    // 2 ERROR HANDLING
    if (strlen(m.name) < 2 || m.days < 1 || m.days > 7 || m.weight <= 0) {
        MessageBoxA(NULL, "Please fill all details correctly!\nDays must be 1-7.", "Error", MB_ICONERROR);
        return;
    }

    // 3 BMI & CALORIE CALCULATIONS
    float bmi = m.weight / ((m.height / 100.0) * (m.height / 100.0));
    float bmr = (10 * m.weight) + (6.25 * m.height) - (5 * m.age) + (m.gender == 'M' ? 5 : -161);
    float water = m.weight * 0.033;
    std::string category = (m.days <= 2) ? "BEGINNER" : (m.days <= 4) ? "INTERMEDIATE" : "ADVANCED";

    // 4 WORKOUT LOGIC (Your exact requirements)
    std::string plan;
    if (m.days == 1) plan = "1 Day: Full Body + Cardio";
    else if (m.days == 2) plan = "Day 1: Upper Body + Cardio\r\nDay 2: Lower Body + Abs";
    else if (m.days == 3) plan = "Day 1: Push + Cardio\r\nDay 2: Pull + Abs\r\nDay 3: Legs + Cardio/Abs";
    else if (m.days == 4) plan = "Day 1: Chest\r\nDay 2: Back\r\nDay 3: Legs\r\nDay 4: Arms + Cardio/Abs";
    else if (m.days == 5) plan = "D1: Push | D2: HIIT/Abs | D3: Pull | D4: HIIT/Abs | D5: Legs";
    else if (m.days == 6) plan = "D1/4: Push | D2/5: Pull | D3/6: Legs\r\n(Alt. Days Cardio/Abs)";
    else if (m.days == 7) plan = "D1-3: PPL | D4: HIIT | D5-7: PPL";

    // 5 FILE STORAGE (C++ Concept)
    std::ofstream file("fitness_members.dat", std::ios::binary | std::ios::app);
    file.write((char*)&m, sizeof(Member));
    file.close();

    // 6 OUTPUT 
    sprintf(outBuffer, "--- STATUS: %s ---\r\nBMI: %.2f\r\nCalories: %.0f kcal\r\nWater: %.1f Liters\r\n\r\nSCHEDULE:\r\n%s", 
            category.c_str(), bmi, bmr, water, plan.c_str());
    SetWindowTextA(hOutput, outBuffer);
}

// Window Event Handler
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_CREATE:
            // Creating labels and inputs
            CreateWindowA("static", "Name:", WS_VISIBLE | WS_CHILD, 20, 20, 80, 20, hwnd, NULL, NULL, NULL);
            hName = CreateWindowA("edit", "", WS_VISIBLE | WS_CHILD | WS_BORDER, 100, 20, 160, 20, hwnd, (HMENU)ID_NAME_IN, NULL, NULL);

            CreateWindowA("static", "Age:", WS_VISIBLE | WS_CHILD, 20, 50, 80, 20, hwnd, NULL, NULL, NULL);
            hAge = CreateWindowA("edit", "20", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER, 100, 50, 40, 20, hwnd, (HMENU)ID_AGE_IN, NULL, NULL);

            CreateWindowA("static", "Height(cm):", WS_VISIBLE | WS_CHILD, 20, 80, 80, 20, hwnd, NULL, NULL, NULL);
            hHeight = CreateWindowA("edit", "170", WS_VISIBLE | WS_CHILD | WS_BORDER, 100, 80, 60, 20, hwnd, (HMENU)ID_HEIGHT_IN, NULL, NULL);

            CreateWindowA("static", "Weight(kg):", WS_VISIBLE | WS_CHILD, 20, 110, 80, 20, hwnd, NULL, NULL, NULL);
            hWeight = CreateWindowA("edit", "70", WS_VISIBLE | WS_CHILD | WS_BORDER, 100, 110, 60, 20, hwnd, (HMENU)ID_WEIGHT_IN, NULL, NULL);

            CreateWindowA("static", "Days/Wk:", WS_VISIBLE | WS_CHILD, 20, 140, 80, 20, hwnd, NULL, NULL, NULL);
            hDays = CreateWindowA("edit", "3", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER, 100, 140, 40, 20, hwnd, (HMENU)ID_DAYS_IN, NULL, NULL);

            hMale = CreateWindowA("button", "Male", WS_VISIBLE | WS_CHILD | BS_AUTORADIOBUTTON, 100, 170, 60, 20, hwnd, (HMENU)ID_GENDER_M, NULL, NULL);
            hFemale = CreateWindowA("button", "Female", WS_VISIBLE | WS_CHILD | BS_AUTORADIOBUTTON, 170, 170, 70, 20, hwnd, (HMENU)ID_GENDER_F, NULL, NULL);
            CheckDlgButton(hwnd, ID_GENDER_M, BST_CHECKED);

            CreateWindowA("button", "GENERATE PLAN", WS_VISIBLE | WS_CHILD, 20, 210, 240, 40, hwnd, (HMENU)ID_BTN_GENERATE, NULL, NULL);
            
            hOutput = CreateWindowA("edit", "Enter details and click Generate...", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_MULTILINE | ES_READONLY, 20, 260, 240, 150, hwnd, NULL, NULL, NULL);
            break;

        case WM_COMMAND:
            if (LOWORD(wParam) == ID_BTN_GENERATE) GenerateFitnessPlan();
            break;

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

// Entry Point
int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrev, LPSTR lpCmd, int nShow) {
    const char CLASS_NAME[] = "GymAppClass";
    WNDCLASSA wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInst;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);

    RegisterClassA(&wc);
    HWND hwnd = CreateWindowExA(0, CLASS_NAME, "Gym Management & Fitness v3.0", WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_VISIBLE, 
                               CW_USEDEFAULT, CW_USEDEFAULT, 300, 480, NULL, NULL, hInst, NULL);

    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}