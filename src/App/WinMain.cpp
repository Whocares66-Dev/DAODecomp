#include <windows.h>
#include <wchar.h>
#include <string.h>
#include <process.h>
#include "ECBase/ECString.h"
#include "Eclipse/PlatformWin32.h"
#include "EclipseGame.h"
#include "Multithreading/ThreadManager.h"

// FUNCTION: 0x00416AD0
int __stdcall WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
    unsigned int restart;
    int result;
    result = -1;
    restart = 0;
    int hasUpdate = 0;
    ECBase::ECString updateArgs(L"");
    wchar_t exePath[MAX_PATH] = {0};
    wchar_t exeDir[MAX_PATH] = {0};
    GetModuleFileNameW(0, exePath, sizeof(exePath) - 1);
    wcsncpy(exeDir, exePath, wcsrchr(exePath, L'\\') - exePath);
    exeDir[wcslen(exeDir)] = 0;
    SetCurrentDirectoryW(exeDir);

    SECURITY_ATTRIBUTES security;
    memset(&security, 0, sizeof(security));
    security.nLength = sizeof(security);
    HANDLE mutex = CreateMutexW(&security, FALSE, L"dragonage");
    if (mutex != 0 && WaitForSingleObjectEx(mutex, 0, FALSE) == 0)
    {
        Eclipse::PlatformWin32 *platform =
            new Eclipse::PlatformWin32(hInstance, LoadIconW(hInstance, MAKEINTRESOURCEW(106)), nShowCmd);
        if (platform != 0)
        {
            if (Multithreading::ThreadManager::Create())
            {
                EclipseGame *game = static_cast<EclipseGame *>(EclipseGame::Create(platform));
                if (game != 0)
                {
                    result = game->Run(&ECBase::ECString(lpCmdLine));
                    hasUpdate = game->hasPendingUpdate;
                    restart = game->restartRequested;
                    if (hasUpdate != 0)
                        updateArgs = game->str1C4;
                    EclipseGame::Destroy();
                }
                Multithreading::ThreadManager::Destroy();
            }
            delete platform;
        }
        CloseHandle(mutex);
        if (restart != 0)
        {
            if (hasUpdate != 0)
            {
                _execl("DAUpdater.exe", "DAUpdater.exe", updateArgs.ToNarrow().c_str(), 0);
            }
            else
                _execl("DragonAge.exe", "DragonAge.exe", "-autoload", 0);
        }
        return result;
    }
    return -1;
}
