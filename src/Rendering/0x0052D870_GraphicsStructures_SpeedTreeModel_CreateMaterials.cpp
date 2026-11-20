// Candidate for 0x0052D870 GraphicsStructures::SpeedTreeModel::CreateMaterials. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Graphics {
class MaterialTechnique {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual class MaterialPass* GetPass(int index);
};

class MaterialPass {
public:
    void* FindStateBlockEntry(int state);
};

class MaterialStateOverride {
public:
    void Reset(int m);
    void AddState(int state, int value);
};

class MaterialSemantic {
public:
    MaterialTechnique* GetTechnique();
};

class MaterialObjectManager {
public:
    static MaterialObjectManager* Get();
    void* CreateInstance(void* name);
};
}

namespace SmartData {
class Attribute {
public:
    virtual ~Attribute();
    Graphics::MaterialSemantic* Get();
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
    if (frondMaterial->Get()) {
        if (frondMaterial->Get()->GetTechnique()) {
            if (frondMaterial->Get()->GetTechnique()->GetPass(0)) {
                field_0xD4C = frondMaterial->Get()->GetTechnique()->GetPass(0)->FindStateBlockEntry(9);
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
    if (leafCardMaterial->Get()) {
        if (leafCardMaterial->Get()->GetTechnique()) {
            if (leafCardMaterial->Get()->GetTechnique()->GetPass(0)) {
                field_0xD50 = leafCardMaterial->Get()->GetTechnique()->GetPass(0)->FindStateBlockEntry(9);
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
