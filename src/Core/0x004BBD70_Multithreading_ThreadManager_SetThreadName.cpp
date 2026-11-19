#include <windows.h>

extern "C" char* __cdecl __strdup(const char* s);

namespace Multithreading {

class ThreadManager {
public:
    static void __stdcall SetThreadName(unsigned int threadId, const char* name);
};

}

struct ThreadNameInfo {
    unsigned int dwType;
    char* szName;
    unsigned int dwThreadID;
    unsigned int dwFlags;
};

// FUNCTION: 0x004BBD70
void __stdcall Multithreading::ThreadManager::SetThreadName(unsigned int threadId, const char* name)
{
    ThreadNameInfo info;
    info.dwType = 0x1000;
    info.szName = __strdup(name);
    info.dwThreadID = threadId;
    info.dwFlags = 0;
    __try {
        RaiseException(0x406d1388, 0, 4, (ULONG_PTR*)&info);
    } __except (EXCEPTION_CONTINUE_EXECUTION) {
    }
}
