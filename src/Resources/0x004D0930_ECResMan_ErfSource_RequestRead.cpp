// Resource::GetReadRequest is defined in 0x004BE8E0_Resource_GetReadRequest.cpp.
// Add its declaration after the last Resource field without changing layout.
#include "ECResMan/ResourceSource.h"
#include "ECResMan/ReadRequestTask.h"
#include "Multithreading/ThreadManager.h"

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
                waiter->unk8 = (Multithreading::Task*)task;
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
