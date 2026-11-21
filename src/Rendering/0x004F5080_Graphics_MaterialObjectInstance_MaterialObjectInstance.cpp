#include <string.h>
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    SynchSafePointer(void* object);
    SynchSafePointer(const SynchSafePointer& o);
    void Release();
    ~SynchSafePointer() { Release(); }
    int pad[2];
};
}

namespace std {
template<class T> struct vector {
    int unk0[4];
    vector(int n = 0);
    void _Tidy() throw();
    ~vector() throw();
};

struct _Tree {
    void* _Buynode();
};

template<class K, class V> struct map : public _Tree {
    struct Node {
        Node* left;
        Node* parent;
        Node* right;
        unsigned char pad0c[9];
        unsigned char isNil;
    };
    int unk0;
    Node* head;
    unsigned size;
    int unkC;
    V defaultValue;
    map() {
        head = (Node*)_Buynode();
        head->isNil = 1;
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
        defaultValue = 0;
    }
    ~map();
};
}

struct Stub { void SetDword_0x18(void* obj); };
namespace std { template<class A, class B> struct pair { A first; B second; pair() : first(0), second(0) {} }; }
namespace Graphics { class MaterialSemantic;
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

class TextureParameterMap {
public:
    TextureParameterMap(Multithreading::SynchSafePointer<int> handle_object);
    ~TextureParameterMap();
    int unk0[6];
};

class MaterialStateOverride {
public:
    MaterialStateOverride();
    ~MaterialStateOverride();
    int unk0[11];
};

struct Stub {
    void SetDword_0x18(void* obj);
};

class MaterialObjectInstance : public IMemoryFootprint {
public:
    Multithreading::SynchSafePointer<int> imf;   // +0x4
    int unkC;                                    // +0xc
    unsigned char unk10;                         // +0x10
    struct { int a,b,c,d,e,f; } unk14;                                // +0x14
    std::vector<unsigned int> vec2c;             // +0x2c
    std::pair<MaterialSemantic*, int> pair3c;                                   // +0x3c
                                   // +0x40
    int unk44;                                   // +0x44
    int unk48;                                   // +0x48
    TextureParameterMap textureParameters;       // +0x4c
    std::map<unsigned int, void*> vector4ArrayProviders; // +0x64
    std::map<unsigned int, void*> vector4Providers;      // +0x78
    std::map<unsigned int, void*> floatProviders;        // +0x8c
    std::map<unsigned int, void*> matrixProviders;       // +0xa0
    MaterialStateOverride stateOverride;         // +0xb4
    static int s_constructDestructCount;

    MaterialObjectInstance(const void* material_object);
    virtual ~MaterialObjectInstance();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void Render();
    virtual void VisitResources(void* sink);
    void SetMaterialObject(void* objectHandle);
};
}

Graphics::TextureParameterMap::TextureParameterMap(Multithreading::SynchSafePointer<int> handle_object)
{
}

int Graphics::MaterialObjectInstance::s_constructDestructCount;

// FUNCTION: 0x004F5080
Graphics::MaterialObjectInstance::MaterialObjectInstance(const void* material_object)
    : imf(0), unkC(0), unk10(1), vec2c(0), unk44(0), unk48(0),
      vector4ArrayProviders(), vector4Providers(), floatProviders(), matrixProviders(),
      textureParameters(Multithreading::SynchSafePointer<int>(0))
{
    SetMaterialObject((void*)material_object);
    ((::Stub*)&stateOverride)->SetDword_0x18(this);
    s_constructDestructCount = s_constructDestructCount + 1;
    memset(&unk14, 0, sizeof(unk14));
}


