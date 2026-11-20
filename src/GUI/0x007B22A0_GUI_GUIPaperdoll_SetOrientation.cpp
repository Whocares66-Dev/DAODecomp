namespace SmartData {
class Attribute {
public:
    int unk0;
    void* Get();  // 0x0053CC40
};
}

class ModelObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void SetOrientation(float* q);  // slot 7 (+0x1c)
};

class CCObject {
public:
    void* GetModelObject();  // 0x006958D0
};

namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x5c];
    SmartData::Attribute attr5c;
    char pad1[0x120 - 0x60];
    float field_0x120;
    float field_0x124;
    float field_0x128;
    float field_0x12C;
    void SetOrientation(float* quaternion);
};
}

// FUNCTION: 0x007B22A0
void GUI::GUIPaperdoll::SetOrientation(float* quaternion)
{
    float* dst = &field_0x120;
    dst[0] = quaternion[0];
    dst[1] = quaternion[1];
    dst[2] = quaternion[2];
    dst[3] = quaternion[3];
    if (attr5c.Get() != 0) {
        CCObject* obj = (CCObject*)attr5c.Get();
        ModelObject* model = (ModelObject*)obj->GetModelObject();
        char* o = model ? (char*)model - 8 : 0;
        ((ModelObject*)(o + 8))->SetOrientation(dst);
    }
}


