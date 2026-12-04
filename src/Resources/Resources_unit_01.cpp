#include "ECResMan/DirectorySource.h"
#include "ECResMan/ReadRequestTask.h"
#include "Multithreading/ThreadManager.h"
#include "Multithreading/Task.h"
#include "Resource.h"

// From src/Resources/0x004CEC00_ECResMan_DirectorySource_RequestRead.cpp
// FUNCTION: 0x004CEC00
bool ECResMan::DirectorySource::RequestRead(Resource *resource, unsigned int a, unsigned int b, bool wait)
{
    bool result = false;
    const bool locked = Lock(false);
    if (locked)
    {
        if (resource != 0)
        {
            ECBase::ECString path = folder + resource->name;
            if (!closed && open)
            {
                Multithreading::Task *task = reinterpret_cast<Multithreading::Task *>(b);
                task = static_cast<Multithreading::Task *>(
                    ECResMan::ReadRequestTask::CreateForPath(&path, a, 0, reinterpret_cast<int>(task)));
                Multithreading::Task *req = static_cast<Multithreading::Task *>(resource->GetReadRequest());
                if (wait)
                {
                    task->statusTask = req;
                    task->Execute(0.0f);
                    result = true;
                }
                else
                {
                    Multithreading::ThreadManager::Get()->QueueTask(task, req);
                    result = true;
                }
            }
        }
        Unlock();
    }
    return result;
}
