
namespace GraphicsStructures {
class ObjectNodeUsePointBlueprint {
public:
    int GetNodeSize();
};
}

// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4: all 214 bytes match; only reference name differs. NAME: 0x005B0650 GraphicsStructures::ObjectNodeSnaptoPoint::ObjectNodeSnaptoPoint cannot be right because the callee is a cdecl placement factory taking three stack arguments and returning a pointer; C++ constructors cannot have that signature. The already matched callee is declared ObjectNodeSnaptoPoint::Create.
// best attempt, score 4 (0 = match), GPT-6.1 Sol (Codex): Score 4: all 214 bytes match, no byte offsets differ. Breakthrough on check 9: ECDynArray AtOrDefault must call an inline bounds-checked operator[] with if (!(i < size())) _invalid_parameter_noinfo(); the redundant inner check is eliminated but fixes owner=ebp, index=ebx and the exact lookup instruction order. Tried direct/reference helpers, pointer types, index types, declaration order, vector inheritance, owner-slot reuse, for/do loops and early return. Typed final candidate also has zero byte differences. NAME: 0x005B05D0 GraphicsStructures::ObjectNodeSnaptoPoint::ObjectNodeSnaptoPoint cannot be right because the matched implementation is a static placement factory Create(where, owner, blueprint), returning the placement-new result; C++ cannot declare that static factory with a constructor name. Original extent is actually 214 bytes, checker recognizes this automatically.
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace GraphicsStructures {
class ObjectNodeBlueprint;
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
    int unk0;
    T* first;
    T* last;
    T* end;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    T& operator[](unsigned i) {
        // The redundant inner bounds check affects VC8 register allocation.
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    T& AtOrDefault(unsigned i) { if (first == 0 || i >= size()) return s_default; return (*this)[i]; }
};
}

namespace GraphicsStructures {

class ObjectNode {
public:
    char pad0[0x178];
    unsigned char instantiated;
    void AddChild(ObjectNode* child);
};

class ObjectNodeBlueprint;
class ObjectNodeSnaptoPoint : public ObjectNode {
public:
    static ObjectNodeSnaptoPoint* Create(void* where, void* owner, ObjectNodeBlueprint* blueprint);
};

class ObjectNodeBlueprint {
public:
    virtual ~ObjectNodeBlueprint();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual ObjectNode* Instantiate(char** arenaCursor, void* a, void* owner, void* b, int c, int* d);
    char pad4[0xF4];
    ECBase::ECDynArray<ObjectNodeBlueprint*> children;
    void InitNode(void* owner, void* a, ObjectNode* node, void* b);
};

class ObjectNodeSnaptoPointBlueprint : public ObjectNodeBlueprint {
public:
    virtual ObjectNode* Instantiate(char** arenaCursor, void* a, void* owner, void* b, int c, int* d);
};

}

namespace GraphicsStructures {
class ObjectNodeEmitterTargetBlueprint {
public:
    int GetNodeSize();
};
}

namespace GraphicsStructures {
class ObjectNodeWeapontrailBlueprint {
public:
    int GetNodeSize();
};
}

namespace GraphicsStructures {

class IRenderableNodeStandIn {
public:
    int pad0[16];
    char unk40;
    char unk41;
    char unk42;
    void UpdateBonePalette();
};

class ObjectNodeWeaponBase {
public:
    int pad0[0x60];
};

class ObjectNodeWeapontrail : public ObjectNodeWeaponBase, public IRenderableNodeStandIn {
public:
    void UpdateTrail();
};

// From src/Rendering/0x005B0580_GraphicsStructures_ObjectNodeUsePointBlueprint_GetNodeSize.cpp
// FUNCTION: 0x005B0580
int GraphicsStructures::ObjectNodeUsePointBlueprint::GetNodeSize()
{
    return 384;
}

// From src/Rendering/0x005B0800_GraphicsStructures_ObjectNodeSnaptoPointBlueprint_Instantiate.cpp
// FUNCTION: 0x005B0800
GraphicsStructures::ObjectNode* GraphicsStructures::ObjectNodeSnaptoPointBlueprint::Instantiate(char** arenaCursor, void* a, void* owner, void* b, int c, int* d)
{
    ObjectNode* node = ObjectNodeSnaptoPoint::Create(*arenaCursor, owner, this);
    *arenaCursor += 0x180;
    InitNode(owner, a, node, d);
    node->instantiated = 1;
    unsigned count = children.size();
    unsigned i = 0;
    if (count > 0) {
        do {
            ObjectNodeBlueprint* child = children.AtOrDefault(i);
            ObjectNode* sub = child->Instantiate(arenaCursor, a, owner, b, c, d);
            if (sub != 0) {
                node->AddChild(sub);
            }
            ++i;
        } while (i < count);
    }
    return node;
}

// From src/Rendering/0x005B0A90_GraphicsStructures_ObjectNodeEmitterTargetBlueprint_GetNodeSize.cpp
// FUNCTION: 0x005B0A90
int GraphicsStructures::ObjectNodeEmitterTargetBlueprint::GetNodeSize()
{
    return 400;
}

// From src/Rendering/0x005B0C60_GraphicsStructures_ObjectNodeWeapontrailBlueprint_GetNodeSize.cpp
// FUNCTION: 0x005B0C60
int GraphicsStructures::ObjectNodeWeapontrailBlueprint::GetNodeSize()
{
    return 480;
}

// From src/Rendering/0x005B1820_GraphicsStructures_ObjectNodeWeapontrail_UpdateBonePalette.cpp
// FUNCTION: 0x005B1820
void IRenderableNodeStandIn::UpdateBonePalette() {
    if (unk40 == 0 && unk42 == 0) {
        return;
    }
    static_cast<ObjectNodeWeapontrail&>(*this).UpdateTrail();
}

}
