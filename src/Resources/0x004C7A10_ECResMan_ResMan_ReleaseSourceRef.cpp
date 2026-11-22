#include <windows.h>
#include "Multithreading/Mutex.h"
// Isolate the legacy STL and Task declarations supplied by this header.
#define std ThreadManagerStd
#define Task ThreadManagerTask
#define _invalid_parameter_noinfo ThreadManager_invalid_parameter_noinfo
#include "Multithreading/ThreadManager.h"
#undef _invalid_parameter_noinfo
#undef Task
#undef std
#include "ECResMan/ResourceSource.h"  // verified class header (tools/adopt.py)
#include "ECResMan/DeleteSourceTask.h"  // verified class header (tools/adopt.py)
void* operator_new(unsigned int size);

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
        if (source->GetSortRank() != 2) {
            Manager()->NotifySourceListeners(0, source);
        }
        source->RemoveReference();
        if (source->GetReferenceCount() == 0) {
            source->Close();
            if (source->map.size() == 0) {
                ((Core*)&list)->ListRemoveValue((unsigned int*)&source);
                UnindexSourceByType(source);
                Multithreading::Task* task = new DeleteSourceTask(source);
                if (task != 0) {
                    ((Multithreading::ThreadManager*)Multithreading::ThreadManager::Get())->QueueTask((Multithreading::ThreadManagerTask*)task, 0);
                }
            }
        }
        result = true;
    }
    Unlock();
    return result;
}
