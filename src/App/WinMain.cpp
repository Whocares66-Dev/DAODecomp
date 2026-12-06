// The original translation unit of the WinMain object 0x00416AC0..0x00416D60.
// Proven separate from PlatformWin32.cpp by GOG .CRT$XCU (PlatformWin32 has 4 MapWithDescriptor initializers +
// 12 zero slots at [48..63]; WinMain has 2 infinity initializers + 2 zero slots at [64..67]) and by .text order
// (PlatformWin32::`scalar deleting destructor' 0x00416AA0 ends PlatformWin32, followed by std::string::c_str
// 0x00416AC0 + WinMain 0x00416AD0).

#include "PCH/AppPCH.h"
#include <limits>
#include "Eclipse/PlatformWin32.h"
#include "EclipseGame.h"
#include "Multithreading/ThreadManager.h"
#include <windows.h>
#include <process.h>
#include <wchar.h>
#pragma intrinsic(wcslen)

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

#pragma bss_seg(push, ".bss$inf1")
static float DAT_00c1d3d8 = std::numeric_limits<float>::infinity();
#pragma bss_seg(pop)

#pragma bss_seg(push, ".bss$inf2")
static double DAT_00c1d3d0 = std::numeric_limits<double>::infinity();
#pragma bss_seg(pop)

// FUNCTION: 0x00ACE380 `dynamic initializer for 'DAT_00c1d3d8''
// FUNCTION: 0x00ACE390 `dynamic initializer for 'DAT_00c1d3d0''
