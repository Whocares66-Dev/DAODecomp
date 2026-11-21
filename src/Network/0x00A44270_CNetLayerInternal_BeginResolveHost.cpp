#include <winsock2.h>
#include "AddressTranslationTask.h"
#include "Multithreading/Mutex.h"

namespace Multithreading {
class ThreadManager {
public:
    static ThreadManager* Get();
    bool QueueTask(Task* waiter, Task* task);
};
}



namespace std {
class wstring {
public:
    int pad[7];
    string FUN_004C3AE0() const;
};
}

__declspec(nothrow) void operator_delete(void* p);

inline std::string::~string() {
    if (*(unsigned*)&cap18 >= 0x10) operator_delete(*(void**)buf);
}
__forceinline const char* Data(const std::string& value) {
    return *(const unsigned*)&value.cap18 >= 0x10 ? *(const char**)value.buf : (const char*)value.buf;
}
struct Record { unsigned int v[4]; };
class CNetLayerInternal {
public:
    char pad0[0x878];
    Multithreading::Mutex resolveMutex;
    char pad1[0xc9c - 0x898];
    int resolving;
    int resolveFinished;
    int resolveSucceeded;
    Record resolvedRecord;
    char pad2[0xccc - 0xcb4 - 4];
    NetHolder* owner;
    void BeginResolveHost(const std::wstring& host);
};

// FUNCTION: 0x00A44270
void CNetLayerInternal::BeginResolveHost(const std::wstring& host)
{
    resolveMutex.Lock(-1);
    resolvedRecord = Record();
    resolving = 1;
    resolveFinished = 0;
    resolveSucceeded = 0;
    std::string tmp = host.FUN_004C3AE0();
    if (*Data(tmp) < 'A') goto lower;
    if (*Data(tmp) <= 'Z') goto task;
lower:
    if (*Data(tmp) < 'a' || *Data(tmp) > 'z') goto inet;
task:
    {
        Multithreading::Task* waiter = (Multithreading::Task*)new AddressTranslationTask(owner, tmp);
        bool ok = Multithreading::ThreadManager::Get()->QueueTask(waiter, 0);
        if (!ok) resolving = 0;
    }
    goto done;
inet:
    {
        unsigned int addr = inet_addr(Data(tmp));
        resolveSucceeded = 1;
        resolveFinished = 1;
        resolvedRecord = Record();
        resolvedRecord.v[1] = addr;
    }
done:
    resolveMutex.Unlock();
}







