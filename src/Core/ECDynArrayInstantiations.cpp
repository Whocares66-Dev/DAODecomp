// The original translation unit of the object 0x004F2810..0x004F4D90 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "AddInRecord.h"
#include "Conversation.h"
#include "HttpManager.h"
#include "LockerUploadRequest.h"
#include "LockerDownloadRequest.h"
#include "Offer.h"
#include "OfferTag.h"
#include <vector>
#include "PrereqItem.h"
#include <string>
#include "AddInItem.h"
#include "ECBase/ECString.h"
#include "PRCDownloadingContent.h"
#include "Math/VectorUA4f.h"

// From src/Conversation/0x007D38B0_EC_Cutscene_VectorBackOrDefault.cpp
void __cdecl _invalid_parameter_noinfo();

namespace Multithreading
{
class Thread;

}

namespace ECBase
{
template <class T> class ECDynArray;

// Checked iterator in the shape of the sibling 0x00814460 / 0x008143F0
// (_SECURE_SCL style)
template <class T> struct CheckedDynIter
{
    const ECDynArray<T> *_Mycont;
    T *_Myptr;

    __forceinline CheckedDynIter(T *p, const ECDynArray<T> *c)
    {
        if (!(c != 0 && (T *)c->first <= p && p <= (T *)c->last))
        {
            _invalid_parameter_noinfo();
        }
        _Mycont = c;
        _Myptr = p;
    }

    __forceinline CheckedDynIter operator-(int off) const
    {
        CheckedDynIter tmp = *this;
        if (!(tmp._Mycont != 0))
        {
            _invalid_parameter_noinfo();
        }
        if (!(tmp._Myptr - off <= (T *)tmp._Mycont->last && tmp._Myptr - off >= (T *)tmp._Mycont->first))
        {
            _invalid_parameter_noinfo();
        }
        tmp._Myptr -= off;
        return tmp;
    }

    T &operator*() const
    {
        if (!(_Mycont != 0))
        {
            _invalid_parameter_noinfo();
        }
        if (!(_Myptr < (T *)_Mycont->last))
        {
            _invalid_parameter_noinfo();
        }
        return *_Myptr;
    }
};

} // namespace ECBase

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
#include "Math/Matrix4x4f.h"
#include "TexManager/TextureManager.h"
#include <wchar.h>
#include "MaterialObjectRef.h"
#include "Graphics/MaterialState.h"
#include "Graphics/MaterialStateOverride.h"
#include "Graphics/MaterialPassStateArray.h"
#include "Multithreading/ScopedLock.h"
#include "Multithreading/SynchSafeDeleteQueue.h"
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

// From src/Core/0x00474F20_ECBase_ECDynArray_GetCount.cpp
// ECDynArray<unsigned char>::GetCount: VC8's size() out of line, one COMDAT per
// element type (as <AddInItem> 0x00479930).
// FUNCTION: 0x00474F20 ECBase::ECDynArray<unsigned char>::GetCount
template unsigned int ECBase::ECDynArray<unsigned char>::GetCount();

// From src/Core/0x004780F0_ECBase_ECDynArray_At.cpp
extern "C" void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x004780F0
template <> inline __declspec(noinline) void *ECBase::ECDynArray<OnlineRec24>::At(unsigned int index)
{
    if (index < size())
        return &(*this)[index];
    return &s_default;
}

extern __declspec(selectany) void *(ECBase::ECDynArray<OnlineRec24>::*const g_emit_OnlineRec24_At)(unsigned int) =
    &ECBase::ECDynArray<OnlineRec24>::At;

// FUNCTION: 0x00478140 ECBase::ECDynArray<AddInItem>::At
template void *ECBase::ECDynArray<AddInItem>::At(unsigned int n);

// From src/Core/0x004782A0_ECBase_ECDynArray_At.cpp
// ECDynArray<AddInRecord>::At, the header's template body instantiated here.

// FUNCTION: 0x004782A0 ECBase::ECDynArray<AddInRecord>::At
template void *ECBase::ECDynArray<AddInRecord>::At(unsigned int);

// From src/Core/0x00491DA0_ECBase_ECDynArray_At.cpp
// ECDynArray<LockerUploadRequest>::At, the header's At body (its default 0x00C2AFC8).
// FUNCTION: 0x00491DA0 ECBase::ECDynArray<LockerUploadRequest>::At
template void *ECBase::ECDynArray<LockerUploadRequest>::At(unsigned int);

// From src/Core/0x00491DE0_ECBase_ECDynArray_At.cpp
// FUNCTION: 0x00491DE0 ECBase::ECDynArray<LockerDownloadRequest>::At
template void *ECBase::ECDynArray<LockerDownloadRequest>::At(unsigned int n);

// FUNCTION: 0x00492AC0 ECBase::ECDynArray<LockerUploadRequest>::RemoveAt
template void ECBase::ECDynArray<LockerUploadRequest>::RemoveAt(unsigned int);

// FUNCTION: 0x00498440 ECBase::ECDynArray<Offer>::At
template <> inline __declspec(noinline) const void *ECBase::ECDynArray<Offer>::At(unsigned int n) const
{
    if (n < this->size())
        return &std::vector<Offer>::operator[](n);
    return &s_default;
}
extern __declspec(selectany) const void *(ECBase::ECDynArray<Offer>::*const g_emit_Offer_ConstAt)(unsigned int) const =
    &ECBase::ECDynArray<Offer>::At;

