extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    void* proxy;
    T* first;
    T* last;
    static T s_default;

    unsigned size() const {
        return first == 0 ? 0 : (unsigned)(last - first);
    }
    T& operator[](unsigned i) {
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
class Object;
class ObjectNodeBoneBlueprint;

class ObjectNode {
public:
    int pad0[0x178 / 4];
    unsigned char instantiated;
    void AddChild(ObjectNode* child);
};

class ObjectNodeBone : public ObjectNode {
public:
    // A variadic constructor passes this on the stack under VC8's cdecl ABI.
    ObjectNodeBone(Object* owner, ObjectNodeBoneBlueprint* blueprint, ...) throw();
};

class Object {
public:
    void RegisterBoneNode(int index, ObjectNode* node);
};

class ObjectNodeBlueprint {
public:
    virtual ~ObjectNodeBlueprint();
    virtual void GetMemoryFootprint(int*, int*);
    virtual ObjectNode* Instantiate(int* arenaCursor, unsigned a, Object* owner,
                                    void* b, int c, int* d) = 0;
    char pad4[0xf8 - 4];
    ECBase::ECDynArray<ObjectNodeBlueprint*> children;
    void InitNode(void* owner, void* a, void* node, void* b);
};

class ObjectNodeBoneBlueprint : public ObjectNodeBlueprint {
public:
    int pad104[(0x130 - 0x104) / 4];
    int unk130;
    ObjectNode* Instantiate(int* arenaCursor, unsigned a, Object* owner,
                            void* b, int c, int* d);
};
}

// FUNCTION: 0x005B09A0
GraphicsStructures::ObjectNode* GraphicsStructures::ObjectNodeBoneBlueprint::Instantiate(
    int* arenaCursor, unsigned a, Object* owner, void* b, int c, int* d)
{
    Object* own = owner;
    int* cursor = arenaCursor;
    // VC8's explicit constructor expression denotes the constructed object.
    ObjectNode* node = &((ObjectNodeBone*)*cursor)->ObjectNodeBone::ObjectNodeBone(own, this);
    *cursor += 0x200;
    InitNode(own, (void*)a, node, d);
    node->instantiated = 1;
    if (unk130 >= 0) own->RegisterBoneNode(unk130, node);
    else own->RegisterBoneNode(-1, node);

    unsigned count = children.size();
    for (unsigned i = 0; i < count; ++i) {
        ObjectNode* child = children.AtOrDefault(i)->Instantiate(cursor, a, own, b, c, d);
        if (child) node->AddChild(child);
    }
    return node;
}
