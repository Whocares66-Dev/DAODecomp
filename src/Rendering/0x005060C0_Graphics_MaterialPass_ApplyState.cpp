namespace Graphics {
class MaterialState {
public:
    bool SetMaterialObject(void* safePointer);
};
}

namespace General {
struct SafePointer {
    int value;
    void* Assign(void* target);
    Graphics::MaterialState* GetDword_0x0();
};
}

struct Stub {
    Graphics::MaterialState* GetDword_0x0();
};

namespace Graphics {
class MaterialPass {
public:
    char pad0[0x44];
    Stub field44;
    char pad45[0xf];
    Stub field54;
    char pad55[7];
    General::SafePointer field5C;
    bool ApplyState();
};
}

// FUNCTION: 0x005060C0
bool Graphics::MaterialPass::ApplyState()
{
    General::SafePointer* sp = &field5C;
    if (sp->value == 0) {
        return field54.GetDword_0x0()->SetMaterialObject(&field44);
    }
    bool r = sp->GetDword_0x0()->SetMaterialObject(&field44);
    sp->Assign(0);
    return r;
}
