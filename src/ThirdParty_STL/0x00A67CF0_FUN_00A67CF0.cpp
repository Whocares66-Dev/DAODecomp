#define _interlockedbittestandset dao_windows_bittestandset
#define _interlockedbittestandreset dao_windows_bittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include <intrin.h>
#include <utility>
#include "ILodRecycler.h"  // verified class header (tools/adopt.py)
#include "ModelDeleteTask.h"  // verified class header (tools/adopt.py)

extern "C" void __cdecl _invalid_parameter_noinfo();



class AnimModelBase {
public:
    virtual void vf00();
    virtual void vf04();
    virtual int vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual int vf1c();
    virtual int vf20();
    virtual void vf24();
    virtual int vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual int vf3c();
};

namespace std {
    template<class K, class V> class map {
    public:
        typedef pair<const K, V> value_type;

        struct Node {
            Node* left;
            Node* parent;
            Node* right;
            value_type value;
            unsigned char color;
            unsigned char isNil;
        };

        struct iterator {
            const map* container;
            Node* node;

            __forceinline value_type* operator->() const
            {
                if (!container)
                    _invalid_parameter_noinfo();
                if (node == container->head)
                    _invalid_parameter_noinfo();
                return &node->value;
            }
        };

        int unk0;
        Node* head;
        int size;
        int unkC;
        int unk10;

        iterator erase(iterator position);
    };
}

template<class K, class V> class Map : public std::map<K, V> {
public:
    struct FindResult {
        typename std::map<K, V>::iterator position;
        bool found;
    };

    FindResult TryFind(const K& level);
};

class LodOwner;

class AnimModelLods {
public:
    typedef Map<int, AnimModelBase*> ModelMap;

    LodOwner* owner;
    AnimModelBase* currentModel;
    AnimModelBase* pendingModel;
    char padC[0x14];
    ModelMap models;

    void FUN_00A67CF0(int level);
};

// Drops the cached model for this level and tells the recycler which object released it.
// FUNCTION: 0x00A67CF0
void AnimModelLods::FUN_00A67CF0(int level)
{
    ModelMap::iterator position;
    {
        ModelMap::FindResult entry = models.TryFind(level);
        if (entry.found != true)
            return;
        position = entry.position;
    }
    // The callers supply the LOD receiver in ECX alongside the stack argument.
    typedef void (__thiscall *QueueWithReceiver)(AnimModelLods*, void*);
    reinterpret_cast<QueueWithReceiver>(&ModelDeleteTask::Queue)(this, position->second);
    models.erase(position);

    ILodRecycler* recycler = ILodRecycler::s_instance;
    if (recycler && currentModel) {
        // The original reads currentModel again for the virtual call.
        _ReadBarrier();
        recycler->ReleaseObject(level, currentModel->vf3c());
    }
}
