#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
#include "Graphics/MaterialTextureDeclaration.h"  // verified class header (tools/adopt.py)
#define wstring wstring_unused_
#include <map>
#undef wstring

namespace std {

template <class T>
class vector {
public:
    void* first;
    void* last;
    void* end;
    int pad;
    void _Tidy();
    ~vector() { _Tidy(); }
};
template <>
class vector<void*> {
public:
    void* first;
    void* last;
    void* end;
    int pad;
    void _Tidy();
};
}

namespace Multithreading {
template<class T>
class SynchSafePointer {
public:
    void Release();
    ~SynchSafePointer() { Release(); }
    int pad[2];
};

class SynchSafePointerListBase {
public:
    SynchSafePointerListBase();
    virtual ~SynchSafePointerListBase();
    virtual bool IsUnreferenced();
    int pad[11];
};

template <class T>
class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    virtual ~SynchSafePointerList();
};
}

struct ResourceHandle {
    Multithreading::SynchSafePointer<int> ptr;
};

namespace Math {

}
namespace ECBase {
template<class T> struct ECDynArray {
    std::vector<void*> v;

};
}

struct TreeIter {
    void* tree;
    void* node;
    TreeIter(void* n, void* t) : tree(t), node(n) {}
};

template<class K, class V>
struct Map;

template<>
struct Map<unsigned int, ECBase::ECDynArray<Math::VectorUA4f> > {
    int unk0;
    void* head;
    int size;
    unsigned int key;
    ECBase::ECDynArray<Math::VectorUA4f> defaultValue;
    TreeIter erase(TreeIter first, TreeIter last);
    __forceinline ~Map() throw() {
        defaultValue.v._Tidy();
        erase(TreeIter(*(void**)head, this), TreeIter(head, this));
        void* p = head;
        ::operator delete(p);
        head = 0;
        size = 0;
    }
};

namespace Graphics {

struct Vec4ArrayMap : std::map<unsigned int, ECBase::ECDynArray<Math::VectorUA4f> > {
    unsigned int key;
    ECBase::ECDynArray<Math::VectorUA4f> defaultValue;
    __forceinline ~Vec4ArrayMap() throw() {}
};

class TextureParameterMap {
public:
    int pad[6];
    ~TextureParameterMap();
};



struct Vec4Map : std::map<unsigned int, Math::VectorUA4f> {
    unsigned int key;
    Math::VectorUA4f v;
};
struct FloatMap : std::map<unsigned int, float> { unsigned int key; float v; };
struct SoundMap : std::map<unsigned int, unsigned int> { unsigned int key; unsigned v; };
struct MatrixMap : std::map<unsigned int, void*> { unsigned int key; void* v; };

class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

class MaterialObject : public Multithreading::SynchSafePointerList<MaterialObject>, public IMemoryFootprint {
public:
    virtual ~MaterialObject();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void CollectResourceFootprint(void* collector);
    void ClearParameters();
    static int s_instanceCount;

    ResourceHandle handle;
    int pad10[3];
    std::wstring w1C;
    std::wstring w38;
    std::wstring w54;
    int unk70;
    int unk74;
    TextureParameterMap textureDefaults;
    Map<unsigned int, ECBase::ECDynArray<Math::VectorUA4f> > vector4ArrayDefaults;
    Vec4Map vector4Defaults;
    FloatMap floatDefaults;
    SoundMap soundTypeDefaults;
    MatrixMap matrixDefaults;
    std::vector<MaterialTextureDeclaration> declaredTextures;
};
}

int Graphics::MaterialObject::s_instanceCount;

// FUNCTION: 0x00502430
Graphics::MaterialObject::~MaterialObject()
{
    ClearParameters();
    --s_instanceCount;
}