// From src/Core/0x0049BC70_ECBase_ECDynArray_RemoveAt.cpp
// FUNCTION: 0x0049BC70
template <> inline __declspec(noinline) void ECBase::ECDynArray<OfferTag>::RemoveAt(unsigned int index)
{
    if (index < size())
    {
        erase(begin() + index, begin() + index + 1);
    }
}

extern __declspec(selectany) void (ECBase::ECDynArray<OfferTag>::*const g_emit_OfferTag_RemoveAt)(unsigned int) =
    &ECBase::ECDynArray<OfferTag>::RemoveAt;

// FUNCTION: 0x0049C7E0 ECBase::ECDynArray<PrereqItem>::operator=
template ECBase::ECDynArray<PrereqItem> &ECBase::ECDynArray<PrereqItem>::operator=(
    const ECBase::ECDynArray<PrereqItem> &);

// FUNCTION: 0x0049C800 ECBase::ECDynArray<PRCItem>::operator=
template ECBase::ECDynArray<PRCItem> &ECBase::ECDynArray<PRCItem>::operator=(const ECBase::ECDynArray<PRCItem> &);

// From src/Core/0x0049DA50_ECBase_ECDynArray_Clear.cpp
// FUNCTION: 0x0049DA50
template <> inline __declspec(noinline) void ECBase::ECDynArray<Offer>::Clear(bool release)
{
    std::vector<Offer> &v = *(std::vector<Offer> *)this;
    if (release)
    {
        v.erase(v.begin(), v.end());
        std::vector<Offer> tmp;
        tmp.swap(v);
    }
    else
    {
        if (!v.empty())
        {
            v.resize(0);
        }
    }
}

extern __declspec(selectany) void (ECBase::ECDynArray<Offer>::*const g_emit_Offer_Clear)(bool) =
    &ECBase::ECDynArray<Offer>::Clear;

// FUNCTION: 0x004A29E0 ECBase::ECDynArray<AddInItem>::Clear
template void ECBase::ECDynArray<AddInItem>::Clear(bool);

namespace DADM
{
class ContentEntry;

}

// FUNCTION: 0x004A56F0 ECBase::ECDynArray<DADM::ContentEntry*>::At
template void *ECBase::ECDynArray<DADM::ContentEntry *>::At(unsigned int n);

namespace DADM
{
class MessageEntry;

}

// FUNCTION: 0x004A5720 ECBase::ECDynArray<DADM::MessageEntry*>::At
template void *ECBase::ECDynArray<DADM::MessageEntry *>::At(unsigned int n);

// FUNCTION: 0x004A62E0 ECBase::ECDynArray<unsigned int>::RemoveAt
template <> inline __declspec(noinline) void ECBase::ECDynArray<unsigned int>::RemoveAt(unsigned int index)
{
    if (index < this->size())
    {
        this->erase(this->begin() + index, this->begin() + index + 1);
    }
}

extern __declspec(selectany) void (ECBase::ECDynArray<unsigned int>::*const g_emit_UInt_RemoveAt)(unsigned int) =
    &ECBase::ECDynArray<unsigned int>::RemoveAt;

// From src/Core/0x004A68B0_ECBase_ECDynArray_Clear.cpp
// ECDynArray<ECBase::ECString>::Clear(bool) (the library's
// ECDynArray<std::wstring>), the header's template body instantiated here.

// FUNCTION: 0x004A68B0 ECBase::ECDynArray<ECBase::ECString>::Clear
template void ECBase::ECDynArray<ECBase::ECString>::Clear(bool);

// From src/Core/0x004A9810_ECBase_ECDynArray_At.cpp
// the installed-content list's (its default 0x00C2B330 is the one ContentManager's installed content uses)
class PRCInstalledContent;

// FUNCTION: 0x004A9810 ECBase::ECDynArray<PRCInstalledContent*>::At
template void *ECBase::ECDynArray<PRCInstalledContent *>::At(unsigned int n);

// FUNCTION: 0x004ABFB0 ECBase::ECDynArray<ECBase::ECString>::operator==
template bool ECBase::ECDynArray<ECBase::ECString>::operator==(const ECBase::ECDynArray<ECBase::ECString> &);

// FUNCTION: 0x004ABFD0 ECBase::ECDynArray<ECBase::ECString>::operator!=
template bool ECBase::ECDynArray<ECBase::ECString>::operator!=(const ECBase::ECDynArray<ECBase::ECString> &);

// FUNCTION: 0x004AC430 ECBase::ECDynArray<ECBase::ECString>::ECDynArray
template ECBase::ECDynArray<ECBase::ECString>::ECDynArray(const ECBase::ECDynArray<ECBase::ECString> &);

// From src/Core/0x004AC490_ECBase_ECDynArray_operator.cpp
// FUNCTION: 0x004AC490 ECBase::ECDynArray<ECBase::ECString>::operator=
template ECBase::ECDynArray<ECBase::ECString> &ECBase::ECDynArray<ECBase::ECString>::operator=(const ECDynArray &);

// FUNCTION: 0x004AC7F0 ECBase::ECDynArray<PRCDownloadingContent*>::DeleteAll
template <> inline __declspec(noinline) void ECBase::ECDynArray<PRCDownloadingContent *>::DeleteAll(bool freeStorage)
{
    unsigned int count = this->size();
    for (unsigned int i = 0; i < count; ++i)
    {
        delete ElementAt(i);
    }
    if (freeStorage)
    {
        this->clear();
        std::vector<PRCDownloadingContent *>().swap(*this);
    }
    else
    {
        this->resize(0, 0);
    }
}

