#include <vector>

class AnimModel;

namespace Multithreading {
class Task {
public:
    virtual ~Task();
};

class Event {
public:
    bool Reset();
    bool Wait(unsigned int timeoutMs);
    void* handle;
};

class ThreadManager {
public:
    static ThreadManager* Get();
    bool QueueTask(Task* waiter, Task* task);
};
}

namespace GraphicsStructures {
class ConstructTask : public Multithreading::Task {
public:
    int pad4[5];
    AnimModel* unk18;
};

class ConstructObjectTask : public ConstructTask {
public:
    virtual ~ConstructObjectTask();
};
}

class AnimModelLod : public std::vector<void*> {
public:
    class Entry {
    public:
        bool PollResources();
    };

    __forceinline void** At(unsigned i)
    {
        if (_Myfirst && i < size())
            return &operator[](i);
        return &s_defaultEntry;
    }

    __forceinline bool TryPollResult(AnimModel*& result)
    {
        if (unk1D == true) {
            if (!unk10)
                return false;
            result = unk10->unk18;
            delete unk10;
            unk10 = 0;
        } else {
            result = 0;
        }
        return true;
    }

    bool Poll(AnimModel** outResult);
    static void* s_defaultEntry;
    GraphicsStructures::ConstructObjectTask* unk10;
    Multithreading::Event unk14;
    unsigned int flags;
    bool unk1C;
    bool unk1D;
};

// FUNCTION: 0x00A6CB70
bool AnimModelLod::Poll(AnimModel** outResult)
{
    if (!unk1C) {
        bool ok = true;
        unsigned int count = size();
        for (unsigned int i = 0; i < count; ++i) {
            Entry* entry = static_cast<Entry*>(*At(i));
            if (entry)
                ok &= entry->PollResources();
        }
        if (ok == true) {
            unk14.Reset();
            Multithreading::ThreadManager::Get()->QueueTask(unk10, 0);
            unk1C = true;
        }
    }
    if (unk1C == true && unk1D == false)
        unk1D = unk14.Wait(0);

    AnimModel* result;
    if (!TryPollResult(result))
        result = 0;
    *outResult = result;
    return unk1D;
}
