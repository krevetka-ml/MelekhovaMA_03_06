#include <windows.h>
#include <iostream>

using namespace std;

int main()
{
    setlocale(LC_ALL, "Russian");

    Sleep(6000);

    HANDLE hEvent = OpenEvent(EVENT_MODIFY_STATE, FALSE, TEXT("MyEvent3"));
    if (hEvent == NULL)
    {
        cout << "Не удалось открыть событие, ошибка: " << GetLastError() << endl;
        return 1;
    }

    SetEvent(hEvent);
    CloseHandle(hEvent);
    return 0;
}