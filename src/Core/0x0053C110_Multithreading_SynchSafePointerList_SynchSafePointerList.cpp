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

class Core {
public:
    template <class T>
    T* VectorBackOrDefault();
};

namespace General {
class SafePointer {
public:
    void* Assign(void* target);
};
}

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

namespace Graphics {
class Texture;
}

// FUNCTION: 0x0053C110
template <>
Multithreading::SynchSafePointerList<Graphics::Texture>::~SynchSafePointerList()
{
    Multithreading::SynchSafePointerList<Graphics::Texture>* self = this;
    Multithreading::ScopedLock lock(&self->mutex, false);
    lock.Lock(-1);
    std::vector<void*>* v = &self->list;
    while (!v->empty()) {
        (*(General::SafePointer**)((Core*)v)->VectorBackOrDefault<void*>())->Assign(0);
        v = &self->list;
    }
}
