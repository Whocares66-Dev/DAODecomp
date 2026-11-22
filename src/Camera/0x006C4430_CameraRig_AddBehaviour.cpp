#include "CameraRigBehaviour.h"
#include "ChunkPool.h"  // verified class header (tools/adopt.py)

extern "C" __declspec(noalias) void __cdecl _invalid_parameter_noinfo();

namespace std {
template<> class vector<CameraRigBehaviour*> {
    typedef CameraRigBehaviour* T;
public:
    int unk0;
    T* first;
    T* last;
    T* end;

    struct iterator {
        vector* owner;
        T* ptr;

        iterator(vector* v, T* p) : owner(v), ptr(p) {
            if (v->first > p)
                _invalid_parameter_noinfo();
        }
    };

    __declspec(noalias) iterator insert(iterator where, const T& value);

    unsigned int size() const {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }

    unsigned int capacity() const {
        return first == 0 ? 0 : (unsigned int)(end - first);
    }

    T& operator[](unsigned int i) {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }

    static __forceinline T* fill(T* p, const T& value) {
        *p = value;
        return p + 1;
    }

    void push_back(const T& value) {
        if (size() < capacity())
            last = fill(last, value);
        else
            insert(iterator(this, last), value);
    }
};
}

namespace ECBase {
template<> class ECDynArray<CameraRigBehaviour*> : public std::vector<CameraRigBehaviour*> {
    typedef CameraRigBehaviour* T;
public:
    static T s_default;

    T& At(unsigned int i) {
        if (i < size())
            return (*this)[i];
        return s_default;
    }

    __declspec(noalias) void RemoveAt(unsigned int);
    __declspec(noalias) void InsertAt(const T&, unsigned int);
};
}

class CameraRig {
public:
    int pad0[0xBC / 4];
    ChunkPool<160> behaviourPool;
    ECBase::ECDynArray<CameraRigBehaviour*> behaviours;

    unsigned int AddBehaviour(int kind, int key);
};

// FUNCTION: 0x006C4430
unsigned int CameraRig::AddBehaviour(int kind, int key) {
    static unsigned int s_behaviourChannelMasks[6] = {1, 2, 3, 2, 7, 4};
    ChunkPool<160>* pool = &behaviourPool;
    CameraRigBehaviour* acquired = (CameraRigBehaviour*)pool->AcquireAndInit();
    acquired->kind = kind;

    unsigned int index = 0;
    CameraRigBehaviour* const rec = acquired;
    rec->key = key;
    for (; index < behaviours.size(); ++index) {
        if (behaviours.At(index)->key == key) {
            if (s_behaviourChannelMasks[behaviours.At(index)->kind] & s_behaviourChannelMasks[kind]) {
                CameraRigBehaviour* removed = behaviours.At(index);
                behaviours.RemoveAt(index);
                pool->Release((unsigned int*)&removed);
            }
            behaviours.InsertAt(rec, index);
            return index;
        }

        if (behaviours.At(index)->key > key) {
            behaviours.InsertAt(rec, index);
            return index;
        }
    }

    behaviours.push_back(rec);
    return behaviours.size() - 1;
}
