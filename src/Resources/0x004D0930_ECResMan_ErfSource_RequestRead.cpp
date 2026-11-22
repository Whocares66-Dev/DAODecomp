// Resource::GetReadRequest is defined in 0x004BE8E0_Resource_GetReadRequest.cpp.
// Add its declaration after the last Resource field without changing layout.
#define unk3A unk3A; void* GetReadRequest()
#include "ECResMan/ResourceSource.h"
#undef unk3A

// These headers carry different partial definitions of the VC8 library and
// task base. Scope their private layout types to this translation unit.
#define std ReadRequestLibrary
#define Mutex ReadRequestMutex
#define Task ReadRequestTaskBase
#include "ECResMan/ReadRequestTask.h"
#undef Task
#undef Mutex
#undef std

#define std ThreadManagerLibrary
#include "Multithreading/ThreadManager.h"
#undef std
namespace ECResMan {
class ErfSource : public ResourceSource {
public:
    virtual ~ErfSource();
    virtual bool RequestRead(Resource* resource, unsigned int a, unsigned int b, bool immediate);
    char pad1[0xb8 - sizeof(ResourceSource)];
    ECFileAccess::FileAccess* file;
};
}

// FUNCTION: 0x004D0930
bool ECResMan::ErfSource::RequestRead(Resource* resource, unsigned int a, unsigned int b, bool immediate)
{
    bool result = false;
    if (Lock(false)) {
        if (resource != 0 && !closed && open && file != 0) {
            ReadRequestTask* waiter = (ReadRequestTask*)ReadRequestTask::CreateForFile(file, a, 1, b);
            void* task = resource->GetReadRequest();
            if (immediate) {
                waiter->state = (ReadState*)task;
                waiter->Execute(0.0f);
            } else {
                ((Multithreading::ThreadManager*)Multithreading::ThreadManager::Get())->QueueTask((Multithreading::Task*)waiter, (Multithreading::Task*)task);
            }
            result = true;
        }
        Unlock();
    }
    return result;
}
