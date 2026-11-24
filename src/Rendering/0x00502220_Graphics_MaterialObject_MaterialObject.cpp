// the old SynchSafePointerList stand-ins until this unit's target-class views leave fake std (dev/2026-11-24-cluster-SP.md)
#define DAO_SSPL_LEGACY
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
// These headers carry independent partial declarations of the same dependencies.
#define Multithreading PointerListBaseLayout
#define std PointerListBaseStorage
#include "Multithreading/SynchSafePointerListBase.h"
#undef std
#undef Multithreading
#include "Multithreading/ScopedLock.h"
#define std PointerListStorage
#define SynchSafePointer PointerListAssignment
  // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointerList.h"  // verified class header (tools/adopt.py)
#undef SynchSafePointer
#undef std
#include <vector>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
#include "Graphics/TextureParameterMap.h"  // verified class header (tools/adopt.py)
typedef char CheckPointerListBaseSize[sizeof(Multithreading::SynchSafePointerListBase) == sizeof(PointerListBaseLayout::SynchSafePointerListBase) ? 1 : -1];
namespace Math { struct Vector4f { Vector4f() {} Vector4f(const Vector4f&); float v[4]; }; }

namespace std {
template<> basic_string<wchar_t>::basic_string();
template<> basic_string<wchar_t>::~basic_string();
template<> vector<Math::Vector4f>::vector(size_type);
}
template<class K, class V> struct Map;
template<> struct Map<unsigned int, ECBase::ECDynArray<Math::VectorUA4f> > { Map(std::vector<Math::Vector4f>); ~Map(); int pad[8]; };
template<> struct Map<unsigned int, Math::VectorUA4f> { Map(Math::Vector4f); ~Map(); int pad[8]; };
template<class V> struct SimpleMap { std::map<unsigned int,V> tree; int key; V value; SimpleMap() : value() {} };
namespace Graphics {

struct MaterialTextureRequest { int pad[8]; };
}
namespace ECBase {
template<> class ECDynArray<Graphics::MaterialTextureRequest> {
public:
    ECDynArray(unsigned);
    ~ECDynArray();
    std::vector<Graphics::MaterialTextureRequest> items;
};
}
namespace Graphics {
class MaterialObject : public Multithreading::SynchSafePointerList<MaterialObject>, public IMemoryFootprint {
public:
 MaterialObject(void*); virtual ~MaterialObject(); virtual void GetMemoryFootprint(int*,int*); virtual void CollectResourceFootprint(void*);
 static unsigned s_nextId, s_instanceCount;
 Multithreading::SynchSafePointer<int> handle; unsigned char field10; unsigned field14; int field18;
 std::wstring w1C,w38,w54; unsigned materialId, unk74; TextureParameterMap textureDefaults;
 Map<unsigned int, ECBase::ECDynArray<Math::VectorUA4f> > vector4ArrayDefaults;
 Map<unsigned int, Math::VectorUA4f> vector4Defaults;
 SimpleMap<float> floatDefaults; SimpleMap<unsigned> soundTypeDefaults; SimpleMap<void*> matrixDefaults;
 ECBase::ECDynArray<MaterialTextureRequest> declaredTextures; unsigned field11C;
};
}
// FUNCTION: 0x00502220
Graphics::MaterialObject::MaterialObject(void* resource_context)
 : handle(0), field14(0), field18(-1), textureDefaults(0),
 vector4ArrayDefaults(std::vector<Math::Vector4f>(0)), vector4Defaults(Math::Vector4f()), declaredTextures(0)
{
 materialId = (unsigned)resource_context;
 ((General::SafePointer*)&handle)->Assign(0);
 field10 = 1;
 field11C = s_nextId;
 ++s_nextId;
 ++s_instanceCount;
}


