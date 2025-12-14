#include <windows.h>
#include "GUI.h" 
#include <string>
#include <iomanip>
#include <sstream>

std::string _sharedInputBuffer;
bool _inputDone = false;

#define ID_POPUP_EDIT 2001
#define ID_POPUP_BTN  2002

LRESULT CALLBACK PopupProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch(msg) {
        case WM_CREATE:
            CreateWindow("EDIT", "", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL, 
                         20, 40, 240, 25, hwnd, (HMENU)ID_POPUP_EDIT, NULL, NULL);
            CreateWindow("BUTTON", "OK", WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON, 
                         90, 80, 100, 30, hwnd, (HMENU)ID_POPUP_BTN, NULL, NULL);
            SetFocus(GetDlgItem(hwnd, ID_POPUP_EDIT)); 
            break;
        case WM_COMMAND:
            if (LOWORD(wParam) == ID_POPUP_BTN) {
                char buffer[256];
                GetDlgItemText(hwnd, ID_POPUP_EDIT, buffer, 256);
                _sharedInputBuffer = buffer; 
                _inputDone = true;           
                DestroyWindow(hwnd);         
            }
            break;
        case WM_CLOSE:
            _inputDone = true; 
            DestroyWindow(hwnd);
            break;
        default: 
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

std::string GuiCin(const char* title) {
    static bool registered = false;
    if (!registered) {
        WNDCLASS wc = {0};
        wc.lpfnWndProc = PopupProc;
        wc.lpszClassName = "PopupInputClass";
        wc.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        RegisterClass(&wc);
        registered = true;
    }
    _inputDone = false;
    _sharedInputBuffer = "";
    HWND hPopup = CreateWindow("PopupInputClass", title, 
                 WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_VISIBLE,
                 400, 300, 300, 180, NULL, NULL, NULL, NULL);
    MSG msg;
    while (!_inputDone && GetMessage(&msg, NULL, 0, 0)) {
        if (!IsDialogMessage(hPopup, &msg)) { 
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }
    return _sharedInputBuffer;
}

void GuiCout(std::string msg) {
    MessageBox(NULL, msg.c_str(), "Notification", MB_OK | MB_ICONINFORMATION);
}

std::string _loginIDBuffer;
std::string _loginPassBuffer;
bool _loginSubmit = false;

#define ID_LOGIN_USER_EDIT 3001
#define ID_LOGIN_PASS_EDIT 3002
#define ID_LOGIN_OK_BTN    3003
#define ID_LOGIN_EXIT_BTN  3004

LRESULT CALLBACK LoginWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch(msg) {
        case WM_CREATE:
            CreateWindow("STATIC", "Personal ID:", WS_CHILD | WS_VISIBLE, 
                         30, 20, 100, 20, hwnd, NULL, NULL, NULL);
            CreateWindow("EDIT", "", WS_CHILD | WS_VISIBLE | WS_BORDER | WS_TABSTOP, 
                         30, 45, 220, 25, hwnd, (HMENU)ID_LOGIN_USER_EDIT, NULL, NULL);

            CreateWindow("STATIC", "Password:", WS_CHILD | WS_VISIBLE, 
                         30, 80, 100, 20, hwnd, NULL, NULL, NULL);
            CreateWindow("EDIT", "", WS_CHILD | WS_VISIBLE | WS_BORDER | WS_TABSTOP | ES_PASSWORD, 
                         30, 105, 220, 25, hwnd, (HMENU)ID_LOGIN_PASS_EDIT, NULL, NULL);

            CreateWindow("BUTTON", "LOGIN", WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON | WS_TABSTOP, 
                         30, 150, 100, 35, hwnd, (HMENU)ID_LOGIN_OK_BTN, NULL, NULL);
            CreateWindow("BUTTON", "EXIT", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON | WS_TABSTOP, 
                         150, 150, 100, 35, hwnd, (HMENU)ID_LOGIN_EXIT_BTN, NULL, NULL);
            
            SetFocus(GetDlgItem(hwnd, ID_LOGIN_USER_EDIT));
            break;

        case WM_COMMAND:
            if (LOWORD(wParam) == ID_LOGIN_OK_BTN) {
                char uBuf[100], pBuf[100];
                GetDlgItemText(hwnd, ID_LOGIN_USER_EDIT, uBuf, 100);
                GetDlgItemText(hwnd, ID_LOGIN_PASS_EDIT, pBuf, 100);
                _loginIDBuffer = uBuf;
                _loginPassBuffer = pBuf;
                _loginSubmit = true;
                DestroyWindow(hwnd);
            }
            else if (LOWORD(wParam) == ID_LOGIN_EXIT_BTN) {
                _loginSubmit = false;
                DestroyWindow(hwnd);
            }
            break;
        case WM_CLOSE:
            _loginSubmit = false;
            DestroyWindow(hwnd);
            break;
        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

bool GuiShowLogin(std::string& outID, std::string& outPass) {
    static bool reg = false;
    if (!reg) {
        WNDCLASS wc = {0};
        wc.lpfnWndProc = LoginWndProc;
        wc.lpszClassName = "LoginWindowClass";
        wc.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        RegisterClass(&wc);
        reg = true;
    }

    _loginSubmit = false;
    _loginIDBuffer = "";
    _loginPassBuffer = "";

    HWND hwnd = CreateWindow("LoginWindowClass", "System Login",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_VISIBLE,
        450, 250, 300, 250, NULL, NULL, NULL, NULL);

    MSG msg;
    while (!_loginSubmit && GetMessage(&msg, NULL, 0, 0)) {
        if (!IsDialogMessage(hwnd, &msg)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        if (!IsWindow(hwnd)) break;
    }

    if (_loginSubmit) {
        outID = _loginIDBuffer;
        outPass = _loginPassBuffer;
        return true;
    }
    return false;
}

// --- CHART 1: POPULATION PYRAMID ---

static const MyVector<int>* _pMaleGroup = nullptr;
static const MyVector<int>* _pFemaleGroup = nullptr;
static int _chartTotalPop = 0;

const char* _ageLabels[] = {
    "0-4", "5-9", "10-14", "15-19", "20-24", "25-29",
    "30-34", "35-39", "40-44", "45-49", "50-54", "55-59",
    "60-64", "65-69", "70-74", "75-79", "80-84", "85+"
};

LRESULT CALLBACK ChartWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            RECT rcClient;
            GetClientRect(hwnd, &rcClient);
            int width = rcClient.right;
            int height = rcClient.bottom;

            HBRUSH hBgBrush = CreateSolidBrush(RGB(255, 255, 255));
            FillRect(hdc, &rcClient, hBgBrush);
            DeleteObject(hBgBrush);

            HBRUSH hMaleBrush = CreateSolidBrush(RGB(247, 174, 211));
            HBRUSH hFemaleBrush = CreateSolidBrush(RGB(174, 211, 138));
            SetBkMode(hdc, TRANSPARENT);

            int centerX = width / 2;
            int marginY = 50;
            int chartHeight = height - 2 * marginY;
            int barHeight = chartHeight / 18;
            
            int maxPercent = 10;
            double pixelsPerPercent = (double)(centerX - 50) / maxPercent;

            // FIX: Xoa TA_VCENTER
            SetTextAlign(hdc, TA_CENTER);
            TextOut(hdc, centerX / 2, marginY - 30, "MALE", 4);
            TextOut(hdc, centerX + centerX / 2, marginY - 30, "FEMALE", 6);
            TextOut(hdc, centerX, marginY - 30, "(Age)", 5);

            MoveToEx(hdc, centerX, marginY, NULL);
            LineTo(hdc, centerX, height - marginY);
            MoveToEx(hdc, 50, height - marginY, NULL);
            LineTo(hdc, width - 50, height - marginY);

            for (int p = 0; p <= maxPercent; ++p) {
                int xOffset = (int)(p * pixelsPerPercent);
                MoveToEx(hdc, centerX - xOffset, height - marginY, NULL);
                LineTo(hdc, centerX - xOffset, height - marginY + 5);
                std::string s = std::to_string(p);
                TextOut(hdc, centerX - xOffset, height - marginY + 8, s.c_str(), s.length());
                if (p > 0) {
                    MoveToEx(hdc, centerX + xOffset, height - marginY, NULL);
                    LineTo(hdc, centerX + xOffset, height - marginY + 5);
                    TextOut(hdc, centerX + xOffset, height - marginY + 8, s.c_str(), s.length());
                }
            }
            TextOut(hdc, centerX, height - marginY + 25, "(%)", 3);

            if (_pMaleGroup && _pFemaleGroup && _chartTotalPop > 0) {
                for (int i = 0; i < 18; ++i) {
                    int yBottom = height - marginY - (i * barHeight);
                    int yTop = yBottom - barHeight + 2;

                    double mRate = (double)(*_pMaleGroup)[i] / _chartTotalPop * 100.0;
                    int mLen = (int)(mRate * pixelsPerPercent);
                    RECT rcMale = { centerX - mLen, yTop, centerX - 1, yBottom };
                    FillRect(hdc, &rcMale, hMaleBrush);

                    double fRate = (double)(*_pFemaleGroup)[i] / _chartTotalPop * 100.0;
                    int fLen = (int)(fRate * pixelsPerPercent);
                    RECT rcFemale = { centerX + 1, yTop, centerX + fLen, yBottom };
                    FillRect(hdc, &rcFemale, hFemaleBrush);

                    // FIX: Xoa TA_VCENTER
                    SetTextAlign(hdc, TA_CENTER);
                    TextOut(hdc, centerX, yTop + barHeight / 4, _ageLabels[i], strlen(_ageLabels[i]));
                }
            }
            DeleteObject(hMaleBrush);
            DeleteObject(hFemaleBrush);
            EndPaint(hwnd, &ps);
        }
        break;
    case WM_KEYUP:
        if (wParam == VK_ESCAPE) DestroyWindow(hwnd);
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

void GuiShowPopulationPyramid(const MyVector<int>& maleGroup, const MyVector<int>& femaleGroup, int totalPop) {
    _pMaleGroup = &maleGroup;
    _pFemaleGroup = &femaleGroup;
    _chartTotalPop = totalPop;

    static bool chartRegistered = false;
    if (!chartRegistered) {
        WNDCLASS wc = { 0 };
        wc.lpfnWndProc = ChartWndProc;
        wc.lpszClassName = "ChartWindowCLass";
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        RegisterClass(&wc);
        chartRegistered = true;
    }
    HWND hwnd = CreateWindow("ChartWindowCLass", "Population Pyramid Chart",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_VISIBLE,
        100, 100, 800, 650, NULL, NULL, NULL, NULL);

    MSG msg;
    BOOL bRet;
    while ((bRet = GetMessage(&msg, NULL, 0, 0)) != 0) {
        if (bRet == -1) break;
        else {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }
    _pMaleGroup = nullptr;
    _pFemaleGroup = nullptr;
}

// --- CHART 2: MARRIAGE RATE ---

static const MyVector<double>* _pMaleRates = nullptr;
static const MyVector<double>* _pFemaleRates = nullptr;

const char* _marriageAgeLabels[] = {
    "15-19", "20-24", "25-29", "30-34", "35-39", 
    "40-44", "45-49", "50-54", "55-59", "60-64", 
    "65-69", "70-74", "75-79", "80-84", "85+"
};

LRESULT CALLBACK MarriageWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            RECT rcClient;
            GetClientRect(hwnd, &rcClient);
            int width = rcClient.right;
            int height = rcClient.bottom;

            HBRUSH hBgBrush = CreateSolidBrush(RGB(255, 255, 255));
            FillRect(hdc, &rcClient, hBgBrush);
            DeleteObject(hBgBrush);
            SetBkMode(hdc, TRANSPARENT);

            int marginLeft = 60;
            int marginBottom = 50;
            int marginTop = 60; 
            int marginRight = 20;
            int chartWidth = width - marginLeft - marginRight;
            int chartHeight = height - marginTop - marginBottom;

            HBRUSH hMaleBrush = CreateSolidBrush(RGB(220, 53, 69));
            HBRUSH hFemaleBrush = CreateSolidBrush(RGB(13, 110, 253));
            
            SetTextAlign(hdc, TA_CENTER);
            TextOut(hdc, width / 2, 10, "MARRIAGE RATE DISTRIBUTION (%)", 30);

            RECT rcLegM = { width - 200, 35, width - 180, 50 };
            FillRect(hdc, &rcLegM, hMaleBrush);
            TextOut(hdc, width - 150, 35, "Male", 4);

            RECT rcLegF = { width - 100, 35, width - 80, 50 };
            FillRect(hdc, &rcLegF, hFemaleBrush);
            TextOut(hdc, width - 50, 35, "Female", 6);

            MoveToEx(hdc, marginLeft, marginTop, NULL);
            LineTo(hdc, marginLeft, height - marginBottom);
            LineTo(hdc, width - marginRight, height - marginBottom);

            SetTextAlign(hdc, TA_RIGHT); 
            for (int p = 0; p <= 100; p += 10) {
                int y = height - marginBottom - (int)((double)p / 100.0 * chartHeight);
                MoveToEx(hdc, marginLeft, y, NULL);
                LineTo(hdc, marginLeft - 5, y);
                std::string s = std::to_string(p);
                TextOut(hdc, marginLeft - 8, y - 6, s.c_str(), s.length());
            }

            if (_pMaleRates && _pFemaleRates) {
                int numGroups = 15;
                double groupWidth = (double)chartWidth / numGroups;
                int barWidth = (int)(groupWidth * 0.35); 
                
                SetTextAlign(hdc, TA_CENTER); 
                for (int i = 0; i < numGroups; ++i) {
                    int groupX = marginLeft + (int)(i * groupWidth);
                    int centerX = groupX + (int)(groupWidth / 2);

                    TextOut(hdc, centerX, height - marginBottom + 5, _marriageAgeLabels[i], strlen(_marriageAgeLabels[i]));

                    double mVal = (*_pMaleRates)[i];
                    int mH = (int)((mVal / 100.0) * chartHeight);
                    RECT rcMale = { centerX - barWidth, height - marginBottom - 1 - mH, centerX, height - marginBottom - 1 };
                    FillRect(hdc, &rcMale, hMaleBrush);

                    double fVal = (*_pFemaleRates)[i];
                    int fH = (int)((fVal / 100.0) * chartHeight);
                    RECT rcFemale = { centerX, height - marginBottom - 1 - fH, centerX + barWidth, height - marginBottom - 1 };
                    FillRect(hdc, &rcFemale, hFemaleBrush);
                }
            }
            DeleteObject(hMaleBrush);
            DeleteObject(hFemaleBrush);
            EndPaint(hwnd, &ps);
        }
        break;
    case WM_KEYUP:
        if (wParam == VK_ESCAPE) DestroyWindow(hwnd);
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

void GuiShowMarriageChart(const MyVector<double>& maleRates, const MyVector<double>& femaleRates) {
    _pMaleRates = &maleRates;
    _pFemaleRates = &femaleRates;
    static bool classRegistered = false;
    if (!classRegistered) {
        WNDCLASS wc = { 0 };
        wc.lpfnWndProc = MarriageWndProc;
        wc.lpszClassName = "MarriageChartClass";
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
        RegisterClass(&wc);
        classRegistered = true;
    }
    HWND hwnd = CreateWindow("MarriageChartClass", "Marriage Rate Statistics",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_VISIBLE,
        150, 150, 900, 700, NULL, NULL, NULL, NULL);
    MSG msg;
    BOOL bRet;
    while ((bRet = GetMessage(&msg, NULL, 0, 0)) != 0) {
        if (bRet != -1) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }
    _pMaleRates = nullptr;
    _pFemaleRates = nullptr;
}

// --- CHART 3: AVERAGE INCOME ---

static const MyVector<double>* _pAvgIncomes = nullptr;
static double _chartMaxIncome = 0.0;

const char* _incomeAgeLabels[] = {
    "15-19", "20-24", "25-29", "30-34", "35-39", 
    "40-44", "45-49", "50-54", "55-59", "60-64", "65+"
};

LRESULT CALLBACK IncomeWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            RECT rcClient;
            GetClientRect(hwnd, &rcClient);
            int width = rcClient.right;
            int height = rcClient.bottom;

            HBRUSH hBgBrush = CreateSolidBrush(RGB(255, 255, 255));
            FillRect(hdc, &rcClient, hBgBrush);
            DeleteObject(hBgBrush);
            SetBkMode(hdc, TRANSPARENT);

            HBRUSH hBarBrush = CreateSolidBrush(RGB(23, 162, 184)); 

            int marginLeft = 80;
            int marginRight = 50; 
            int marginTop = 60;
            int marginBottom = 50;
            int chartWidth = width - marginLeft - marginRight;
            int chartHeight = height - marginTop - marginBottom;
            
            SetTextAlign(hdc, TA_CENTER);
            TextOut(hdc, width / 2, 10, "AVERAGE INCOME BY AGE (USD/MONTH)", 33);
            
            MoveToEx(hdc, marginLeft, marginTop, NULL);
            LineTo(hdc, marginLeft, height - marginBottom);
            LineTo(hdc, width - marginRight, height - marginBottom);

            SetTextAlign(hdc, TA_CENTER);
            for (int i = 0; i <= 5; ++i) {
                double val = _chartMaxIncome * i / 5.0;
                int x = marginLeft + (int)((val / _chartMaxIncome) * chartWidth);
                
                MoveToEx(hdc, x, height - marginBottom, NULL);
                LineTo(hdc, x, height - marginBottom + 5);

                std::string s = std::to_string((int)val);
                TextOut(hdc, x, height - marginBottom + 8, s.c_str(), s.length());
            }

            if (_pAvgIncomes && _chartMaxIncome > 0) {
                int numGroups = 11;
                int rowHeight = chartHeight / numGroups;
                int barHeight = (int)(rowHeight * 0.6); 

                for (int i = 0; i < numGroups; ++i) {
                    int yRow = marginTop + i * rowHeight;
                    int yCenter = yRow + rowHeight / 2;
                    int yTop = yCenter - barHeight / 2;

                    SetTextAlign(hdc, TA_RIGHT); 
                    TextOut(hdc, marginLeft - 5, yCenter - 6, _incomeAgeLabels[i], strlen(_incomeAgeLabels[i]));

                    double val = (*_pAvgIncomes)[i];
                    int barLen = (int)((val / _chartMaxIncome) * chartWidth);
                    
                    RECT rcBar = { marginLeft + 1, yTop, marginLeft + 1 + barLen, yTop + barHeight };
                    FillRect(hdc, &rcBar, hBarBrush);

                    SetTextAlign(hdc, TA_LEFT);
                    std::stringstream ss;
                    ss << std::fixed << std::setprecision(1) << val;
                    std::string s = ss.str();
                    TextOut(hdc, marginLeft + 1 + barLen + 5, yCenter - 6, s.c_str(), s.length());
                }
            }
            DeleteObject(hBarBrush);
            EndPaint(hwnd, &ps);
        }
        break;
    case WM_KEYUP:
        if (wParam == VK_ESCAPE) DestroyWindow(hwnd);
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

void GuiShowIncomeChart(const MyVector<double>& avgIncomes, double maxIncome) {
    _pAvgIncomes = &avgIncomes;
    _chartMaxIncome = maxIncome;
    static bool reg = false;
    if (!reg) {
        WNDCLASS wc = { 0 };
        wc.lpfnWndProc = IncomeWndProc;
        wc.lpszClassName = "IncomeChartClass";
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
        RegisterClass(&wc);
        reg = true;
    }
    HWND hwnd = CreateWindow("IncomeChartClass", "Average Income Statistics",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_VISIBLE,
        200, 200, 800, 600, NULL, NULL, NULL, NULL);
    MSG msg;
    BOOL bRet;
    while ((bRet = GetMessage(&msg, NULL, 0, 0)) != 0) {
        if (bRet != -1) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }
    _pAvgIncomes = nullptr;
}

// --- MENU SECTION ---

int _menuSelected = -1;

LRESULT CALLBACK MenuWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_COMMAND:
        _menuSelected = LOWORD(wParam);
        DestroyWindow(hwnd);
        break;
    case WM_CLOSE:
        _menuSelected = -1;
        DestroyWindow(hwnd);
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

int GuiMenu(const char* title, const MyVector<std::string>& options) {
    static bool reg = false;
    if (!reg) {
        WNDCLASS wc = { 0 };
        wc.lpfnWndProc = MenuWndProc;
        wc.lpszClassName = "GuiMenuClass";
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
        RegisterClass(&wc);
        reg = true;
    }
    _menuSelected = -1;
    int btnHeight = 40;
    int spacing = 10;
    int headerHeight = 30;
    int windowHeight = headerHeight + (options.size() * (btnHeight + spacing)) + 50;
    int windowWidth = 400;

    HWND hwnd = CreateWindow("GuiMenuClass", title,
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_VISIBLE,
        400, 150, windowWidth, windowHeight, NULL, NULL, NULL, NULL);

    CreateWindow("STATIC", "Please select an option:", 
        WS_CHILD | WS_VISIBLE | SS_CENTER, 
        0, 10, windowWidth - 20, 20, hwnd, NULL, NULL, NULL);

    for (int i = 0; i < options.size(); ++i) {
        int y = headerHeight + i * (btnHeight + spacing);
        CreateWindow("BUTTON", options[i].c_str(), 
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            50, y, 280, btnHeight, 
            hwnd, (HMENU)(INT_PTR)i, NULL, NULL);
    }

    MSG msg;
    BOOL bRet;
    while ((bRet = GetMessage(&msg, NULL, 0, 0)) != 0) {
        if (bRet != -1) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }
    return _menuSelected;
}