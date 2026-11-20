namespace std {
template<class T> class vector {
public:
    void* first;
    void* last;
    void* end;
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void push_back(void* const& value);
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<void*> {
public:
    ECDynArray() : std::vector<void*>(0) {}
    char pad0[4];
};
}

class unk_ptr;

namespace Multithreading {

class TaskQueueVector : public std::vector<void*> {
public:
    TaskQueueVector(unsigned int count) : std::vector<void*>(count) {}
    void DeleteAll(bool erase);
    char pad0[0x30];
};

class Event {
public:
    Event(unsigned char manualReset, unsigned char initialState);
    ~Event();
    char pad0[4];
    unsigned char flag64;
    unsigned char flag65;
    char pad1[0xa];
};

class TaskQueue {
public:
    TaskQueue();
    char pad0[0x30];
};

class ThreadManager {
public:
    virtual ~ThreadManager();
    virtual void* GetNextTask(unsigned int threadIndex);
    virtual void Initialize(bool singleThreaded) = 0;
    virtual bool IsMultithreaded();
    std::vector<void*> ThreadManager_data;
    char pad0[4];
    TaskQueueVector taskQueues;
    std::vector<void*> list;
    char pad1[4];
    Event event;
    ThreadManager();
};

}

void* operator_new(unsigned int size);
void __cdecl _invalid_parameter_noinfo();
void* __cdecl memset(void* dst, int value, unsigned int count);
extern void* DAT_00C2B594;

// FUNCTION: 0x004BE090
Multithreading::ThreadManager::ThreadManager()
    : ThreadManager_data(0), taskQueues(0), list(0), event(0, 1) {
    Multithreading::TaskQueueVector* tq = &taskQueues;
    event.flag64 = 0;
    event.flag65 = 0;
    Multithreading::TaskQueue* local14;
    local14 = new Multithreading::TaskQueue();
    tq->push_back(local14);
    void** dst = (void**)&taskQueues.pad0[4];
    memset(dst, 0, 0x2c);
    void** puVar2 = (void**)tq->last;
    int count = 0;
    if (puVar2 == 0 || (count = ((int)tq->end - (int)puVar2) >> 2) == 0) {
        puVar2 = (void**)&DAT_00C2B594;
    } else {
        if (!((unsigned int)count > 0)) _invalid_parameter_noinfo();
        puVar2 = (void**)tq->last;
    }
    *dst = *puVar2;
}
