// Candidate for 0x00A5D210 AnimBase::SetTintMask.

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Graphics {
class MaterialObjectInstance {
public:
    void SetTextureParameter(std::wstring* name, void* texture);
};
}

class MeshNode {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual Graphics::MaterialObjectInstance* GetMaterial();
};

class AnimModel {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual MeshNode* FindMesh(void* meshName);
};

class AnimModelLods {
public:
    char pad0[4];
    AnimModel* currentModel;
};

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;
    bool SetTintMask(void* meshName, void* texture);
};

struct TintTexture {
    char pad0[0x14];
    int unk14;
};

// FUNCTION: 0x00A5D210
bool AnimBase::SetTintMask(void* meshName, void* texture)
{
    if (((TintTexture*)texture)->unk14 != 0) {
        MeshNode* node = modelLods->currentModel->FindMesh(meshName);
        if (node != 0) {
            std::wstring name(L"mml_tTintMask");
            node->GetMaterial()->SetTextureParameter(&name, texture);
        }
    }
    return true;
}
