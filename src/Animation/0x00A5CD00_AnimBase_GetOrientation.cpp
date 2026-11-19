class AnimModel {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void* GetRootQuat(void* out);
};

class AnimModelLods {
public:
    int pad0;
    AnimModel* currentModel;
};

struct Quat4 {
    float x;
    float y;
    float z;
    float w;
};

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;
    void* GetOrientation(void* outQuat);
};

// FUNCTION: 0x00A5CD00
void* AnimBase::GetOrientation(void* outQuat)
{
    Quat4* out = (Quat4*)outQuat;
    Quat4 tmp;
    AnimModelLods* lods = modelLods;
    void* model = lods->currentModel;
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    out->w = 1.0f;
    if (model) {
        Quat4* r = (Quat4*)lods->currentModel->GetRootQuat(&tmp);
        out->x = r->x;
        out->y = r->y;
        out->z = r->z;
        out->w = r->w;
    }
    return outQuat;
}
