namespace Multithreading {
class Task;
class ThreadManager {
public:
    static ThreadManager* __cdecl Get();
    bool QueueTask(Task* waiter, Task* task);
};
class Task {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void Execute(float t);
    int pad4;
    void* request;
};
}

class Resource {
public:
    void* GetReadRequest();
};

namespace ECFileAccess { class FileAccess; }
namespace ECResMan {

class ResourceSource {
public:
    virtual ~ResourceSource();
    virtual bool RequestRead(void* resource, unsigned int a, unsigned int b, bool immediate) = 0;
    char pad0[0x68 - 4];
    bool closed;
    bool open;
    bool Lock(bool block);
    bool Unlock();
};

class FileAccess {
public:
    virtual ~FileAccess();
};

class ErfSource : public ResourceSource {
public:
    virtual ~ErfSource();
    virtual bool RequestRead(void* resource, unsigned int a, unsigned int b, bool immediate);
    char pad1[0xb8 - 0x6c];
    ECFileAccess::FileAccess* file;
};

class ReadRequestTask {
public:
    static void* __cdecl CreateForFile(void* file, int a, int b, int c);
};

}

// FUNCTION: 0x004D0930
bool ECResMan::ErfSource::RequestRead(void* resource, unsigned int a, unsigned int b, bool immediate)
{
    bool result = false;
    if (Lock(false)) {
        if (resource != 0 && !closed && open && file != 0) {
            Multithreading::Task* waiter = (Multithreading::Task*)ReadRequestTask::CreateForFile(file, a, 1, b);
            void* task = ((Resource*)resource)->GetReadRequest();
            if (immediate) {
                waiter->request = task;
                waiter->Execute(0.0f);
            } else {
                Multithreading::ThreadManager::Get()->QueueTask(waiter, (Multithreading::Task*)task);
            }
            result = true;
        }
        Unlock();
    }
    return result;
}
