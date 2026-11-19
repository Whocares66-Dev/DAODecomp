namespace Multithreading {
class SynchSafePointer {
public:
    void Release();
    ~SynchSafePointer() { Release(); }
private:
    int unk0[2];
};
}

namespace Graphics {
class MaterialObjectInstance {
public:
    void SetMaterialObject(void* objectHandle);
};
class MaterialObjectManager {
public:
    Multithreading::SynchSafePointer GetObject(void* name);
    static MaterialObjectManager* Get();
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    int size() const { return begin == 0 ? 0 : ((int)((char*)end - (char*)begin) >> 2); }
    static T s_default;
    T* begin;
    T* end;
    int unk8;
};
}

class GraphicsStructures {
public:
    class ObjectNode {
    public:
        char pad0[0x14];
        ECBase::ECDynArray<ObjectNode*> children;
        int pad1[(0x150 - 0x20) / 4];
        Graphics::MaterialObjectInstance* material;
    };
    static void __cdecl SetNodeTreeMaterial(void* node, void* materialName);
};

// FUNCTION: 0x00556250
void __cdecl GraphicsStructures::SetNodeTreeMaterial(void* node, void* materialName)
{
    ObjectNode* n = (ObjectNode*)node;
    Graphics::MaterialObjectInstance* mat = n->material;
    if (mat != 0) {
        Graphics::MaterialObjectManager* mgr = Graphics::MaterialObjectManager::Get();
        Multithreading::SynchSafePointer local = mgr->GetObject(materialName);
        n->material->SetMaterialObject(&local);
    }
    unsigned int i = 0;
    for (; i < (unsigned int)n->children.size(); ++i) {
        ObjectNode*& child = (i < (unsigned int)n->children.size())
            ? n->children.begin[i]
            : ECBase::ECDynArray<ObjectNode*>::s_default;
        SetNodeTreeMaterial(child, materialName);
    }
}
