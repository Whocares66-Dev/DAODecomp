// best attempt, score 4 (0 = match), GPT-6.2 Astra (Codex): NAME: 0x00A67B00 ModelDeleteTask::Queue cannot be right because all five callers pass their AnimModelLods receiver in ECX, and its constructor places LodOwner* at offset zero, incompatible with the ModelDeleteTask vptr. All 139 bytes match, score 4, sole name error at relocation +0x46. A scoped integer-map find result, checked iterator, by-value erase, and read barrier at currentModel reproduce all instructions. Using the filed static stdcall Queue, including its exact body or an inline forwarding member, drops mov ecx,edi at +0x43. A nonstatic AnimModelLods::Queue reproduces the call and register allocation. Confirmed call sites at 0xA67D35, 0xA67E72, 0xA67F7A, 0xA67FF6, 0xA68071, 0xA68750 and 0xA68B11.
#include <intrin.h>
#include <utility>

extern "C" void __cdecl _invalid_parameter_noinfo();

class ILodRecycler {
public:
    virtual ~ILodRecycler();
    virtual bool AcquireObject(unsigned int level, unsigned int id) = 0;
    virtual void ReleaseObject(unsigned int level, unsigned int id) = 0;
    static ILodRecycler* s_instance;
};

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

class ModelDeleteTask {
public:
    typedef Map<int, AnimModelBase*> ModelMap;

    LodOwner* owner;
    AnimModelBase* currentModel;
    AnimModelBase* pendingModel;
    char padC[0x14];
    ModelMap models;

    // All five callers pass their AnimModelLods pointer in ECX. The address library labels
    // 0x00A67B00 as ModelDeleteTask::Queue.
    void Queue(AnimModelBase* model);
    void FUN_00A67CF0(int level);
};

// Drops the cached model for this level and tells the recycler which object released it.
// FUNCTION: 0x00A67CF0
void ModelDeleteTask::FUN_00A67CF0(int level)
{
    ModelMap::iterator position;
    {
        ModelMap::FindResult entry = models.TryFind(level);
        if (entry.found != true)
            return;
        position = entry.position;
    }
    Queue(position->second);
    models.erase(position);

    ILodRecycler* recycler = ILodRecycler::s_instance;
    if (recycler && currentModel) {
        // The original reads currentModel again for the virtual call.
        _ReadBarrier();
        recycler->ReleaseObject(level, currentModel->vf3c());
    }
}
