namespace Multithreading {
class ScopedLock {
public:
    char unk0;
    void* mutex;
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
};
}

namespace std {
template <class T>
class vector {
public:
    bool empty();
    void* first;
    void* last;
    void* end;
};
}

namespace General {
class SafePointer {
public:
    void* Assign(void* target);
};
}

class Core {
public:
    template <class T>
    T* VectorBackOrDefault();
};

namespace Multithreading {
class SynchSafePointerListBase {
public:
    SynchSafePointerListBase();
    virtual ~SynchSafePointerListBase();
    virtual bool IsUnreferenced();
    std::vector<void*> list;
    unsigned int unk10;
    unsigned int unk14;
    int mutex[6];
};

template <class T>
class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    SynchSafePointerList();
    virtual ~SynchSafePointerList();
};
}

namespace Animation {
class AnimationTree;
}

// FUNCTION: 0x00812F70
template <class T>
Multithreading::SynchSafePointerList<T>::~SynchSafePointerList()
{
    Multithreading::SynchSafePointerList<T>* self = this;
    Multithreading::ScopedLock lock(&self->mutex, false);
    lock.Lock(-1);
    std::vector<void*>* v = &self->list;
    while (!v->empty()) {
        void** p = (void**)((Core*)v)->VectorBackOrDefault<void*>();
        ((General::SafePointer*)*p)->Assign(0);
        v = &self->list;
    }
}

void Instantiate_0x00812F70()
{
    Multithreading::SynchSafePointerList<Animation::AnimationTree> x;
}
