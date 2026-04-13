#include <iostream>
#include <Windows.h>
#include <ctime>

#define MAX_CLIENTS 20
#define CLUB_CAPACITY 4
#define WAIT_TIMEOUT_MS 3000

struct ClientRecord {
    DWORD threadId;
    DWORD arriveTick;
    DWORD startTick;
    DWORD endTick;
    BOOL served;
    BOOL timeout;
};

struct ClubState {
    ClientRecord clients[MAX_CLIENTS];
    int currentVisitors;
    int maxVisitors;
    int servedCount;
    int timeoutCount;
};

ClubState club;

DWORD WINAPI ClientThread(LPVOID param) {
    int num = *(int*)param;
    delete (int*)param;

    club.clients[num].threadId = GetCurrentThreadId();
    club.clients[num].arriveTick = GetTickCount();
    club.clients[num].served = false;
    club.clients[num].timeout = false;

    DWORD startWait = GetTickCount();
    bool gotComputer = false;

    while (GetTickCount() - startWait < WAIT_TIMEOUT_MS) {
        if (club.currentVisitors < CLUB_CAPACITY) {
            club.currentVisitors++;
            gotComputer = true;
            break;
        }
        Sleep(100);
    }

    if (gotComputer) {
        club.clients[num].startTick = GetTickCount();

        int workTime = 2000 + (rand() % 3000);
        Sleep(workTime);

        club.clients[num].endTick = GetTickCount();
        club.clients[num].served = true;
        club.servedCount++;
        club.currentVisitors--;
    }
    else {
        club.clients[num].timeout = true;
        club.timeoutCount++;
    }

    return 0;
}

DWORD WINAPI ObserverThread(LPVOID param) {
    while (club.servedCount + club.timeoutCount < MAX_CLIENTS) {
        Sleep(500); 

        if (club.currentVisitors > club.maxVisitors) {
            club.maxVisitors = club.currentVisitors;
        }
        system("cls");
        std::cout << "занято мест: " << club.currentVisitors << std::endl;
        std::cout << "обслужено: " << club.servedCount << std::endl;
        std::cout << "ушли: " << club.timeoutCount << std::endl;
        std::cout << "\n" << std::endl;
    }

    std::cout << "\nрезультаты" << std::endl;
    std::cout << "максимум занятых мест: " << club.maxVisitors << std::endl;

    double avgWait = 0;
    double avgService = 0;
    int served = 0;

    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (club.clients[i].served) {
            double wait = (club.clients[i].startTick - club.clients[i].arriveTick) / 1000.0;
            double service = (club.clients[i].endTick - club.clients[i].startTick) / 1000.0;
            avgWait += wait;
            avgService += service;
            served++;
        }
        else if (club.clients[i].timeout) {
            avgWait += 3.0;
        }
    }

    std::cout << "среднее ожидание: " << avgWait / MAX_CLIENTS << " сек" << std::endl;
    if (served > 0) {
        std::cout << "среднее обслуживание: " << avgService / served << " сек" << std::endl;
    }

    std::cout << "\nне дождались места:" << std::endl;
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (club.clients[i].timeout) {
            std::cout << "посетитель " << (i + 1) << std::endl;
        }
    }

    return 0;
}

int main() {
    setlocale(LC_ALL, "rus");
    srand(time(NULL));

    HANDLE hThreads[MAX_CLIENTS];

    for (int i = 0; i < MAX_CLIENTS; i++) {
        int* num = new int(i);
        hThreads[i] = CreateThread(NULL, 0, ClientThread, num, 0, NULL);

        if (i < 8) {
            SetThreadPriority(hThreads[i], THREAD_PRIORITY_NORMAL);
        }
        else if (i < 16) {
            SetThreadPriority(hThreads[i], THREAD_PRIORITY_BELOW_NORMAL);
        }
        else {
            SetThreadPriority(hThreads[i], THREAD_PRIORITY_HIGHEST);
        }
    }
    
    HANDLE hObserver = CreateThread(NULL, 0, ObserverThread, NULL, 0, NULL);
    SetThreadPriority(hObserver, THREAD_PRIORITY_LOWEST);

    WaitForMultipleObjects(MAX_CLIENTS, hThreads, TRUE, INFINITE);
    WaitForSingleObject(hObserver, INFINITE);

    for (int i = 0; i < MAX_CLIENTS; i++) {
        CloseHandle(hThreads[i]);
    }
    CloseHandle(hObserver);

    return 0;
}
//
//

