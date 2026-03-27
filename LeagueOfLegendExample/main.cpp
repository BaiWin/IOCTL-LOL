#include "game.h"
#include <thread>

// 线程 + drawline
std::atomic<bool> exitFlag(false);
HANDLE g_threadDone;

BOOL WINAPI ConsoleHandler(DWORD ctrl_type)
{
    switch (ctrl_type)
    {
    case CTRL_C_EVENT:
    case CTRL_BREAK_EVENT:
    case CTRL_CLOSE_EVENT:
    case CTRL_LOGOFF_EVENT:
    case CTRL_SHUTDOWN_EVENT:
        std::cout << "\nReceived close event, stopping worker...\n";
        exitFlag = true;             // 通知子线程
        // 等待子线程结束，最多给 5 秒
        WaitForSingleObject(g_threadDone, 5000);
        return TRUE;               // 事件已处理
    }
    return FALSE;
}

int main()
{
    g_threadDone = CreateEvent(nullptr, TRUE, FALSE, nullptr);

    if (!SetConsoleCtrlHandler(ConsoleHandler, TRUE))
    {
        std::cerr << "SetConsoleCtrlHandler failed\n";
        return 1;
    }


    std::thread memoryThread(ReadGame);
    RenderOverlay();

    exitFlag = true;
    WaitForSingleObject(g_threadDone, INFINITE);
    memoryThread.join();
    CloseHandle(g_threadDone);

    return 0;
}

void ReadGame()
{
    LoadLibrary(L"user32.dll");
    while (!exitFlag.load())
    {
        if (GameInit())
        {
            std::lock_guard<std::mutex> lock(objArrayMutex);
            GameMain();
        }
        Sleep(200);
    }
    SetEvent(g_threadDone);
}

bool GameInit()
{
    process_id = get_process_id(L"League of Legends.exe");
    //std::cout << "prcoess id :" << process_id << std::endl;          <------ 测试先开这个！！！！！

    //uintptr_t base_address = (uintptr_t)get_module_base_address("League of Legends.exe");
    //std::cout << std::hex << "base address :" << base_address << std::endl;
    if (!process_id) return false;

    return true;
}

void GameMain()
{
    ReadMyTeam();

    ReadMatrix();

    ReadRender();

    ReadMissile();
   
    //ReadMinions();

    return;
}
