#include <map>
// The state header carries lightweight standard-library declarations and an
// unrelated client view of this class; keep those views separate from <map>.
#define pair MaterialStatePair
#define wstring MaterialStateString
#define MaterialObjectInstance MaterialStateInstanceClient
#include "Graphics/MaterialStateOverride.h"
#undef MaterialObjectInstance
#undef wstring
#undef pair
#include "Graphics/IMemoryFootprint.h"
#include "ResourceHandle.h"
#define ResourceHandle TextureResourceHandle
#include "Graphics/TextureParameterMap.h"
#undef ResourceHandle

namespace Graphics { class MaterialParameterBlock; }
namespace std {
template<class T> inline vector<T>::~vector() throw() { _Tidy(); }
template<> struct vector<Graphics::MaterialParameterBlock*> {
    int unk0;
    Graphics::MaterialParameterBlock** first;
    Graphics::MaterialParameterBlock** last;
    Graphics::MaterialParameterBlock** end;
    static Graphics::MaterialParameterBlock* s_default;
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
    unsigned size() const { return first ? static_cast<unsigned>(last - first) : 0; }
};
}
inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}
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
    std::vector<MaterialParameterBlock*> passBlocks;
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