//#include <iostream>
//#include <Windows.h>
//#include <ctime>
//
//#define MAX_CLIENTS 20
//#define CLUB_CAPACITY 4
//#define WAIT_TIMEOUT_MS 3000
//
//struct ClientRecord {
//    DWORD threadId;
//    DWORD arriveTick;
//    DWORD startTick;
//    DWORD endTick;
//    BOOL served;
//    BOOL timeout;
//};
//
//struct ClubState {
//    ClientRecord clients[MAX_CLIENTS];
//    int currentVisitors;
//    int maxVisitors;
//    int servedCount;
//    int timeoutCount;
//    bool finished;  
//};
//
//ClubState club;
//HANDLE hSemaphore; 
//
//DWORD WINAPI ClientThread(LPVOID param) {
//    int num = *(int*)param;
//    delete (int*)param;
//
//    club.clients[num].threadId = GetCurrentThreadId();
//    club.clients[num].arriveTick = GetTickCount();
//    club.clients[num].served = false;
//    club.clients[num].timeout = false;
//
//    DWORD result = WaitForSingleObject(hSemaphore, WAIT_TIMEOUT_MS);
//
//    if (result == WAIT_OBJECT_0) {
//        club.currentVisitors++;
//        club.clients[num].startTick = GetTickCount();
//
//        int workTime = 2000 + (rand() % 3000);
//        Sleep(workTime);
//
//        club.clients[num].endTick = GetTickCount();
//        club.clients[num].served = true;
//        club.servedCount++;
//        club.currentVisitors--;
//
//        ReleaseSemaphore(hSemaphore, 1, NULL);
//    }
//    else {
//        club.clients[num].timeout = true;
//        club.timeoutCount++;
//    }
//
//    return 0;
//}
//
//DWORD WINAPI ObserverThread(LPVOID param) {
//    while (!club.finished) {
//        Sleep(500);
//
//        if (club.currentVisitors > club.maxVisitors) {
//            club.maxVisitors = club.currentVisitors;
//        }
//
//        system("cls");
//        std::cout << "занято мест: " << club.currentVisitors << std::endl;
//        std::cout << "обслужено: " << club.servedCount << std::endl;
//        std::cout << "ушли: " << club.timeoutCount << std::endl;
//        std::cout << "\n" << std::endl;
//
//        if (club.servedCount + club.timeoutCount >= MAX_CLIENTS) {
//            club.finished = true;
//        }
//    }
//
//    std::cout << "\nрезультаты" << std::endl;
//    std::cout << "максимум занятых мест: " << club.maxVisitors << std::endl;
//
//    double avgWait = 0;
//    double avgService = 0;
//    int served = 0;
//
//    for (int i = 0; i < MAX_CLIENTS; i++) {
//        if (club.clients[i].served) {
//            double wait = (club.clients[i].startTick - club.clients[i].arriveTick) / 1000.0;
//            double service = (club.clients[i].endTick - club.clients[i].startTick) / 1000.0;
//            avgWait += wait;
//            avgService += service;
//            served++;
//        }
//        else if (club.clients[i].timeout) {
//            avgWait += 3.0;
//        }
//    }
//
//    std::cout << "среднее ожидание: " << avgWait / MAX_CLIENTS << " сек" << std::endl;
//    if (served > 0) {
//        std::cout << "среднее обслуживание: " << avgService / served << " сек" << std::endl;
//    }
//
//    std::cout << "\nне дождались места:" << std::endl;
//    for (int i = 0; i < MAX_CLIENTS; i++) {
//        if (club.clients[i].timeout) {
//            std::cout << "посетитель " << (i + 1) << std::endl;
//        }
//    }
//
//    return 0;
//}
//
//int main() {
//    setlocale(LC_ALL, "rus");
//    srand(time(NULL));
//
//    hSemaphore = CreateSemaphore(NULL, CLUB_CAPACITY, CLUB_CAPACITY, NULL);
//    if (hSemaphore == NULL) {
//        std::cout << "Ошибка создания семафора" << std::endl;
//        return 1;
//    }
//
//    club.finished = false;
//
//    HANDLE hThreads[MAX_CLIENTS];
//
//    for (int i = 0; i < MAX_CLIENTS; i++) {
//        int* num = new int(i);
//        hThreads[i] = CreateThread(NULL, 0, ClientThread, num, 0, NULL);
//
//        if (i < 8) {
//            SetThreadPriority(hThreads[i], THREAD_PRIORITY_NORMAL);
//        }
//        else if (i < 16) {
//            SetThreadPriority(hThreads[i], THREAD_PRIORITY_BELOW_NORMAL);
//        }
//        else {
//            SetThreadPriority(hThreads[i], THREAD_PRIORITY_HIGHEST);
//        }
//    }
//
//    HANDLE hObserver = CreateThread(NULL, 0, ObserverThread, NULL, 0, NULL);
//    SetThreadPriority(hObserver, THREAD_PRIORITY_LOWEST);
//
//    WaitForMultipleObjects(MAX_CLIENTS, hThreads, TRUE, INFINITE);
//    Sleep(500);
//    WaitForSingleObject(hObserver, INFINITE);
//
//    for (int i = 0; i < MAX_CLIENTS; i++) {
//        CloseHandle(hThreads[i]);
//    }
//    CloseHandle(hObserver);
//    CloseHandle(hSemaphore);
//
//    return 0;
//}