extern __declspec(selectany) void (ECBase::ECDynArray<PRCDownloadingContent *>::*const g_emit_PRCDownloading_DeleteAll)(
    bool) = &ECBase::ECDynArray<PRCDownloadingContent *>::DeleteAll;

// From src/Core/0x004ACAC0_ECBase_ECDynArray_Reset.cpp
// FUNCTION: 0x004ACAC0 ECBase::ECDynArray<ECBase::ECString>::Reset
template void __cdecl ECBase::ECDynArray<ECBase::ECString>::Reset(int, void *);

// FUNCTION: 0x004ACB30 ECBase::ECDynArray<unsigned int>::Reset
template void __cdecl ECBase::ECDynArray<unsigned int>::Reset(int, void *);

// From src/Core/0x004E9640_Core_VectorRemoveValue.cpp
// FUNCTION: 0x004E9640 ECBase::ECDynArray<void*>::RemoveValue
template void ECBase::ECDynArray<void *>::RemoveValue(void *const &);

// Folded identically with 0x006352C0 (std::vector<void *>::~vector is inlined here).
template void ECBase::ECDynArray<void *>::DeleteAll(bool);

extern ECBase::ECString DAT_00c303a4;

extern Eclipse::IGraphicsInternal *g_graphics;

// FUNCTION: 0x004F2810
void Graphics::MaterialObjectInstance::SetSemanticOverride(void *mat, int clear)
{
    MaterialSemantic *s;
    int c;
    if (mat == 0)
    {
        c = 0;
        s = 0;
    }
    else
    {
        c = clear;
        s = (MaterialSemantic *)mat;
    }
    semanticOverride.second = c;
    semanticOverride.first = s;
}

// From
// src/Rendering/0x004F2830_Graphics_MaterialObjectInstance_SetInstanceOverride.cpp
// FUNCTION: 0x004F2830
void Graphics::MaterialObjectInstance::SetInstanceOverride(void *instance, int clearAfterRender)
{
    MaterialObjectInstance *p;
    int c;
    if (instance == 0)
    {
        c = 0;
        p = (MaterialObjectInstance *)instance;
    }
    else
    {
        c = clearAfterRender;
        p = (MaterialObjectInstance *)instance;
    }
    unk48 = c;
    inst44 = p;
}

// FUNCTION: 0x004F28A0 ECBase::ECDynArray<Math::VectorUA4f>::At
template void *ECBase::ECDynArray<Math::VectorUA4f>::At(unsigned int n);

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

// FUNCTION: 0x004F28E0 Graphics::MaterialObjectInstance::ParameterValueProvider<Math::VectorUA4f, Graphics::MaterialObjectInstance::ParameterAccessByValue<Math::VectorUA4f> >::ParameterValueProvider
template <>
__declspec(noinline) MaterialInstance::ParameterValueProvider<
    Math::VectorUA4f, MaterialInstance::ParameterAccessByValue<Math::VectorUA4f> >::ParameterValueProvider(const void
                                                                                                               *src)
    : access(src)
{
}

// FUNCTION: 0x004F2940 Graphics::MaterialObjectInstance::ParameterValueProvider<Math::VectorUA4f, Graphics::MaterialObjectInstance::ParameterAccessByValue<Math::VectorUA4f> >::Set
template <>
void MaterialInstance::ParameterValueProvider<
    Math::VectorUA4f, MaterialInstance::ParameterAccessByValue<Math::VectorUA4f> >::Set(const Math::VectorUA4f *value)
{
    access.value.Math::VectorUA4f::VectorUA4f(static_cast<const void *>(value));
}

// FUNCTION: 0x004F2950 Graphics::MaterialObjectInstance::ParameterValueProvider<float, Graphics::MaterialObjectInstance::ParameterAccessByValue<float> >::Set
template <>
void MaterialInstance::ParameterValueProvider<float, MaterialInstance::ParameterAccessByValue<float> >::Set(
    const float *value)
{
    access.value = *value;
}

// FUNCTION: 0x004F2960 Graphics::MaterialObjectInstance::ParameterValueProvider<Math::Matrix4x4f, Graphics::MaterialObjectInstance::ParameterAccessByValue<Math::Matrix4x4f> >::Set
template <>
void MaterialInstance::ParameterValueProvider<
    Math::Matrix4x4f, MaterialInstance::ParameterAccessByValue<Math::Matrix4x4f> >::Set(const Math::Matrix4x4f *value)
{
    access.value = *value;
}

// From
// src/Rendering/0x004F2990_Graphics_MaterialObjectInstance_HasTextureParameters.cpp
// FUNCTION: 0x004F2990
bool Graphics::MaterialObjectInstance::HasTextureParameters()
{
    return !materialObject.Get()->GetDeclaredTextures()->empty();
}

// From
// src/Rendering/0x004F29B0_Graphics_MaterialObjectInstance_CreateVector4Provider.cpp
// FUNCTION: 0x004F29B0
void *Graphics::MaterialObjectInstance::CreateVector4Provider(const void *value, bool byReference)
{
    if (byReference)
        return new ParameterValueProvider<Math::VectorUA4f, ParameterAccessByReference<Math::VectorUA4f> >(value);
    return new ParameterValueProvider<Math::VectorUA4f, ParameterAccessByValue<Math::VectorUA4f> >(value);
}

