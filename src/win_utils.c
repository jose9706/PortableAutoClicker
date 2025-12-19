#include "win_utils.h"
#include <Windows.h>
#include <process.h>

#ifdef _WIN64
void SimulateMouseClick()
{
    INPUT input[2] = { 0 };
    input[0].type = INPUT_MOUSE;
    input[0].mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
    input[1].type = INPUT_MOUSE;
    input[1].mi.dwFlags = MOUSEEVENTF_LEFTUP;

    UINT res = SendInput(2, input, sizeof(INPUT));
    if (res == 0)
    {
        DWORD err = GetLastError();
    }
}

void PlatformSleep(int ms)
{
    Sleep(ms);
}

void ThreadStartSection()
{
    return;
}

void ThreadEndSection()
{
    // Use endthread so the HANDLE its automatically closed. Less of a hastle than deal with that. 
    _endthread();
}

int SpawnClickerThread(int* state, ClickerFunc* f)
{
    HANDLE hThread;
    unsigned threadID;

    
    hThread = (HANDLE)_beginthreadex(
        NULL,
        0,
        f,
        state,           // Argument to pass to the function (can be a struct pointer)
        0,              // Creation flags (0 for immediate start)
        &threadID);     // Pointer to receive the thread ID

    if (hThread == NULL)
    {
        printf("Failed to create thread!\n");
        return EXIT_FAILURE;
    }

    printf("Started clicking thread!\n");
    return EXIT_SUCCESS;
}
#endif