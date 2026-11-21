extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Multithreading {
class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
    bool Unlock();
    int unk0;
    int unk4;
};

template<class T> class SynchSafePointer {
public:
    char pad[8];
};
}

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    int unk12;
    int size() const { return first == 0 ? 0 : (last - first); }
    __forceinline T& operator[](unsigned i) { if (!(i < (unsigned)size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline int* at(unsigned i, int* def) {
        if (first == 0 || i >= (unsigned)size()) return def;
        return (int*)&(*this)[i];
    }
    void erase_at(unsigned int index);
};
}

extern int DAT_00c31c1c;
namespace GraphicsStructures { class ObjectBlueprint; class Morph; }
namespace ECBase { template<class T> class ECDynArray { public: static T s_default; }; }

namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    void PurgeExpired();
    char pad0[0x48];
    std::vector<Multithreading::SynchSafePointer<Morph> > list48;
    std::vector<Multithreading::SynchSafePointer<int> > list58;
    std::vector<Multithreading::SynchSafePointer<ObjectBlueprint> > list68;
    std::vector<unsigned int> list78;
    int mutex88;
};
}

// FUNCTION: 0x0057ABC0
void GraphicsStructures::GraphicsStructuresManager::PurgeExpired()
{
    Multithreading::ScopedLock lock(&this->mutex88, false);
    lock.Lock(-1);

    unsigned int i = 0;
    while (i < (unsigned int)list58.size()) {
        int* p = list58.at(i, &DAT_00c31c1c);
        if (*p != 0) {
            i = i + 1;
        } else {
            list58.erase_at(i);
        }
    }

    i = 0;
    while (i < (unsigned int)list68.size()) {
        int* p = list68.at(i, (int*)&ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> >::s_default);
        if (*p != 0) {
            i = i + 1;
        } else {
            list68.erase_at(i);
        }
    }

    i = 0;
    while (i < (unsigned int)list48.size()) {
        int* p = list48.at(i, (int*)&ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::Morph> >::s_default);
        if (*p != 0) {
            i = i + 1;
        } else {
            list48.erase_at(i);
        }
    }

    lock.Unlock();
}