// From
// src/Rendering/0x004F2A50_Graphics_MaterialObjectInstance_CreateMatrixProvider.cpp
// FUNCTION: 0x004F2A50
void *Graphics::MaterialObjectInstance::CreateMatrixProvider(void *value, bool byReference)
{
    if (byReference)
        return new ParameterValueProvider<Math::Matrix4x4f, ParameterAccessByReference<Math::Matrix4x4f> >(value);
    return new ParameterValueProvider<Math::Matrix4x4f, ParameterAccessByValue<Math::Matrix4x4f> >(value);
}

// FUNCTION: 0x004F2B40
bool Graphics::MaterialObjectInstance::HasSemanticAffinity(int affinity)
{
    typedef ECBase::ECDynArray<MaterialSemantic *> *(MaterialObjectRef::*GetSemantics)();
    // The verified header says void, but the caller consumes the returned vector.
    GetSemantics get = reinterpret_cast<GetSemantics>(&MaterialObjectRef::CallShaderSlot4);
    ECBase::ECDynArray<MaterialSemantic *> *semantics = (reinterpret_cast<MaterialObjectRef *>(this)->*get)();
    for (unsigned i = 0; i < semantics->size(); ++i)
    {
        if ((*semantics)[i]->GetId() == affinity)
            return true;
    }
    return false;
}

