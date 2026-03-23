#include <iostream>
#include <windows.h>

using namespace std;

int main()
{
	setlocale(LC_ALL, "Russian");

	int vibor;
	DWORD prior;
	cout << "Выберите приоритет запускаемого клиента:" << endl;
	cout << "1. Низкий" << endl;
	cout << "2. Нормальный" << endl;
	cout << "3. Высокий" << endl;
	cin >> vibor;

	switch (vibor) {
	case 1: 
		prior = IDLE_PRIORITY_CLASS;
		break;
	case 2: 
		prior = NORMAL_PRIORITY_CLASS;
		break;
	case 3: 
		prior = HIGH_PRIORITY_CLASS;
		break;
	default: {
		cout << "Ошибка!" << endl;
		return 0;
		break;
	}
	}

	if (!SetPriorityClass(GetCurrentProcess(), prior)) {
		cout << "Ошибка установки приоритета " << vibor << endl;
		return GetLastError();
	}
	else {
		cout << "Приоритет установлен!" << endl;
		Sleep(100);
	}

	cout << "Клиент запущен!" << endl;

	const char* mName = "PrinterMut";
	HANDLE hMut = OpenMutexA(MUTEX_ALL_ACCESS, FALSE, mName);
	const char* sName = "PrinterSemaphore";
	HANDLE hSem = OpenSemaphoreA(SEMAPHORE_ALL_ACCESS, FALSE, sName);

	if (hMut == NULL || hSem == NULL) {
		cout << "Ошибка создания мьютекса" << endl;
		return GetLastError();
	}

	WaitForSingleObject(hMut, INFINITE);
	ReleaseMutex(hMut);
	ReleaseSemaphore(hSem, 1, NULL);

	CloseHandle(hMut);
	CloseHandle(hSem);
	return 0;
}
