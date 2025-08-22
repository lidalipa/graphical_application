// graphical_application.cpp : Определяет точку входа для приложения.
//

#include "framework.h"
#include "graphical_application.h"
#include <windows.h>

#define MAX_LOADSTRING 100
#define ID_BUTTON_RECT   200  // Прямоугольник
#define ID_BUTTON_TARGET 201  // Мишень
#define ID_BUTTON_BALL   202  // Шарик
#define ID_BUTTON_CLEAR  203  // Очистка

// Глобальные переменные:
HINSTANCE hInst;                                // текущий экземпляр
WCHAR szTitle[MAX_LOADSTRING];                  // Текст строки заголовка
WCHAR szWindowClass[MAX_LOADSTRING];            // имя класса главного окна
bool draw_rect = false, draw_target = false, draw_ball = false, draw_clear = false;
const int screenWidth = 960; // Ширина экрана
const int screenHeight = 620; // Высота экрана
const int ellipseWidth = 20;
const int ellipseHeight = 20;
int posX = rand() % (screenWidth - ellipseWidth); // Начальная позиция по X
int posY = rand() % (screenHeight - ellipseHeight); // Начальная позиция по Y
int speedX = 2; // Начальная скорость по X
int speedY = 2; // Начальная скорость по Y

COLORREF ballColor = RGB(255, 0, 0); // Цвет шарика (красный)

struct Color {
    int r;
    int g;
    int b;
};

// Отправить объявления функций, включенных в этот модуль кода:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR    lpCmdLine,
    _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // TODO: Разместите код здесь.

    // Инициализация глобальных строк
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_GRAPHICALAPPLICATION, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // Выполнить инициализацию приложения:
    if (!InitInstance(hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_GRAPHICALAPPLICATION));

    MSG msg;

    // Цикл основного сообщения:
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int)msg.wParam;
}



//
//  ФУНКЦИЯ: MyRegisterClass()
//
//  ЦЕЛЬ: Регистрирует класс окна.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = hInstance;
    wcex.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_GRAPHICALAPPLICATION));
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_GRAPHICALAPPLICATION);
    wcex.lpszClassName = szWindowClass;
    wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

//
//   ФУНКЦИЯ: InitInstance(HINSTANCE, int)
//
//   ЦЕЛЬ: Сохраняет маркер экземпляра и создает главное окно
//
//   КОММЕНТАРИИ:
//
//        В этой функции маркер экземпляра сохраняется в глобальной переменной, а также
//        создается и выводится главное окно программы.
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
    hInst = hInstance; // Сохранить маркер экземпляра в глобальной переменной

    HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 0, 1000, 700, nullptr, nullptr, hInstance, nullptr);

    if (!hWnd)
    {
        return FALSE;
    }

    HWND hWnd_button1 = CreateWindow(L"button", L"Параллелограмм", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        50, 25, 150, 50, hWnd, (HMENU)ID_BUTTON_RECT, hInstance, NULL); // Создаем кнопку, как дочернее окно


    HWND hWnd_button2 = CreateWindow(L"button", L"Мишень", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        220, 25, 150, 50, hWnd, (HMENU)ID_BUTTON_TARGET, hInstance, NULL); // Создаем кнопку, как дочернее окно


    HWND hWnd_button3 = CreateWindow(L"button", L"Летающий шарик", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        390, 25, 150, 50, hWnd, (HMENU)ID_BUTTON_BALL, hInstance, NULL); // Создаем кнопку, как дочернее окно


    HWND hWnd_button4 = CreateWindow(L"button", L"Очистить", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        560, 25, 150, 50, hWnd, (HMENU)ID_BUTTON_CLEAR, hInstance, NULL); // Создаем кнопку, как дочернее окно

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    return TRUE;
}

