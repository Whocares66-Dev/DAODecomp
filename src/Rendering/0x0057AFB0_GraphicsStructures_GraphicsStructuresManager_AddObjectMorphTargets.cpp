// Candidate for 0x0057AFB0 GraphicsStructures::GraphicsStructuresManager::AddObjectMorphTargets.

namespace Graphics {
class IObjectIface {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
    virtual void vfA0(); virtual void vfA4(); virtual void vfA8(); virtual void vfAC();
    virtual void vfB0(); virtual void vfB4(); virtual void vfB8(); virtual void vfBC();
    virtual void vfC0(); virtual void vfC4(); virtual void vfC8(); virtual void vfCC();
    virtual unsigned char vfD0(void* preset, int flag);
    virtual void vfD4(); virtual void vfD8(); virtual void vfDC();
    virtual void vfE0();
    virtual void* vfE4();
};

class GraphicsDevice {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
    virtual void vfA0(); virtual void vfA4(); virtual void vfA8(); virtual void vfAC();
    virtual void vfB0(); virtual void vfB4(); virtual void vfB8(); virtual void vfBC();
    virtual void vfC0(); virtual void vfC4(); virtual void vfC8(); virtual void vfCC();
    virtual void vfD0(); virtual void vfD4(); virtual void vfD8(); virtual void vfDC();
    virtual void vfE0(); virtual void vfE4(); virtual void vfE8(); virtual void vfEC();
    virtual void vfF0(); virtual void vfF4();
    virtual unsigned char vfF8();
};
}

extern Graphics::GraphicsDevice* g_graphics;

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    void* target;
    SynchSafePointer(void* p);
    void MakeWeak();
    bool operator==(const SynchSafePointer& other) const;
    ~SynchSafePointer();
    int unk4;
};

class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
private:
    int unk0;
    int unk4;
};

class SynchSafeDeleteQueue {
public:
    static SynchSafeDeleteQueue* Get();
    void DeleteUnreferenced(bool b);
};
}

namespace ECBase {
class ECString {
public:
    bool operator==(const ECString& other);
};
}

class Stub {
public:
    int GetDword_0x0();
};

class Core {
public:
    void* VectorBackOrDefault();
};

namespace std {
template<class T> class vector : public Core {
public:
    void push_back(void* v);
    int pad[4];
};
}

namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    char pad0[0x48];
    std::vector<Multithreading::SynchSafePointer<int> > list48;
    char pad1[0x88 - 0x48 - 16];
    int mutex88;

    unsigned char AddObjectMorphTargets(void* object8, void* preset, int flag);
};
}

// FUNCTION: 0x0057AFB0
unsigned char GraphicsStructures::GraphicsStructuresManager::AddObjectMorphTargets(void* object8, void* preset, int flag)
{
    if (!object8) return 0;
    {
        Graphics::IObjectIface* wrap = (Graphics::IObjectIface*)((char*)object8 - 8);
        Multithreading::SynchSafePointer<int> p(wrap->vfE4());
        if (p.target != 0) {
            p.MakeWeak();
        }
        unsigned char success = ((Graphics::IObjectIface*)object8)->vfD0(preset, flag);
        if (!success) {
            return 0;
        }
        if (!((Multithreading::SynchSafePointer<int>*)wrap->vfE4())->operator==(p)) {
            if (!g_graphics->vfF8() && p.target != 0) {
                int dwFirst = ((Stub*)wrap->vfE4())->GetDword_0x0();
                int dwSecond = ((Stub*)&p)->GetDword_0x0();
                dwSecond += 8;
                dwFirst += 8;
                if (((ECBase::ECString*)dwSecond)->operator==(*(ECBase::ECString*)dwFirst)) {
                    Multithreading::SynchSafeDeleteQueue::Get()->DeleteUnreferenced(true);
                }
            }
            {
                Multithreading::ScopedLock lock(&this->mutex88, false);
                lock.Lock(-1);
                void* ptr = wrap->vfE4();
                this->list48.push_back(ptr);
                ((Multithreading::SynchSafePointer<int>*)this->list48.VectorBackOrDefault())->MakeWeak();
            }
        }
        return *(int*)wrap->vfE4() != 0;
    }
}






