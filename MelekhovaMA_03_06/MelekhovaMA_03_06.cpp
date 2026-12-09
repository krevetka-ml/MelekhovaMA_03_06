#include <windows.h>
#include <iostream>

using namespace std;

int main()
{
    setlocale(LC_ALL, "Russian");

    HANDLE events[3];
    events[0] = CreateEvent(NULL, FALSE, FALSE, TEXT("MyEvent1"));
    events[1] = CreateEvent(NULL, FALSE, FALSE, TEXT("MyEvent2"));
    events[2] = CreateEvent(NULL, FALSE, FALSE, TEXT("MyEvent3"));

    for (int i = 0; i < 3; i++)
    {
        if (events[i] == NULL)
        {
            cout << "Ошибка создания события " << i + 1 << endl;
            return 1;
        }
    }

    const wchar_t* names[3] = { L"helper1.exe", L"helper2.exe", L"helper3.exe" };
    PROCESS_INFORMATION pi[3];

    for (int i = 0; i < 3; i++)
    {
        STARTUPINFO si;
        ZeroMemory(&si, sizeof(si));
        si.cb = sizeof(si);
        ZeroMemory(&pi[i], sizeof(pi[i]));

        wchar_t cmd[MAX_PATH];
        lstrcpy(cmd, names[i]);

        if (!CreateProcess(NULL, cmd, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi[i]))
        {
            cout << "Не удалось запустить процесс " << i + 1
                << ", ошибка: " << GetLastError() << endl;
            return 1;
        }
    }

    cout << "Ожидание любого из событий (тайм-аут 10 секунд)..." << endl;

    DWORD result = WaitForMultipleObjects(3, events, FALSE, 10000);

    if (result == WAIT_OBJECT_0)
        cout << "Произошло событие 1 (MyEvent1)" << endl;
    else if (result == WAIT_OBJECT_0 + 1)
        cout << "Произошло событие 2 (MyEvent2)" << endl;
    else if (result == WAIT_OBJECT_0 + 2)
        cout << "Произошло событие 3 (MyEvent3)" << endl;
    else if (result == WAIT_TIMEOUT)
        cout << "Тайм-аут: ни одно событие не произошло за 10 секунд" << endl;
    else
        cout << "Ошибка ожидания: " << GetLastError() << endl;

    for (int i = 0; i < 3; i++)
    {
        CloseHandle(events[i]);
        CloseHandle(pi[i].hProcess);
        CloseHandle(pi[i].hThread);
    }

    Sleep(2000);
    return 0;
}