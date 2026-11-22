// best attempt, score 4 (0 = match), GPT-6.1 Sol (Codex): Score 4: all 215 bytes match, zero differing bytes. Check 5 fixed both remaining blocks by using ECDynArray::AtOrDefault calling the inline bounds-checked operator[] with if (!(i < size())) _invalid_parameter_noinfo(), then removing volatile from a6. The redundant inner check vanishes but yields the exact mov eax,ecx and virtual-dispatch scheduling. Check 8 preserves zero byte differences with Object* owner and ObjectNode* return/child. Full virtual declarations and extra barriers did not help. Tried an explicitly __cdecl constructor: VC8 warns C4166 (illegal calling convention), ignores it, and emits a thiscall with two pushes instead of the required cdecl three-stack-argument factory. NAME: 0x005B0AE0 GraphicsStructures::ObjectNodeEmitterTarget::ObjectNodeEmitterTarget cannot be right because the already matched implementation is the free cdecl placement factory CreateObjectNodeEmitterTarget(mem, owner, blueprint), returning the placement-new result; C++ cannot truthfully name that free factory as a constructor. Per AGENTS.md zero-byte-difference NAME rule, stopped with naming blocker instead of fabricating a declaration.
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
    void* proxy;
    T* first;
    T* last;
    static T s_default;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    T& operator[](unsigned i) {
        // The checked accessor inlines inside the fallback accessor.
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    T& AtOrDefault(unsigned i) {
        if (first == 0 || i >= size()) return s_default;
        return (*this)[i];
    }
};
}
namespace GraphicsStructures {

class Object {
public:
    void SetForceUpdate(bool force);
};

class ObjectNode {
public:
    int pad0[0x178 / 4];
    unsigned char instantiated;
    void AddChild(ObjectNode* child);
};

class ObjectNodeBlueprint {
public:
    virtual ~ObjectNodeBlueprint();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual ObjectNode* Instantiate(void** cursor, void* a2, Object* owner, void* a4, void* a5, void* a6);
    void InitNode(void* owner, void* a, void* node, void* b);
    int pad4[(0xF8 - 4) / 4];
    ECBase::ECDynArray<ObjectNodeBlueprint*> children;
};

class ObjectNodeEmitterTargetBlueprint : public ObjectNodeBlueprint {
public:
    virtual ~ObjectNodeEmitterTargetBlueprint();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual ObjectNode* Instantiate(void** cursor, void* a2, Object* owner, void* a4, void* a5, void* a6);
};

}

namespace GraphicsStructures { class ObjectNodeEmitterTarget { public: static void* __cdecl Create(void* mem, void* owner, void* blueprint); }; }

// FUNCTION: 0x005B0B80
GraphicsStructures::ObjectNode* GraphicsStructures::ObjectNodeEmitterTargetBlueprint::Instantiate(void** cursor, void* a2, Object* owner, void* a4, void* a5, void* a6)
{
    ObjectNode* node = (ObjectNode*)ObjectNodeEmitterTarget::Create(*cursor, owner, this);
    
    *cursor = (char*)*cursor + 400;
    InitNode(owner, a2, node, a6);
    node->instantiated = 1;
    owner->SetForceUpdate(true);
    unsigned count = children.size();
    for (unsigned i = 0; i < count; ++i) {
            ObjectNode* child = children.AtOrDefault(i)->Instantiate(cursor, a2, owner, a4, a5, a6);
            if (child != 0) {
                node->AddChild(child);
            }
    }
    return node;
}

