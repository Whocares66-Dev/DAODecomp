// Complete the service declaration without changing its layout.
#define StartService StartService(); bool QueueStartServiceTask
#include "StartDADMServiceTask.h"
#undef StartService

// Keep the service header's Task in the queue signatures. The manager header
// carries a separate partial declaration of the same base.
#pragma push_macro("Task")
#define Task ThreadManagerHeaderTask
#pragma push_macro("TaskPriorityMap")
#define TaskPriorityMap TaskPriorityMap; __pragma(pop_macro("Task")) __pragma(pop_macro("TaskPriorityMap")) class TaskPriorityMap
#include "Multithreading/ThreadManager.h"

inline StartDADMServiceTask::StartDADMServiceTask(DADM* service)
    : Multithreading::Task(4)
{
    dadm = service;
    started = 0;
}

class OnlineFeatures {
public:
    char pad[0x6d2c];
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

// FUNCTION: 0x004A4D00
bool DADM::QueueStartServiceTask()
{
    bool ok = false;
    Multithreading::Task* task = 0;
    if (EclipseGame::Get() != 0) {
        EclipseGame* g = EclipseGame::Get();
        OnlineFeatures* f = g->GetOnlineFeatures();
        DADM* edi = (DADM*)((char*)f + 0x6d2c);
        if (edi != 0) {
            StartDADMServiceTask* t = new StartDADMServiceTask(edi);
            reinterpret_cast<Multithreading::ThreadManager*>(Multithreading::ThreadManager::Get())->QueueTask(t, task);
            ok = true;
        }
    }
    return ok;
}