// FUNCTION: 0x004F2C50
void Graphics::MaterialObjectInstance::VisitResources(void *sink)
{
    if (materialObject.target)
        materialObject.Get()->CollectResourceFootprint(sink);
    if (semantic)
        semantic->NotifyPasses(sink);
    if (semanticOverride.first)
        semanticOverride.first->NotifyPasses(sink);
    MaterialObjectInstance *instance = inst44;
    if (instance)
        instance->VisitResources(sink);
    // the texture map walked as Map<unsigned int,RefHandle>'s Begin/Value/Next do
    // it, inline, with an iterator whose valid byte is left unset until the walk
    // starts
    typedef std::map<unsigned int, Multithreading::SynchSafePointer<int> > Tree;
    struct
    {
        Tree::const_iterator it;
        bool valid;
    } i;
    const Tree *map = &textureParameters;
    if (map->size())
    {
        i.it = map->begin();
        i.valid = true;
        do
        {
            if ((i.valid ? const_cast<Multithreading::SynchSafePointer<int> &>(i.it->second)
                         : textureParameters.defaultValue.ptr)
                    .target)
            {
                Texture *texture =
                    (Texture *)(i.valid ? const_cast<Multithreading::SynchSafePointer<int> &>(i.it->second)
                                        : textureParameters.defaultValue.ptr)
                        .Get();
                texture->CollectResourceFootprint((int)sink);
            }
            if (!i.valid)
                break;
            ++i.it;
        } while (i.it != static_cast<const Tree &>(textureParameters).end() && i.valid);
    }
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

// From
// src/Rendering/0x004F2D80_Graphics_MaterialObjectInstance_GetMemoryFootprint.cpp
// FUNCTION: 0x004F2D80
void Graphics::MaterialObjectInstance::GetMemoryFootprint(int *systemBytes, int *otherBytes)
{
    *systemBytes = 0;
    *otherBytes = 0;
    *systemBytes += sizeof(MaterialObjectInstance);
    CountProviderMemory(textureParameters, systemBytes, 4);
    CountProviderMemory(vector4Providers.entries, systemBytes, 0x14);
    CountProviderMemory(floatProviders.entries, systemBytes, 8);
}

// FUNCTION: 0x004F2EC0 ECBase::ECDynArray<Math::VectorUA4f>::DataOrNull
template Math::VectorUA4f *ECBase::ECDynArray<Math::VectorUA4f>::DataOrNull();

#pragma inline_depth()

template <> __declspec(noalias) void *&Map<unsigned int, void *>::FindValue(const unsigned int &key);

// From
// src/Rendering/0x004F2FD0_Graphics_MaterialObjectInstance_GetFloatParameter.cpp
// FUNCTION: 0x004F2FD0
float *Graphics::MaterialObjectInstance::GetFloatParameter(void *name)
{
    Graphics::MaterialParameterNames *names = Graphics::MaterialParameterNames::Get();
    unsigned int id = names->FindId(name);
    if (floatProviders.entries.find(id) != floatProviders.entries.end())
        return (float *)static_cast<IParameterValueProvider<float> *>(floatProviders.FindValue(id))->Get();
    return 0;
}

// Folded with folded get address 0x4 (0x006EF100).
Multithreading::SynchSafePointer<Graphics::MaterialObject> *Graphics::MaterialObjectInstance::GetMaterialObjectHandle()
{
    return &materialObject;
}

// FUNCTION: 0x004F3050
bool Graphics::MaterialObjectInstance::ProvideParameter(ParameterRequest *request, void *passBlock)
{
    // Pass bindings use MaterialParam slots 6 (kind) and 8 (SetValue).
    MaterialParam *parameter = reinterpret_cast<MaterialParam *>(request);
    unsigned int key = parameter->nameId;
    void *value = 0;
    unsigned int size = 0;
    switch (parameter->GetType())
    {
    case 0: {
        typedef Map<unsigned int, Multithreading::SynchSafePointer<int> > TextureValues;
        TextureValues &textures = reinterpret_cast<TextureValues &>(textureParameters);
        TextureValues::Iterator pos = textures.Find(key);
        if (pos.valid)
        {
            value = &textures.ValueOrDefault(pos);
            size = 8;
        }
        break;
    }
    case 2: {
        Map<unsigned int, void *>::Iterator pos = vector4Providers.TryFind(key);
        if (pos.valid)
        {
            value =
                static_cast<IParameterValueProvider<Math::VectorUA4f> *>(vector4Providers.ValueOrDefault(pos))->Get();
            size = 16;
        }
        break;
    }
    case 3: {
        Map<unsigned int, void *>::Iterator pos = vector4ArrayProviders.TryFind(key);
        if (pos.valid)
        {
            IParameterValueProvider<Vector4Array> *provider =
                static_cast<IParameterValueProvider<Vector4Array> *>(vector4ArrayProviders.ValueOrDefault(pos));
            Vector4Array *array = static_cast<Vector4Array *>(provider->Get());
            value = array->DataOrNull();
            size = array->InlineSize() * 16;
        }
        break;
    }
    case 1: {
        Map<unsigned int, void *>::Iterator pos = floatProviders.TryFind(key);
        if (pos.valid)
        {
            value = static_cast<IParameterValueProvider<float> *>(floatProviders.ValueOrDefault(pos))->Get();
            size = 4;
        }
        break;
    }
    case 5: {
        Map<unsigned int, void *>::Iterator pos = matrixProviders.TryFind(key);
        if (pos.valid)
        {
            value =
                static_cast<IParameterValueProvider<Math::Matrix4x4f> *>(matrixProviders.ValueOrDefault(pos))->Get();
            size = 64;
        }
        break;
    }
    }
    if (value)
    {
        parameter->SetValue(value, size, passBlock);
        return true;
    }
    return false;
}

// From src/Rendering/0x004F3200_Graphics_MaterialStateOverride_End.cpp
// FUNCTION: 0x004F3200
void Graphics::MaterialStateOverride::End()
{
    mode = 6;
    dirty = 0;
    if (opacityValue == 0)
    {
        static ECBase::ECString s_opacityMultiplierName(L"mml_fOpacityMultiplier");
        opacityValue = instance->GetFloatParameter(&s_opacityMultiplierName);
    }
    if (opacityValue != 0)
    {
        *opacityValue = 1.0f;
    }
}

// From src/Rendering/0x004F32A0_Graphics_MaterialStateOverride_ApplyToPass.cpp
// FUNCTION: 0x004F32A0
void Graphics::MaterialStateOverride::ApplyToPass(MaterialPassStateArray::PassBinding *entry)
{
    unsigned count = states.size();
    DeviceStatePair *p = states.Begin();
    for (unsigned i = 0; i < count; ++i)
    {
        DeviceStatePair *d = entry->states.Get()->FindDeviceState(p[i].first);
        if (d)
        {
            d->second = p[i].second;
        }
        else
        {
            entry->states.Get()->AddDeviceStatePair(&p[i]);
        }
    }
}

// FUNCTION: 0x004F3330
Graphics::MaterialPassStateArray::PassBinding::~PassBinding()
{
}

// From
// src/Rendering/0x004F3340_Graphics_MaterialObjectInstance_ApplyPassParameters.cpp
// FUNCTION: 0x004F3340
void Graphics::MaterialObjectInstance::ApplyPassParameters(MaterialPass *pass, unsigned int index)
{
    if (flag10)
    {
        MaterialParameterBlock *block = passBlocks[index];
        ParameterRequest **cur;
        ParameterRequest **end;
        pass->parameterRequests.GetRange(&cur, &end);
        for (; cur < end; ++cur)
        {
            ParameterRequest *request = *cur;
            if (!ProvideParameter(request, block))
                materialObject.Get()->ProvideParameter(request, block);
        }
    }
}

// From src/Rendering/0x004F3500_Graphics_MaterialPassStateArray_Clear.cpp
// FUNCTION: 0x004F3500
void Graphics::MaterialPassStateArray::Clear()
{
    if (this->data)
    {
        delete[] this->data;
    }
    this->data = 0;
    this->count = 0;
}

// FUNCTION: 0x004F3540 std::vector<Graphics::DeviceStatePair>::operator=

Graphics::MaterialPassStateArray::PassBinding Graphics::MaterialStateOverride::s_defaultEntry;

// FUNCTION: 0x004F3780
Graphics::MaterialPassStateArray::~MaterialPassStateArray()
{
    Clear();
}

// From
// src/Rendering/0x004F3790_Graphics_MaterialStateOverride_MaterialStateOverride.cpp
// FUNCTION: 0x004F3790
Graphics::MaterialStateOverride::~MaterialStateOverride()
{
}

// FUNCTION: 0x004F3C80 Graphics::MaterialObjectInstance::ParameterValueProvider<ECBase::ECDynArray<Math::VectorUA4f>, Graphics::MaterialObjectInstance::ParameterAccessByValue<ECBase::ECDynArray<Math::VectorUA4f> > >::ParameterValueProvider
template <>
__declspec(noinline) MaterialInstance::ParameterValueProvider<
    Vector4Array, MaterialInstance::ParameterAccessByValue<Vector4Array> >::ParameterValueProvider(const void *src)
    : access(src)
{
}

// FUNCTION: 0x004F3D30 Graphics::MaterialObjectInstance::ParameterValueProvider<ECBase::ECDynArray<Math::VectorUA4f>, Graphics::MaterialObjectInstance::ParameterAccessByValue<ECBase::ECDynArray<Math::VectorUA4f> > >::Set
template <>
void MaterialInstance::ParameterValueProvider<
    Vector4Array, MaterialInstance::ParameterAccessByValue<Vector4Array> >::Set(const Vector4Array *value)
{
    access.value = *value;
}

// FUNCTION: 0x004F3D40
void Graphics::MaterialObjectInstance::RemoveFloatParameter(void *name)
{
    MaterialParameterNames *names = MaterialParameterNames::Get();
    unsigned int id = names->FindId(name);
    Map<unsigned int, void *>::Tree &m = floatProviders.entries;
    if (m.find(id) != m.end())
    {
        delete static_cast<IParameterValueProvider<float> *>(m[id]);
        m.erase(id);
    }
}

// FUNCTION: 0x004F3DC0
void Graphics::MaterialObjectInstance::RemoveVector4Parameter(void *name)
{
    MaterialParameterNames *names = MaterialParameterNames::Get();
    unsigned int id = names->FindId(name);
    Map<unsigned int, void *>::Tree &m = vector4Providers.entries;
    if (m.find(id) != m.end())
    {
        delete static_cast<IParameterValueProvider<Math::VectorUA4f> *>(m[id]);
        m.erase(id);
    }
}

// From
// src/Rendering/0x004F3E40_Graphics_MaterialObjectInstance_RemoveVector4ArrayParameter.cpp
// FUNCTION: 0x004F3E40
void Graphics::MaterialObjectInstance::RemoveVector4ArrayParameter(void *name)
{
    Graphics::MaterialParameterNames *names = Graphics::MaterialParameterNames::Get();
    unsigned int id = names->FindId(name);
    Map<unsigned int, void *>::Tree &m = vector4ArrayProviders.entries;
    if (m.find(id) != m.end())
    {
        delete static_cast<IParameterValueProvider<ECBase::ECDynArray<Math::VectorUA4f> > *>(m[id]);
        m.erase(id);
    }
}

// FUNCTION: 0x004F3EC0
void Graphics::MaterialObjectInstance::RemoveMatrixParameter(void *name)
{
    MaterialParameterNames *names = MaterialParameterNames::Get();
    unsigned int id = names->FindId(name);
    Map<unsigned int, void *>::Tree &m = matrixProviders.entries;
    if (m.find(id) != m.end())
    {
        delete static_cast<IParameterValueProvider<Math::Matrix4x4f> *>(m[id]);
        m.erase(id);
    }
}

// FUNCTION: 0x004F3F40
void Graphics::MaterialObjectInstance::SetParameter(const ECBase::ECString &name, const Math::VectorUA4f &value,
                                                    bool byReference)
{
    MaterialParameterNames *names = MaterialParameterNames::Get();
    unsigned int id = names->GetOrAddId(name);
    Map<unsigned int, void *>::Tree &m = vector4Providers.entries;
    if (m.find(id) != m.end())
    {
        static_cast<IParameterValueProvider<Math::VectorUA4f> *>(m[id])->Set(&value);
        return;
    }
    void *provider = CreateVector4Provider(&value, byReference);
    m[id] = provider;
}

// From
// src/Rendering/0x004F3FE0_Graphics_MaterialObjectInstance_SetFloatParameter.cpp
// FUNCTION: 0x004F3FE0
void Graphics::MaterialObjectInstance::SetFloatParameter(void *name, float *value, bool byReference)
{
    Graphics::MaterialParameterNames *names = Graphics::MaterialParameterNames::Get();
    unsigned int id = names->GetOrAddId(name);
    Map<unsigned int, void *>::Tree &m = floatProviders.entries;
    if (m.find(id) != m.end())
    {
        static_cast<IParameterValueProvider<float> *>(m[id])->Set(value);
        return;
    }
    void *p;
    if (byReference)
        p = new ParameterValueProvider<float, ParameterAccessByReference<float> >(value);
    else
        p = new ParameterValueProvider<float, ParameterAccessByValue<float> >(value);
    m[id] = p;
}

// From
// src/Rendering/0x004F40B0_Graphics_MaterialObjectInstance_SetMatrixParameter.cpp
// FUNCTION: 0x004F40B0
void Graphics::MaterialObjectInstance::SetMatrixParameter(void *name, const void *value, bool byReference)
{
    Graphics::MaterialParameterNames *names = Graphics::MaterialParameterNames::Get();
    unsigned int id = names->GetOrAddId(name);
    Map<unsigned int, void *>::Tree &m = matrixProviders.entries;
    if (m.find(id) != m.end())
    {
        static_cast<IParameterValueProvider<Math::Matrix4x4f> *>(m[id])->Set((const Math::Matrix4x4f *)value);
        return;
    }
    void *provider = CreateMatrixProvider(const_cast<void *>(value), byReference);
    m[id] = provider;
}

// FUNCTION: 0x004F4150
float *Graphics::MaterialObjectInstance::GetVector4Parameter(void *name)
{
    MaterialParameterNames *names = MaterialParameterNames::Get();
    unsigned int id = names->FindId(name);
    Map<unsigned int, void *>::Tree &m = vector4Providers.entries;
    if (m.find(id) != m.end())
        return static_cast<float *>(static_cast<IParameterValueProvider<Math::VectorUA4f> *>(m[id])->Get());
    return 0;
}

// From
// src/Rendering/0x004F41D0_Graphics_MaterialObjectInstance_GetVector4ArrayParameter.cpp
// FUNCTION: 0x004F41D0
void *Graphics::MaterialObjectInstance::GetVector4ArrayParameter(void *name)
{
    Graphics::MaterialParameterNames *names = Graphics::MaterialParameterNames::Get();
    unsigned int id = names->FindId(name);
    Map<unsigned int, void *>::Tree &m = vector4ArrayProviders.entries;
    if (m.find(id) != m.end())
        return static_cast<IParameterValueProvider<ECBase::ECDynArray<Math::VectorUA4f> > *>(m[id])->Get();
    return 0;
}

// From
// src/Rendering/0x004F4250_Graphics_MaterialObjectInstance_PreparePassBlock.cpp
// FUNCTION: 0x004F4250
void Graphics::MaterialObjectInstance::PreparePassBlock(MaterialPass *pass, unsigned int index)
{
    while (!(index < passBlocks.InlineSize()))
    {
        MaterialParameterBlock *block = new MaterialParameterBlock();
        passBlocks.push_back(block);
    }
    MaterialParameterBlock *pb = passBlocks[index];
    if (pb->owner != pass)
        pass->InitParameterBlock(pb);
    else
        pb->Allocate(pass->registers);
}

// From src/Rendering/0x004F4380_Graphics_MaterialStateOverride_AddState.cpp
// FUNCTION: 0x004F4380
void Graphics::MaterialStateOverride::AddState(int state, int value)
{
    DeviceStatePair p;
    p.first = state;
    p.second = value;
    states.push_back(p);
    builtForTechnique = 0;
}

// From src/Rendering/0x004F43C0_Graphics_MaterialStateOverride_SetOpacity.cpp
// FUNCTION: 0x004F43C0
void Graphics::MaterialStateOverride::SetOpacity(float opacity)
{
    if (opacityValue == 0)
    {
        static ECBase::ECString s_opacityMultiplierName(L"mml_fOpacityMultiplier");
        opacityValue = instance->GetFloatParameter(&s_opacityMultiplierName);
        if (opacityValue == 0)
        {
            instance->SetFloatParameter(&s_opacityMultiplierName, &opacity, false);
            opacityValue = instance->GetFloatParameter(&s_opacityMultiplierName);
            return;
        }
    }
    *opacityValue = opacity;
}

// From src/Rendering/0x004F44A0_Graphics_MaterialStateOverride_ClearStates.cpp
// FUNCTION: 0x004F44A0
void Graphics::MaterialStateOverride::ClearStates()
{
    states.Clear(false);
    builtForTechnique = 0;
}

// From src/Rendering/0x004F44C0_Graphics_MaterialStateOverride_Reset.cpp
// FUNCTION: 0x004F44C0
void Graphics::MaterialStateOverride::Reset(int m)
{
    ClearStates();
    mode = m;
    dirty = 0;
}

// From
// src/Core/0x004F45B0_Multithreading_SynchSafePointerListBase_AddHolder.cpp
// FUNCTION: 0x004F45B0
void Multithreading::SynchSafePointerListBase::AddHolder(const void *id, bool flag) const
{
    ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    holders.push_back((Multithreading::SynchSafePointer<void> *)id);
    if (strongCount == 0)
    {
        if (flag)
            goto done;
        SynchSafeDeleteQueue::Get()->Remove(const_cast<SynchSafePointerListBase *>(this));
    }
    else if (flag)
    {
        goto done;
    }
    ++strongCount;
done:
    lock.Unlock();
}

// From
// src/Rendering/0x004F4670_Graphics_MaterialObjectInstance_CreateVector4ArrayProvider.cpp
// FUNCTION: 0x004F4670
void *Graphics::MaterialObjectInstance::CreateVector4ArrayProvider(ECBase::ECDynArray<Math::VectorUA4f> *value,
                                                                   bool byReference)
{
    if (byReference)
        return new ParameterValueProvider<Vector4Array, ParameterAccessByReference<Vector4Array> >(value);
    return new ParameterValueProvider<Vector4Array, ParameterAccessByValue<Vector4Array> >(value);
}

// From
// src/Rendering/0x004F4760_Graphics_MaterialObjectInstance_SetLightmapOffsetAndScale.cpp
// FUNCTION: 0x004F4760
void Graphics::MaterialObjectInstance::SetLightmapOffsetAndScale(void *value)
{
    SetParameter(DAT_00c303a4, *static_cast<const Math::VectorUA4f *>(value), false);
}

// FUNCTION: 0x004F4780
void Graphics::MaterialObjectInstance::SetVector4ArrayParameter(void *name, void *value, bool byReference)
{
    typedef ECBase::ECDynArray<Math::VectorUA4f> Vector4Array;
    MaterialParameterNames *names = MaterialParameterNames::Get();
    unsigned int id = names->GetOrAddId(name);
    Map<unsigned int, void *>::Tree &m = vector4ArrayProviders.entries;
    if (m.find(id) != m.end())
    {
        static_cast<IParameterValueProvider<Vector4Array> *>(m[id])->Set((const Vector4Array *)value);
        return;
    }
    Vector4Array *val = static_cast<Vector4Array *>(value);
    IParameterValueProvider<Vector4Array> *provider =
        static_cast<IParameterValueProvider<Vector4Array> *>(CreateVector4ArrayProvider(val, byReference));
    Vector4Array *def =
        reinterpret_cast<Vector4Array *>(GetMaterialObjectHandle()->Get()->FindVector4ArrayParameter(name));
    if (def != 0)
    {
        unsigned int defSize = def->InlineSize();
        unsigned int valSize = val->InlineSize();
        if (defSize > valSize && !byReference)
        {
            Vector4Array *dst = static_cast<Vector4Array *>(provider->Get());
            dst->resize(defSize);
            for (unsigned int i = valSize; i < defSize; ++i)
            {
                Math::VectorUA4f &srcElem = (*def)[i];
                Math::VectorUA4f &dstElem = (*dst)[i];
                (&dstElem)->Math::VectorUA4f::VectorUA4f((const void *)&srcElem);
            }
        }
    }
    m[id] = provider;
}

// From src/Rendering/0x004F4900_Graphics_SetMaterialOpacity.cpp
// FUNCTION: 0x004F4900
bool Graphics::MaterialStateOverride::SetMaterialOpacity(int id, float opacity)
{
    if (id == mode)
    {
        if (opacity >= 0.0f)
            SetOpacity(opacity);
        dirty = true;
        return true;
    }
    return false;
}

// From
// src/Rendering/0x004F49B0_Graphics_MaterialObjectInstance_SetMaterialObject.cpp
// FUNCTION: 0x004F49B0
void Graphics::MaterialObjectInstance::SetMaterialObject(void *objectHandle)
{
    MaterialObjectManager::Handle *handle = (MaterialObjectManager::Handle *)objectHandle;
    if (!handle->Get()->IsValid())
    {
        MaterialObjectManager *m = MaterialObjectManager::Get();
        materialObject = m->GetObject(MaterialObjectManager::GetDefaultMaterialName());
    }
    else
    {
        materialObject = *handle;
    }
    semantic = (MaterialSemantic *)materialObject.Get()->GetSemantic();
}

typedef Map<unsigned int, void *>::Tree ProviderMapTree;
template __declspec(noinline) void ProviderMapTree::_Mybase::_Erase(ProviderMapTree::_Nodeptr);

template <> void Map<unsigned int, void *>::DeleteValues()
{
    for (Tree::iterator it = entries.begin(); it != entries.end(); ++it)
        delete static_cast<Graphics::MaterialObjectInstance::IParameterValueProvider<float> *>(it->second);
    entries.clear();
}

// From
// src/Rendering/0x004F4A60_Graphics_MaterialObjectInstance_ClearParameters.cpp
// FUNCTION: 0x004F4A60
void Graphics::MaterialObjectInstance::ClearParameters()
{
    textureParameters.clear();
    vector4Providers.DeleteValues();
    vector4ArrayProviders.DeleteValues();
    floatProviders.DeleteValues();
    matrixProviders.DeleteValues();
}

// FUNCTION: 0x004F4AC0
bool Graphics::MaterialObjectInstance::RenderPasses(void *p1, void *p2, int instanceCount, MaterialPass *pass,
                                                    unsigned int index)
{
    if (!flag10)
        return Render(p1, p2, instanceCount);

    PreparePassBlock(pass, index);
    ApplyPassParameters(pass, index);
    MaterialParameterBlock *block = passBlocks[index];
    bool result = pass->Apply(p1, p2, instanceCount, block, false);
    if (!result)
    {
        MaterialObjectManager *manager = MaterialObjectManager::Get();
        MaterialObjectManager::Handle fallback = manager->GetObject(&s_fallbackMaterialObjectName);
        SetMaterialObject(&fallback);
        flag10 = result;
    }
    return result;
}

// FUNCTION: 0x004F4BC0
Graphics::MaterialPassStateArray::PassBinding::PassBinding() : pass(0), states(0)
{
}

// From
// src/Rendering/0x004F4C20_Graphics_MaterialPassStateArray_MaterialPassStateArray.cpp
// FUNCTION: 0x004F4C20
Graphics::MaterialPassStateArray::MaterialPassStateArray(unsigned int count)
{
    this->data = 0;
    this->count = count;
    if (count > 0)
    {
        this->data = new Graphics::MaterialPassStateArray::PassBinding[count];
    }
}

// folded in the exe with SmartData::Attribute::Get (0x0053CC40)
Graphics::MaterialSemantic *Graphics::MaterialObjectInstance::GetSemantic() const
{
    return semantic;
}

// From
// src/Rendering/0x004F4CC0_Graphics_MaterialObjectInstance_RemoveTextureParameter.cpp
// FUNCTION: 0x004F4CC0
void Graphics::MaterialObjectInstance::RemoveTextureParameter(void *name)
{
    Graphics::MaterialParameterNames *names = Graphics::MaterialParameterNames::Get();
    unsigned int id = names->FindId(name);
    if (textureParameters.find(id) != textureParameters.end())
        textureParameters.erase(id);
}

// From
// src/Rendering/0x004F4D20_Graphics_MaterialStateOverride_MaterialStateOverride.cpp
// FUNCTION: 0x004F4D20
Graphics::MaterialStateOverride::MaterialStateOverride()
    : mode(6), states(0), builtForTechnique(0), instance(0), dirty(0), hasOpacityOverride(0), passBindings(0)
{
    opacityValue = 0;
}

// CutscenePlayer::CollectStepTimes' step times (its default 0x00C31858 is ECDynArray<float>'s)
// FUNCTION: 0x007D38B0 ECBase::ECDynArray<float>::Back
template float &ECBase::ECDynArray<float>::Back();

// From src/Conversation/0x007EEF00_Conversation_VectorAtOrEmpty.cpp
// FUNCTION: 0x007EEF00 ECBase::ECDynArray<Conversation::Participant>::At
template void *ECBase::ECDynArray<Conversation::Participant>::At(unsigned int);
