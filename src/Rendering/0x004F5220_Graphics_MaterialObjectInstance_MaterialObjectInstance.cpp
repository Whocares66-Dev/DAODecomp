#include <map>
#include "Graphics/MaterialStateOverride.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics/IMemoryFootprint.h"
#include "ResourceHandle.h"
#define ResourceHandle TextureResourceHandle
#include "Graphics/TextureParameterMap.h"
#undef ResourceHandle

namespace Graphics { class MaterialParameterBlock; class MaterialPass; }
#include "ECBase/ECDynArray.h"
template<> __declspec(nothrow) void std::vector<Graphics::MaterialParameterBlock*>::_Tidy();  // 0x0046C760 (folded with vector<void*>), out of line in the exe
template<> inline ECBase::ECDynArray<Graphics::MaterialParameterBlock*>::~ECDynArray() {}  // the exe calls vector::_Tidy itself
struct InstanceHandle : ResourceHandle {
    ~InstanceHandle() { reinterpret_cast<Multithreading::SynchSafePointer<int>*>(this)->Release(); }
};

struct MaterialRangeEntry {
    unsigned char vertexStage;
    unsigned char floatFlag;
    unsigned slotOffset;
    unsigned startRegister;
    unsigned count;
};

template<> __declspec(nothrow) void std::vector<MaterialRangeEntry>::_Tidy();  // out of line in the exe

template<class K, class V> struct ProviderMap : std::map<K, V> {
    unsigned defaultKey;
    V defaultValue;
};

namespace Graphics {
class MaterialParameterBlock {
public:
    std::vector<MaterialRangeEntry> ranges;
    int unk10;
    MaterialPass* pass14;
};
extern MaterialParameterBlock* s_defaultParameterBlock;
class MaterialObjectInstance : public IMemoryFootprint {
public:
    virtual ~MaterialObjectInstance();
    virtual bool Render(void* a, void* b, void* c);
    virtual void VisitResources(void* sink);
    virtual void GetMemoryFootprint(int* systemBytes, int* otherBytes);

    static int s_constructDestructCount;
    void ClearParameters();

    InstanceHandle materialObject;
    MaterialSemantic* semantic;
    bool flag10;
    int pad14[6];
    ECBase::ECDynArray<MaterialParameterBlock*> passBlocks;
    MaterialSemantic* sem3c;
    int unk40;
    MaterialObjectInstance* inst44;
    int unk48;
    TextureParameterMap textureParameters;
    ProviderMap<unsigned int, void*> vector4ArrayProviders;
    ProviderMap<unsigned int, void*> vector4Providers;
    ProviderMap<unsigned int, void*> floatProviders;
    ProviderMap<unsigned int, void*> matrixProviders;
    MaterialStateOverride stateOverride;
};
}

// FUNCTION: 0x004F5220
Graphics::MaterialObjectInstance::~MaterialObjectInstance()
{
    ECBase::ECDynArray<MaterialParameterBlock*>* blocks = &passBlocks;
    int count;
    if (blocks->RawFirst() == 0)
        count = 0;
    else
        count = blocks->RawLast() - blocks->RawFirst();
    for (unsigned i = 0; i < static_cast<unsigned>(count); ++i) {
        unsigned bound = passBlocks.InlineSize();
        MaterialParameterBlock** slot = blocks->RawFirst();
        if (i < bound)
            slot += i;
        else
            slot = &ECBase::ECDynArray<MaterialParameterBlock*>::s_default;
        delete *slot;
    }
    ++s_constructDestructCount;
    ClearParameters();
}
