// The original translation unit of the object 0x00401000..0x00401BD0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Eclipse/DAThreadManager.h"
#include "Multithreading/Thread.h"
#include "ECBase/ECDynArray.h"
#include "ECLog.h"
#include "EngineServices.h"
#include "Graphics.h"
#include "Stub.h"

unsigned int g_renderThreadId;

extern unsigned int g_streamingThreadId;

#include "Multithreading/ThreadManager.h"
#include "Multithreading/Task.h"
#include "Multithreading/TaskQueue.h"
#undef Yield

inline Multithreading::TaskQueueVector::TaskQueueVector(unsigned int count) : ECBase::ECDynArray<TaskQueue *>(count)
{
}

__forceinline Multithreading::TaskQueueVector::~TaskQueueVector()
{
}

namespace Multithreading
{
void Yield();

}

extern Multithreading::ThreadManager *g_threadManager;

extern "C" char *__cdecl _strdup(const char *);

struct ThreadNameInfo
{
    unsigned int dwType;
    char *szName;
    unsigned int dwThreadID;
    unsigned int dwFlags;
};

void *__cdecl memset(void *, int, unsigned int);

inline Multithreading::TaskQueue *&Multithreading::TaskQueueVector::FirstOrDefault()
{
    if (size() > 0)
        return ElementAt(0);
    return ECBase::ECDynArray<TaskQueue *>::s_default;
}

// From src/Core/0x00401000_Eclipse_DAThreadManager_DAThreadManager.cpp
// FUNCTION: 0x00401000
Eclipse::DAThreadManager::DAThreadManager()
{
    unk68 = 1;
}

// From src/Core/0x00401020_Eclipse_DAThreadManager_IsMultithreaded.cpp
// FUNCTION: 0x00401020
bool Eclipse::DAThreadManager::IsMultithreaded()
{
    return f;
}

// From src/Core/0x00401030_Eclipse_DAThreadManager_DAThreadManager.cpp
// FUNCTION: 0x00401030
Eclipse::DAThreadManager::~DAThreadManager()
{
}

// From src/Core/0x004010C0_Multithreading_ThreadManager_Create.cpp
// FUNCTION: 0x004010C0
Multithreading::ThreadManager *Multithreading::ThreadManager::Create()
{
    Eclipse::DAThreadManager *local = new Eclipse::DAThreadManager();
    g_threadManager = local;
    return local;
}

// From src/Core/0x004017D0_Eclipse_DAThreadManager_Initialize.cpp

namespace Eclipse
{
} // namespace Eclipse
