#include <wchar.h>
#include <new>
#include "XMLParser2/IBuilder.h"
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointerListBase.h"  // verified class header (tools/adopt.py)
#include "Graphics/Material.h"  // verified class header (tools/adopt.py)
#include "Graphics/MaterialBuilderTemp.h"  // verified class header (tools/adopt.py)
#include "Graphics/MaterialSemanticTemp.h"  // verified class header (tools/adopt.py)
#include "Graphics/MaterialTemp.h"  // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointerList.h"  // verified class header (tools/adopt.py)
#include "Graphics/MaterialUnknownTemp.h"  // verified class header (tools/adopt.py)
#include "Graphics/MaterialParamSetRef.h"  // verified class header (tools/adopt.py)
#include "Graphics/MaterialRequiredStreamTemp.h"  // verified class header (tools/adopt.py)
#include "Graphics/MaterialPassTemp.h"  // verified class header (tools/adopt.py)
#include "Graphics/MaterialInternalParamTemp.h"  // verified class header (tools/adopt.py)
#include "Graphics/MaterialEffectStageTemp.h"  // verified class header (tools/adopt.py)
#include "Graphics/MaterialParamTemp.h"  // verified class header (tools/adopt.py)
#include "Graphics/MaterialLogicTemp.h"  // verified class header (tools/adopt.py)
#include "Graphics/MaterialParamSetTemp.h"  // verified class header (tools/adopt.py)
#include "Graphics/MaterialTechniqueTemp.h"  // verified class header (tools/adopt.py)
#include "Graphics/MaterialLogicTestTemp.h"  // verified class header (tools/adopt.py)
#include "Graphics/MaterialEffectParamTemp.h"  // verified class header (tools/adopt.py)

namespace Graphics {
class MaterialBuilderXML2 : public XMLParser2::IBuilder {
public:
    virtual ~MaterialBuilderXML2();
    virtual void StartElement(unsigned short* name, unsigned short** attrs);

    Multithreading::SynchSafePointer<Material> data4;
    char padC[4];
    ECBase::ECDynArray<MaterialBuilderTemp*> vec10;
    bool unk20;
    char pad21[3];
    void* xmlParser;
    bool unk28;
    char pad29[3];
    ECBase::ECDynArray<void*> vec2c;
};
}

// FUNCTION: 0x0050D090
void Graphics::MaterialBuilderXML2::StartElement(unsigned short* name, unsigned short** attrs)
{
    if (!_wcsicmp((const wchar_t*)name, L"Meta")) {
        unk28 = true;
        return;
    }
    if (!_wcsicmp((const wchar_t*)name, L"Material")) {
        if (vec10.Count()) return;
        vec2c.DeleteAll(false);
        if (unk20)
            vec10.Add(new MaterialTemp(data4));
        else
            vec10.Add(new MaterialTemp(Multithreading::SynchSafePointer<Material>(new Material)));
    } else if (!_wcsicmp((const wchar_t*)name, L"Semantic")) {
        if (!vec10.Count()) return;
        if ((*vec10.At(vec10.Count() - 1))->GetKind() & 1)
            vec10.Add(new MaterialSemanticTemp);
        else
            vec10.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"Logic")) {
        if (!vec10.Count()) return;
        MaterialBuilderTemp* parent = *vec10.At(vec10.size() - 1);
        if ((parent->GetKind() & 2) || (parent->GetKind() & 4))
            vec10.Add(new MaterialLogicTemp);
        else
            vec10.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"LogicTest")) {
        if (!vec10.size()) return;
        if ((*vec10.At(vec10.size() - 1))->GetKind() & 4)
            vec10.Add(new MaterialLogicTestTemp);
        else
            vec10.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"Technique")) {
        if (!vec10.size()) return;
        if ((*vec10.At(vec10.size() - 1))->GetKind() & 4)
            vec10.Add(new MaterialTechniqueTemp);
        else
            vec10.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"Pass")) {
        if (!vec10.size()) return;
        if ((*vec10.At(vec10.size() - 1))->GetKind() & 8)
            vec10.Add(new MaterialPassTemp);
        else
            vec10.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"Parameter") || !_wcsicmp((const wchar_t*)name, L"ArtParameter")) {
        if (!vec10.size()) return;
        if ((*vec10.At(vec10.size() - 1))->GetKind() & 0x1010)
            vec10.Add(new MaterialParamTemp);
        else
            vec10.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"InternalParameter")) {
        if (!vec10.size()) return;
        if ((*vec10.At(vec10.size() - 1))->GetKind() & 0x1010)
            vec10.Add(new MaterialInternalParamTemp);
        else
            vec10.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"EffectParameter")) {
        if (!vec10.size()) return;
        if ((*vec10.At(vec10.size() - 1))->GetKind() & 0x10)
            vec10.Add(new MaterialEffectParamTemp);
        else
            vec10.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"RequiredStreamData")) {
        if (!vec10.size()) return;
        if ((*vec10.At(vec10.size() - 1))->GetKind() & 0x10)
            vec10.Add(new MaterialRequiredStreamTemp);
        else
            vec10.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"Stage")) {
        if (!vec10.size()) goto read;
        if ((*vec10.At(vec10.size() - 1))->GetKind() & 0x10)
            vec10.Add(new MaterialEffectStageTemp);
        else
            vec10.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"ParameterSet")) {
        if (!vec10.size()) goto read;
        if ((*vec10.At(vec10.size() - 1))->GetKind() & 1)
            vec10.Add(new MaterialParamSetTemp);
        else
            vec10.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"ParameterSetRef")) {
        if (!vec10.size()) goto read;
        if ((*vec10.At(vec10.size() - 1))->GetKind() & 0x10)
            vec10.Add(new MaterialParamSetRef);
        else
            vec10.Add(new MaterialUnknownTemp);
    } else {
        vec10.Add(new MaterialUnknownTemp);
    }
read:
    (*vec10.Back())->ReadAttributes((const wchar_t**)attrs);
}
