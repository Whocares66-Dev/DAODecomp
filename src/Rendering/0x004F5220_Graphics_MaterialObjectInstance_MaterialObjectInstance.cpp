namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
    unsigned size() const { return first ? static_cast<unsigned>(last - first) : 0; }
};

struct TreeIter {
    const void* container;
    void* node;

    TreeIter(const void* container, void* node) : container(container), node(node) {}
};

template<class T> struct _Tree {
    int unk0;
    struct Node {
        Node* left;
        Node* parent;
        Node* right;
    };
    Node* head;
    unsigned size;
    TreeIter erase(TreeIter first, TreeIter last);
    ~_Tree() {
        erase(TreeIter(this, head->left), TreeIter(this, head));
        delete head;
        head = 0;
        size = 0;
    }
};
template<class K, class V> struct map : public _Tree<K> {
    int unkC;
    V defaultValue;
};

}

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    int pad0[2];
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

struct ResourceHandle {
    Multithreading::SynchSafePointer<int> ptr;
};

struct MaterialRangeEntry {
    unsigned char vertexStage;
    unsigned char floatFlag;
    unsigned slotOffset;
    unsigned startRegister;
    unsigned count;
};

namespace Graphics {
class MaterialPass;
class MaterialParameterBlock {
public:
    std::vector<MaterialRangeEntry> ranges;
    int unk10;
    MaterialPass* pass14;
};

class TextureParameterMap {
public:
    int pad0[6];
    ~TextureParameterMap();
};

class MaterialStateOverride {
public:
    int pad0[11];
    ~MaterialStateOverride();
};

class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

class MaterialSemantic;
class MaterialObjectInstance : public IMemoryFootprint {
public:
    virtual ~MaterialObjectInstance();
    virtual bool Render(void* a, void* b, void* c);
    virtual void VisitResources(void* sink);
    virtual void GetMemoryFootprint(int* systemBytes, int* otherBytes);

    static int s_constructDestructCount;
    void ClearParameters();

    ResourceHandle materialObject;
    MaterialSemantic* semantic;
    bool flag10;
    int pad14[6];
    std::vector<MaterialParameterBlock*> passBlocks;
    MaterialSemantic* sem3c;
    int unk40;
    MaterialObjectInstance* inst44;
    int unk48;
    TextureParameterMap textureParameters;
    std::map<unsigned int, void*> vector4ArrayProviders;
    std::map<unsigned int, void*> vector4Providers;
    std::map<unsigned int, void*> floatProviders;
    std::map<unsigned int, void*> matrixProviders;
    MaterialStateOverride stateOverride;
};
}

// FUNCTION: 0x004F5220
Graphics::MaterialObjectInstance::~MaterialObjectInstance()
{
    std::vector<MaterialParameterBlock*>* blocks = &passBlocks;
    int count;
    if (blocks->first == 0)
        count = 0;
    else
        count = blocks->last - blocks->first;

    for (unsigned i = 0; i < static_cast<unsigned>(count); ++i) {
        unsigned bound = passBlocks.size();
        MaterialParameterBlock** slot = blocks->first;
        if (i < bound)
            slot += i;
        else
            slot = &std::vector<MaterialParameterBlock*>::s_default;
        delete *slot;
    }
    ++s_constructDestructCount;
    ClearParameters();
}
