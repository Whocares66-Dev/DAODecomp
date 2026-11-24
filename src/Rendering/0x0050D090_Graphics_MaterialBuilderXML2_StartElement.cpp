#include <wchar.h>
#include "Graphics/MaterialBuilderXML2.h"
#include "Graphics/Material.h"
#include "Graphics/MaterialBuilderTemp.h"
#include "Graphics/MaterialTemp.h"
#include "Graphics/MaterialSemanticTemp.h"
#include "Graphics/MaterialLogicTemp.h"
#include "Graphics/MaterialLogicTestTemp.h"
#include "Graphics/MaterialTechniqueTemp.h"
#include "Graphics/MaterialPassTemp.h"
#include "Graphics/MaterialParamTemp.h"
#include "Graphics/MaterialInternalParamTemp.h"
#include "Graphics/MaterialEffectParamTemp.h"
#include "Graphics/MaterialRequiredStreamTemp.h"
#include "Graphics/MaterialEffectStageTemp.h"
#include "Graphics/MaterialParamSetTemp.h"
#include "Graphics/MaterialParamSetRef.h"
#include "Graphics/MaterialUnknownTemp.h"

// the exe calls push_back out of line (0x0049D170, one folded body for 4-byte elements); declared noalias, the
// placement of the new expressions' cleanup-state stores matches only so (the earlier per-file header declared it the same)
namespace std {
template<> __declspec(noalias) void vector<unsigned int>::push_back(const unsigned int& value);
}

// FUNCTION: 0x0050D090
void Graphics::MaterialBuilderXML2::StartElement(unsigned short* name, unsigned short** attrs)
{
    if (!_wcsicmp((const wchar_t*)name, L"Meta")) {
        inMeta = true;
        return;
    }
    if (!_wcsicmp((const wchar_t*)name, L"Material")) {
        if (stack.size()) return;
        paramSets.DeleteAll(false);
        if (reuseMaterial)
            stack.Add(new MaterialTemp(material));
        else
            stack.Add(new MaterialTemp(Multithreading::SynchSafePointer<Material>(new Material)));
    } else if (!_wcsicmp((const wchar_t*)name, L"Semantic")) {
        if (!stack.size()) return;
        if ((*(MaterialBuilderTemp**)stack.At(stack.size() - 1))->GetKind() & 1)
            stack.Add(new MaterialSemanticTemp);
        else
            stack.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"Logic")) {
        if (!stack.size()) return;
        MaterialBuilderTemp* parent = *(MaterialBuilderTemp**)stack.At(stack.size() - 1);
        if ((parent->GetKind() & 2) || (parent->GetKind() & 4))
            stack.Add(new MaterialLogicTemp);
        else
            stack.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"LogicTest")) {
        if (!stack.size()) return;
        if ((*(MaterialBuilderTemp**)stack.At(stack.size() - 1))->GetKind() & 4)
            stack.Add(new MaterialLogicTestTemp);
        else
            stack.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"Technique")) {
        if (!stack.size()) return;
        if ((*(MaterialBuilderTemp**)stack.At(stack.size() - 1))->GetKind() & 4)
            stack.Add(new MaterialTechniqueTemp);
        else
            stack.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"Pass")) {
        if (!stack.size()) return;
        if ((*(MaterialBuilderTemp**)stack.At(stack.size() - 1))->GetKind() & 8)
            stack.Add(new MaterialPassTemp);
        else
            stack.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"Parameter") || !_wcsicmp((const wchar_t*)name, L"ArtParameter")) {
        if (!stack.size()) return;
        if ((*(MaterialBuilderTemp**)stack.At(stack.size() - 1))->GetKind() & 0x1010)
            stack.Add(new MaterialParamTemp);
        else
            stack.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"InternalParameter")) {
        if (!stack.size()) return;
        if ((*(MaterialBuilderTemp**)stack.At(stack.size() - 1))->GetKind() & 0x1010)
            stack.Add(new MaterialInternalParamTemp);
        else
            stack.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"EffectParameter")) {
        if (!stack.size()) return;
        if ((*(MaterialBuilderTemp**)stack.At(stack.size() - 1))->GetKind() & 0x10)
            stack.Add(new MaterialEffectParamTemp);
        else
            stack.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"RequiredStreamData")) {
        if (!stack.size()) return;
        if ((*(MaterialBuilderTemp**)stack.At(stack.size() - 1))->GetKind() & 0x10)
            stack.Add(new MaterialRequiredStreamTemp);
        else
            stack.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"Stage")) {
        if (!stack.size()) goto read;
        if ((*(MaterialBuilderTemp**)stack.At(stack.size() - 1))->GetKind() & 0x10)
            stack.Add(new MaterialEffectStageTemp);
        else
            stack.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"ParameterSet")) {
        if (!stack.size()) goto read;
        if ((*(MaterialBuilderTemp**)stack.At(stack.size() - 1))->GetKind() & 1)
            stack.Add(new MaterialParamSetTemp);
        else
            stack.Add(new MaterialUnknownTemp);
    } else if (!_wcsicmp((const wchar_t*)name, L"ParameterSetRef")) {
        if (!stack.size()) goto read;
        if ((*(MaterialBuilderTemp**)stack.At(stack.size() - 1))->GetKind() & 0x10)
            stack.Add(new MaterialParamSetRef);
        else
            stack.Add(new MaterialUnknownTemp);
    } else {
        stack.Add(new MaterialUnknownTemp);
    }
read:
    stack.Back()->ReadAttributes((const wchar_t**)attrs);
}
