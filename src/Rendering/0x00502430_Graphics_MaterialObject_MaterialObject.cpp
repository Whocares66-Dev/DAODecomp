// the old SynchSafePointerList stand-ins until this unit's target-class views leave fake std (dev/2026-11-24-cluster-SP.md)
#define DAO_SSPL_LEGACY
#include "Math/VectorUA4f.h"
#include "Graphics/MaterialTextureDeclaration.h"
#include "Graphics/IMemoryFootprint.h"
#include "ResourceHandle.h"

// The map header embeds the owning form of the resource handle.
#define ResourceHandle TextureResourceHandle
#define wstring wstring_unused_
#include <vector>
#include "Graphics/TextureParameterMap.h"
#undef wstring
#undef ResourceHandle

// Keep the list header's reduced declarations local to its layout.
#include "Multithreading/ScopedLock.h"
#define vector HolderVector
#define Mutex PointerListMutex
#include "Multithreading/SynchSafePointerListBase.h"
#undef Mutex
#undef vector
#define vector PointerListVector
#define SynchSafePointerListBase PointerListLayout
#define SynchSafePointer AssignableSynchSafePointer
#include "Multithreading/SynchSafePointerList.h"
#undef SynchSafePointer
#undef SynchSafePointerListBase
#undef vector



template<> void std::vector<void*>::_Tidy();
template<> void std::vector<Graphics::MaterialTextureDeclaration>::_Tidy();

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
        reinterpret_cast<std::vector<void*>*>(&defaultValue)->~vector();
        erase(TreeIter(this, *(void**)head), TreeIter(this, head));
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

struct Vec4Map : std::map<unsigned int, Math::VectorUA4f> {
    unsigned int key;
    Math::VectorUA4f v;
};
struct FloatMap : std::map<unsigned int, float> { unsigned int key; float v; };
struct SoundMap : std::map<unsigned int, unsigned int> { unsigned int key; unsigned v; };
struct MatrixMap : std::map<unsigned int, void*> { unsigned int key; void* v; };

class MaterialObject : public Multithreading::SynchSafePointerList<MaterialObject>, public IMemoryFootprint {
public:
    virtual ~MaterialObject();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void CollectResourceFootprint(void* collector);
    void ClearParameters();
    static int s_instanceCount;

    TextureResourceHandle handle;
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



