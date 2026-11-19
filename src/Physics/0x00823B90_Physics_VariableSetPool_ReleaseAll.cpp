class NxMat34;

namespace Physics {
template<class T> class PhysicsNxActorVariableSet;
}

namespace std {
template<class T> struct vector {
    vector(unsigned int n = 0);
    ~vector();
    int pad[4];
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
    int head;
    T* first;
    T* last;
    T* end;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
};
}

namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive = false, int unused = 0);
    ~Mutex();
    int pad[2];
};
}

namespace Physics {
class VariableSetPool {
public:
    void Release(void **slot);
    void ReleaseAll();
private:
    std::vector<void*> unk00;
    ECBase::ECDynArray<PhysicsNxActorVariableSet<NxMat34>*> unk10;
    unsigned int unk20;
    Multithreading::Mutex mutex24;
};
}

// FUNCTION: 0x00823B90
void Physics::VariableSetPool::ReleaseAll()
{
    unsigned int i = 0;
    if (unk20 > 0) {
        do {
            PhysicsNxActorVariableSet<NxMat34>** ref;
            if (i < unk10.size()) {
                ref = unk10.first + i;
            } else {
                ref = &ECBase::ECDynArray<PhysicsNxActorVariableSet<NxMat34>*>::s_default;
            }
            Release((void**)ref);
            ++i;
        } while (i < unk20);
    }
    unk20 = 0;
}