//
//  ФУНКЦИЯ: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  ЦЕЛЬ: Обрабатывает сообщения в главном окне.
//
//  WM_COMMAND  - обработать меню приложения
//  WM_PAINT    - Отрисовка главного окна
//  WM_DESTROY  - отправить сообщение о выходе и вернуться
//
//
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    PAINTSTRUCT ps;
    HFONT newFont;
    switch (message)
    {
    case WM_COMMAND:
    {
        int wmId = LOWORD(wParam);
        // Разобрать выбор в меню:
        switch (wmId)
        {
        case IDM_ABOUT:
            DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
            break;
        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;
        case ID_BUTTON_RECT:
            if (draw_ball) {
                KillTimer(hWnd, 1); // Останавливаем таймер
                draw_ball = false;
            }
            draw_rect = true;
            InvalidateRect(hWnd, NULL, TRUE);  // Перерисовываем окно
            break;
        case ID_BUTTON_TARGET:
            if (draw_ball) {
                KillTimer(hWnd, 1); // Останавливаем таймер
                draw_ball = false;
            }
            draw_target = true;
            InvalidateRect(hWnd, NULL, TRUE);  // Перерисовываем окно
            break;
        case ID_BUTTON_BALL:
            draw_ball = true;
            SetTimer(hWnd, 1, 10, NULL);
            InvalidateRect(hWnd, NULL, TRUE);  // Перерисовываем окно
            break;
        case ID_BUTTON_CLEAR:
            if (draw_ball) {
                KillTimer(hWnd, 1); // Останавливаем таймер
                draw_ball = false;
            }
            draw_clear = true;
            InvalidateRect(hWnd, NULL, TRUE);  // Перерисовываем окно
            break;
        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
    }
    break;
    case WM_TIMER:
        if (draw_ball) {
            // Обновление позиции шарика
            posX += speedX;
            posY += speedY;

            // Проверка столкновения с правой стенкой
            if (posX >= screenWidth)
            {
                speedX = -speedX; // Изменение направления движения по X
                ballColor = RGB(rand() % 256, rand() % 256, rand() % 256); // Случайный цвет при отскоке
                Beep(500, 250); // Звук при столкновении
            }

            // Проверка столкновения с левой стенкой
            if (posX <= 0)
            {
                speedX = -speedX;
                ballColor = RGB(rand() % 256, rand() % 256, rand() % 256);
                Beep(500, 250);
            }

            // Проверка столкновения с нижней стенкой
            if (posY >= screenHeight)
            {
                speedY = -speedY;
                ballColor = RGB(rand() % 256, rand() % 256, rand() % 256);
                Beep(500, 250);
            }

            // Проверка столкновения с верхней стенкой
            if (posY <= 0)
            {
                speedY = -speedY;
                ballColor = RGB(rand() % 256, rand() % 256, rand() % 256);
                Beep(500, 250);
                posY = 0;
            }

            InvalidateRect(hWnd, NULL, TRUE);

        }
        break;

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        // TODO: Добавьте сюда любой код прорисовки, использующий HDC...
        if (draw_ball) {
            // Отрисовка шарика в новой позиции
            HBRUSH hBrush = CreateSolidBrush(ballColor);
            HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);

            Ellipse(hdc, posX, posY, posX + ellipseWidth, posY + ellipseHeight);

            SelectObject(hdc, hOldBrush);
            DeleteObject(hBrush);
        }

        if (draw_rect) {
            const int N = 4;
            POINT points1[N] = { {300, 250}, {700, 250}, {700, 450}, {300, 450} };
            POINT points2[N] = { {400, 200}, {800, 200}, {700, 250}, {300, 250} };
            POINT points3[N] = { {700, 450}, {800, 400}, {800, 200}, {700, 250} };

            // рисуем закрашенный прямоугольник
            HPEN hOldPen = CreatePen(PS_SOLID, 1, RGB(139, 0, 0));
            SelectObject(hdc, hOldPen);
            Polygon(hdc, points1, 4);
            Polygon(hdc, points2, 4);
            Polygon(hdc, points3, 4);
            DeleteObject(hOldPen);

            HBRUSH hBrush = CreateSolidBrush(RGB(255, 0, 0));
            SelectObject(hdc, hBrush);
            Polygon(hdc, points1, 4);
            Polygon(hdc, points2, 4);
            Polygon(hdc, points3, 4);
            DeleteObject(hBrush);

            HPEN hPen = CreatePen(PS_DASH, 0.9, RGB(139, 0, 0)); // создаем перо, рисующее пунктирную линию толщиной 1
            SelectObject(hdc, hPen); // выбираем созданное перо в качестве логического объекта для контекста устройства

            MoveToEx(hdc, 300, 450, NULL); // устанавливаем перо в точку 1 с координатами (x1, y1)
            LineTo(hdc, 400, 400); // рисуем линию из точки (x1, y1) в точку (x2, y2)

            MoveToEx(hdc, 400, 400, NULL); // устанавливаем перо в точку 1 с координатами (x1, y1)
            LineTo(hdc, 400, 200); // рисуем линию из точки (x1, y1) в точку (x2, y2)

            MoveToEx(hdc, 400, 400, NULL); // устанавливаем перо в точку 1 с координатами (x1, y1)
            LineTo(hdc, 800, 400); // рисуем линию из точки (x1, y1) в точку (x2, y2)

            DeleteObject(hPen);
            draw_rect = false;
        }
        if (draw_target) {
            const int M = 9;
            LPCWSTR text[M] = { L"2", L"4", L"6", L"8", L"10", L"8", L"6", L"4", L"2" };
            Color col;
            int r = 220;
            int i;

            for (r; r > 20;r -= 20)
            {
                if (r / 20 % 2 != 0)
                    col = { 255,255,255 };
                else
                    col = { 0,0,0 };

                HBRUSH hBrush = CreateSolidBrush(RGB(col.r, col.g, col.b));
                SelectObject(hdc, hBrush);
                Ellipse(hdc, 500 - r, 350 - r, 500 + r, 350 + r);
                DeleteObject(hBrush);
            }


            for (i = 0;i < M / 2;i++)
            {
                SetBkColor(hdc, TRANSPARENT);
                SetTextColor(hdc, RGB(255, 255, 255));
                TextOut(hdc, 305 + i * 42, 340, text[i], lstrlen(text[i]));
            }

            TextOut(hdc, 490, 340, text[4], lstrlen(text[4]));

            for (i = M / 2 + 1;i < M;i++)
            {
                TextOut(hdc, 352 + i * 42, 340, text[i], lstrlen(text[i]));
            }
            draw_target = false;
        }
        EndPaint(hWnd, &ps);
    }
    break;
    case WM_DESTROY:
        if (draw_ball) {
            KillTimer(hWnd, 1);
        }
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// Обработчик сообщений для окна "О программе".
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}
