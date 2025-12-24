#include <iostream>
#include <Windows.h>
#include <conio.h>
#include <string>

using namespace std;

volatile long long incCount = 0, fibCount = 0, facCount = 0, overloadCount = 0;

bool overloadRun = false;

string overloadText = "Запуск нагрузчика";

HANDLE incThread = NULL;
HANDLE fibThread = NULL;
HANDLE facThread = NULL;
HANDLE overloadThread = NULL;

DWORD WINAPI increment(LPVOID iNum) {
    int count = 0;
    while (true) {
        count++;

        InterlockedIncrement64(&incCount);
    }
}

DWORD WINAPI fibonacci(LPVOID iNum) {
    long long x = 0, y = 1, result = 0;
    while (true) {

        result = x + y;
        x = y;
        y = result;

        InterlockedIncrement64(&fibCount);
    }
} 

DWORD WINAPI factorial(LPVOID iNum) {
    int number = (rand() % 5) + 1, result = 1;
    while (true) {

        while (number > 0) {
            result *= number;
            number--;
        }

        number = (rand() % 5) + 1;

        InterlockedIncrement64(&facCount);
    }
}

DWORD WINAPI overloader(LPVOID iNum) {
    while (overloadRun) {

        InterlockedIncrement64(&overloadCount);
    }
    return 0;
}

int main()
{
    setlocale(0, "rus");

	incThread = CreateThread(NULL, 0, increment, NULL, 0, NULL);
    fibThread = CreateThread(NULL, 0, fibonacci, NULL, 0, NULL);
    facThread = CreateThread(NULL, 0, factorial, NULL, 0, NULL);

    SetThreadPriorityBoost(incThread, TRUE);
    SetThreadPriorityBoost(fibThread, TRUE);
    SetThreadPriorityBoost(facThread, TRUE);

	SetThreadPriority(incThread, THREAD_PRIORITY_ABOVE_NORMAL);
	SetThreadPriority(fibThread, THREAD_PRIORITY_NORMAL);
	SetThreadPriority(facThread, THREAD_PRIORITY_BELOW_NORMAL);

    while (true) {

        long long inc = InterlockedExchange64(&incCount, 0);
        long long fib = InterlockedExchange64(&fibCount, 0);
        long long fac = InterlockedExchange64(&facCount, 0);
        long long overload = InterlockedExchange64(&overloadCount, 0);

        Sleep(1000);

        system("cls");

        if (overloadThread && overload > inc && overload > fib && overload > fac) {

            SetThreadPriority(overloadThread, THREAD_PRIORITY_LOWEST);
        }

        cout << endl;
        cout << " 1 - Смена приоритета инкремента" << endl;
        cout << " 2 - Смена приоритета фибоначчи" << endl;
        cout << " 3 - Смена приоритета факториала" << endl;
        cout << " 4 - " << overloadText << endl;
        cout << " 5 - Выход" << endl;
        cout << endl;

        cout << " ID инкремента: " << GetThreadId(incThread) << ", итераций/сек: " << inc << ", приоритет: " << GetThreadPriority(incThread) << endl;
        cout << " ID фибоначчи: " << GetThreadId(fibThread) << ", итераций/сек: " << fib << ", приоритет: " << GetThreadPriority(fibThread) << endl;
        cout << " ID факториала: " << GetThreadId(facThread) << ", итераций/сек: " << fac << ", приоритет: " << GetThreadPriority(facThread) << endl;

        if (overloadThread)
            cout << " ID: нагрузчика: " << GetThreadId(overloadThread) << ", итерации: " << overload << ", приоритет: " << GetThreadPriority(overloadThread) << endl;
        else
            cout << " Нагрузчик не запущен" << endl;
        

        if (_kbhit()) {

            char input = _getch();

            if (input >= '1' && input <= '3') {

                cout << "Выберите приоритет (1-5): " << endl;
                char input1 = _getch();

                int priority;

                if (input1 == '1') priority = THREAD_PRIORITY_LOWEST;
                else if (input1 == '2') priority = THREAD_PRIORITY_BELOW_NORMAL;
                else if (input1 == '3') priority = THREAD_PRIORITY_NORMAL;
                else if (input1 == '4') priority = THREAD_PRIORITY_ABOVE_NORMAL;
                else if (input1 == '5') priority = THREAD_PRIORITY_HIGHEST;
                else {
                    cout << "Некорректный ввод" << endl;
                    Sleep(3000);
                }

                if (input == '1') SetThreadPriority(incThread, priority);
                else if (input == '2') SetThreadPriority(fibThread, priority);
                else if (input == '3') SetThreadPriority(facThread, priority);
            }

            else if (input == '4') {

                if (!overloadRun) {

                    overloadRun = true;
                    overloadThread = CreateThread(NULL, 0, overloader, NULL, 0, NULL);
                    if (overloadThread) {
                        SetThreadPriority(overloadThread, THREAD_PRIORITY_HIGHEST);
                        SetThreadPriorityBoost(overloadThread, TRUE);
                        overloadText = "Остановка нагрузчика";
                    }
                }
                else {
                    if (overloadThread) {
                        overloadRun = false;
                        WaitForSingleObject(overloadThread, INFINITE);
                        CloseHandle(overloadThread);
                        overloadThread = NULL;
                        overloadText = "Запуск нагрузчика";
                    }
                }
            }

            else if (input == '5') {

                if (overloadThread)
                    TerminateThread(overloadThread, 0);
                TerminateThread(incThread, 0);
                TerminateThread(fibThread, 0);
                TerminateThread(facThread, 0);

                return 0;
            }

            else {
                cout << "Некорректный ввод" << endl;
                Sleep(3000);
            }
        }
    }
}