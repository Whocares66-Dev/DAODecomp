// Candidate for 0x0052D870 GraphicsStructures::SpeedTreeModel::CreateMaterials.

// The standalone headers carry different declarations of unused dependencies.
#define _interlockedbittestandset manager_bittestandset
#define _interlockedbittestandreset manager_bittestandreset
#define wstring ManagerWstring
#include "Graphics/MaterialObjectManager.h"
#undef wstring
#undef _interlockedbittestandreset
#undef _interlockedbittestandset

#define Attribute OverrideAttribute
#define MaterialPass OverrideMaterialPass
#define MaterialTechnique OverrideMaterialTechnique
#define MaterialSemantic OverrideMaterialSemantic
// Match the C linkage used by the technique header below.
extern "C" void __cdecl _invalid_parameter_noinfo();
#include "Graphics/MaterialStateOverride.h"
#undef Attribute
#undef MaterialSemantic
#undef MaterialTechnique
#undef MaterialPass

#define wstring TechniqueWstring
#define vector TechniqueVector
#define IMemoryFootprint TechniqueMemoryFootprint
#define MaterialPass TechniqueMaterialPass
#include "Graphics/MaterialTechnique.h"
#undef MaterialPass
#undef IMemoryFootprint
#undef vector
#undef wstring

#define wstring SemanticWstring
#define IMemoryFootprint SemanticMemoryFootprint
#include "Graphics/MaterialSemantic.h"
#undef IMemoryFootprint
#undef wstring

namespace Graphics {
class MaterialPass {
public:
    void* FindStateBlockEntry(int state);
};
}

// This attribute is polymorphic; the override header's helper is not.
namespace SmartData {
class Attribute {
public:
    virtual ~Attribute();
    void* Get();
};
}

namespace Graphics {
class MaterialObjectRef : public SmartData::Attribute {
public:
    virtual ~MaterialObjectRef();
    void* FindSemantic(void* name);
};
}

namespace GraphicsStructures {
class SpeedTreeModel {
public:
    int pad0[0xd14 / 4];
    void* field_0xD14;
    void* field_0xD18;
    void* field_0xD1C;
    void* field_0xD20;
    void* field_0xD24;
    Graphics::MaterialObjectRef* branchMaterial;
    Graphics::MaterialObjectRef* frondMaterial;
    Graphics::MaterialObjectRef* leafCardMaterial;
    Graphics::MaterialObjectRef* leafMeshMaterial;
    int pad1[(0xd4c - 0xd38) / 4];
    void* field_0xD4C;
    void* field_0xD50;
    bool CreateMaterials();
};
}

// FUNCTION: 0x0052D870
bool GraphicsStructures::SpeedTreeModel::CreateMaterials()
{
    Graphics::MaterialObjectManager* mgr = Graphics::MaterialObjectManager::Get();
    if (branchMaterial) {
        delete branchMaterial;
    }
    {
        std::wstring name(L"SPT_Branch");
        branchMaterial = (Graphics::MaterialObjectRef*)mgr->CreateInstance(&name);
    }
    if (!branchMaterial) {
        return false;
    }
    {
        std::wstring name(L"PSSM");
        field_0xD14 = branchMaterial->FindSemantic(&name);
    }
    {
        std::wstring name(L"DepthWrite");
        field_0xD20 = branchMaterial->FindSemantic(&name);
    }
    if (frondMaterial) {
        delete frondMaterial;
    }
    {
        std::wstring name(L"SPT_Fronds");
        frondMaterial = (Graphics::MaterialObjectRef*)mgr->CreateInstance(&name);
    }
    if (!frondMaterial) {
        return false;
    }
    if (((Graphics::MaterialSemantic*)frondMaterial->Get())) {
        if (((Graphics::MaterialSemantic*)frondMaterial->Get())->GetTechnique()) {
            if (((Graphics::MaterialTechnique*)((Graphics::MaterialSemantic*)frondMaterial->Get())->GetTechnique())->GetPass(0)) {
                field_0xD4C = ((Graphics::MaterialPass*)((Graphics::MaterialTechnique*)((Graphics::MaterialSemantic*)frondMaterial->Get())->GetTechnique())->GetPass(0))->FindStateBlockEntry(9);
            }
        }
    }
    if (leafCardMaterial) {
        delete leafCardMaterial;
    }
    {
        std::wstring name(L"SPT_LeafCards");
        leafCardMaterial = (Graphics::MaterialObjectRef*)mgr->CreateInstance(&name);
    }
    if (!leafCardMaterial) {
        return false;
    }
    if (((Graphics::MaterialSemantic*)leafCardMaterial->Get())) {
        if (((Graphics::MaterialSemantic*)leafCardMaterial->Get())->GetTechnique()) {
            if (((Graphics::MaterialTechnique*)((Graphics::MaterialSemantic*)leafCardMaterial->Get())->GetTechnique())->GetPass(0)) {
                field_0xD50 = ((Graphics::MaterialPass*)((Graphics::MaterialTechnique*)((Graphics::MaterialSemantic*)leafCardMaterial->Get())->GetTechnique())->GetPass(0))->FindStateBlockEntry(9);
            }
        }
    }
    {
        std::wstring name(L"PSSM");
        field_0xD18 = leafCardMaterial->FindSemantic(&name);
    }
    {
        std::wstring name(L"DepthWrite");
        field_0xD24 = leafCardMaterial->FindSemantic(&name);
    }
    if (leafMeshMaterial) {
        delete leafMeshMaterial;
    }
    {
        std::wstring name(L"SPT_LeafMeshes");
        leafMeshMaterial = (Graphics::MaterialObjectRef*)mgr->CreateInstance(&name);
    }
    if (!leafMeshMaterial) {
        return false;
    }
    {
        std::wstring name(L"PSSM");
        field_0xD1C = leafMeshMaterial->FindSemantic(&name);
    }
    {
        Graphics::MaterialStateOverride* so = (Graphics::MaterialStateOverride*)((char*)leafCardMaterial + 0xb4);
        so->Reset(2);
        so->AddState(0xb, 1);
        so->AddState(5, 0xc);
        so->AddState(6, 0xd);
        so->AddState(3, 0);
    }
    {
        Graphics::MaterialStateOverride* so = (Graphics::MaterialStateOverride*)((char*)leafMeshMaterial + 0xb4);
        so->Reset(2);
        so->AddState(0xb, 1);
        so->AddState(5, 0xc);
        so->AddState(6, 0xd);
        so->AddState(3, 0);
    }
    {
        Graphics::MaterialStateOverride* so = (Graphics::MaterialStateOverride*)((char*)frondMaterial + 0xb4);
        so->Reset(2);
        so->AddState(0xb, 1);
        so->AddState(5, 0xc);
        so->AddState(6, 0xd);
        so->AddState(3, 0);
    }
    {
        Graphics::MaterialStateOverride* so = (Graphics::MaterialStateOverride*)((char*)branchMaterial + 0xb4);
        so->Reset(2);
        so->AddState(0xb, 1);
        so->AddState(5, 0xc);
        so->AddState(6, 0xd);
        so->AddState(3, 0);
    }
    return true;
}
