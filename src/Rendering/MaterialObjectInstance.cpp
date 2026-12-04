// The original translation unit of the object 0x00AD5360..0x00AD5B80 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics/MaterialParam.h"
#include "Graphics/MaterialObject.h"
#include "Graphics/Texture.h"
#include <intrin.h>
#include "Graphics/TextureParameterMap.h"
#include "Graphics/IMemoryFootprint.h"
#include "Graphics/MaterialTechnique.h"
#include "Graphics/MaterialParameterBlock.h"
#include "Graphics/MaterialObjectManager.h"
#include "Graphics/MaterialParameterNames.h"
#include <string.h>
#include "dao_vc8_intrin.h"
#include "Eclipse/IGraphicsInternal.h"
#include "ECBase/ECString.h"
#include "Math/VectorUA4f.h"
#include "Math/Matrix4x4f.h"
#include "TexManager/TextureManager.h"
#include <wchar.h>
#include "MaterialObjectRef.h"
#include "Graphics/MaterialState.h"
#include "Graphics/MaterialStateOverride.h"
#include "Graphics/MaterialPassStateArray.h"
#include "Multithreading/ScopedLock.h"
#include "Multithreading/SynchSafeDeleteQueue.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointerListBase.h"
#include "Multithreading/SynchSafePointer.h"

namespace
{
typedef Graphics::MaterialObjectInstance MaterialInstance;

typedef ECBase::ECDynArray<Math::VectorUA4f> Vector4Array;

} // namespace

template <>
__forceinline MaterialInstance::ParameterAccessByValue<Math::VectorUA4f>::ParameterAccessByValue(const void *src)
    : value(src)
{
}

template <>
__forceinline MaterialInstance::ParameterAccessByValue<Vector4Array>::ParameterAccessByValue(const void *src)
    : value(*static_cast<const Vector4Array *>(src))
{
}

template __declspec(noinline) void std::vector<Math::VectorUA4f>::resize(size_type);

#pragma intrinsic(_ReadWriteBarrier)

namespace Graphics
{
__forceinline bool AdvanceShaderInstance(MaterialObjectInstance *&p)
{
    MaterialObjectInstance *n = p->inst44;
    if (!n)
        return false;
    p = n;
    return true;
}

} // namespace Graphics

template __declspec(noinline) bool std::vector<Graphics::MaterialTextureDeclaration>::empty() const;

// The declarations' out-of-range element (destroyed by 0x00491460, the folded ~MaterialTextureDeclaration, which no
// unit defines under its name): instantiated where that destructor is defined.
extern template Graphics::MaterialTextureDeclaration
    ECBase::ECDynArray<Graphics::MaterialTextureDeclaration>::s_default;

// Built at startup (0x00ACEEA0..0x00ACEF00; atexit destructors 0x00AD58E0..0x00AD5910).
#pragma bss_seg(push, ".bss$mo0")

static ECBase::ECString s_transparentMaterialTag(L"Transparent");

#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$mo1")

static ECBase::ECString s_staticMaterialTag(L"Static");

#pragma bss_seg(push, ".bss$mo2")

static ECBase::ECString s_dynamicMaterialTag(L"Dynamic");

#pragma bss_seg(push, ".bss$mo3")

static ECBase::ECString s_emitterMaterialTag(L"Emitter");

// FUNCTION: 0x00ACEEA0 `dynamic initializer for 's_transparentMaterialTag''
// FUNCTION: 0x00AD58E0 `dynamic atexit destructor for 's_transparentMaterialTag''
// FUNCTION: 0x00ACEEC0 `dynamic initializer for 's_staticMaterialTag''
// FUNCTION: 0x00AD58F0 `dynamic atexit destructor for 's_staticMaterialTag''
// FUNCTION: 0x00ACEEE0 `dynamic initializer for 's_dynamicMaterialTag''
// FUNCTION: 0x00AD5900 `dynamic atexit destructor for 's_dynamicMaterialTag''
// FUNCTION: 0x00ACEF00 `dynamic initializer for 's_emitterMaterialTag''
// FUNCTION: 0x00AD5910 `dynamic atexit destructor for 's_emitterMaterialTag''

ECBase::ECString Graphics::MaterialObjectInstance::s_lightmapTextureParamName(L"mml_tLightmap");

ECBase::ECString DAT_00c303a4(L"mml_vLightmapOffsetAndScale");

template __declspec(noinline) void Map<unsigned int, void *>::Tree::_Mybase::clear();

int Graphics::MaterialObjectInstance::s_constructDestructCount;

extern Eclipse::IGraphicsInternal *g_graphics;

// From src/Rendering/0x004F25B0_Graphics_MaterialStateOverride_IsIdle.cpp

// The providers' virtuals: each instance folds with a shared body in the exe (Get: Stub::GetDword_0x4
// 0x00A222A0 by reference, Stub::GetAddress_0x4 0x006EF100 or Stub::GetAddress_0x10 0x00818630 by value;
// Set by reference: Stub::SetDword_0x4 0x00837BF0; unk0C: return true 0x004137C0 by reference, return false
// 0x005C5E80 by value). The by-value Sets are their own functions below.
template <class T, class A> void *MaterialInstance::ParameterValueProvider<T, A>::Get()
{
    return access.Get();
}

template <class T, class A> void MaterialInstance::ParameterValueProvider<T, A>::Set(const T *value)
{
    access.Set(value);
}

template <class T, class A> bool MaterialInstance::ParameterValueProvider<T, A>::IsReference()
{
    return A::IsReference();
}

// The memory scan calls the checked iterator increment out of line.
#pragma inline_depth(2)

template <class Tree> static __forceinline void CountProviderMemory(const Tree &tree, int *bytes, int entrySize)
{
    struct
    {
        typename Tree::const_iterator it;
        bool valid;
    } scan;
    if (tree.size() != 0)
    {
        scan.it = tree.begin();
        scan.valid = true;
        do
        {
            *bytes += entrySize;
            if (!scan.valid)
                break;
            ++scan.it;
        } while (scan.it != tree.end() && scan.valid);
    }
}

#pragma inline_depth()

template <> __declspec(noalias) void *&Map<unsigned int, void *>::FindValue(const unsigned int &key);

// folded in the exe with Stub::GetDword_0x0 (0x004621C0)
void *Graphics::MaterialPassStateArray::GetDword_0x0()
{
    return data;
}

ECBase::ECString Graphics::MaterialObjectInstance::s_fallbackMaterialObjectName(L"Default_Miss02");

// Built at startup (0x00ACEF80; atexit destructor 0x00AD5990).
#pragma bss_seg(push, ".bss$mo4")

static Multithreading::SynchSafePointer<Graphics::MaterialObject> s_defaultMaterialObjectHandle(0);

// FUNCTION: 0x00ACEF80 `dynamic initializer for 's_defaultMaterialObjectHandle''
// FUNCTION: 0x00AD5990 `dynamic atexit destructor for 's_defaultMaterialObjectHandle''
