void* operator_new(unsigned int size);

namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float unused);
    virtual void RemoveFromQueue();
    virtual int GetStageCount();
    int pad0[5];
};
class ThreadManager {
public:
    static ThreadManager* Get();
    bool QueueTask(Task* waiter, Task* task);
};
}

class Core {
public:
    int pad0[2];
    int unk8;
    template<class T> void ListRemoveValue(T* value);
};

namespace ECBase {
template<class T>
class ECList {
private:
    int pad0[0x14];
};
}

namespace ECResMan {
class ResourceSource {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual int vf20();
    void RemoveReference();
    int GetReferenceCount();
private:
    int pad0[0xa];
public:
    int unk2C;
};

class DeleteSourceTask : public Multithreading::Task {
public:
    DeleteSourceTask(void* source);
    void* unk18;
};

class ResMan {
public:
    bool Lock(char tryOnly);
    bool Unlock();
    void NotifySourceListeners(int event, void* source);
    void UnindexSourceByType(void* source);
    bool ReleaseSourceRef(ResourceSource* source);
private:
    int pad0;
    ECBase::ECList<int> list;
};

ResMan* Manager();
}

__declspec(noinline) ECResMan::DeleteSourceTask::DeleteSourceTask(void* source) : Multithreading::Task(7) {
}

// Stand-in body (the real one is 0x00745230): the game was built /GL, so the compiler saw that
// ListRemoveValue does not keep &source, and reused the parameter's slot for the new-expression's
// temporary. A visible body that does not let the pointer escape reproduces that in one file.
template<class T> __declspec(noinline) void Core::ListRemoveValue(T* value) {
    unk8 = *value;
}

// FUNCTION: 0x004C7A10
bool ECResMan::ResMan::ReleaseSourceRef(ResourceSource* source) {
    bool result = false;
    if (Lock(0) == true) {
        if (source->vf20() != 2) {
            Manager()->NotifySourceListeners(0, source);
        }
        source->RemoveReference();
        if (source->GetReferenceCount() == 0) {
            source->vf1C();
            if (source->unk2C == 0) {
                ((Core*)&list)->ListRemoveValue((unsigned int*)&source);
                UnindexSourceByType(source);
                Multithreading::Task* task = new DeleteSourceTask(source);
                if (task != 0) {
                    Multithreading::ThreadManager::Get()->QueueTask(task, 0);
                }
            }
        }
        result = true;
    }
    Unlock();
    return result;
}
