class AnimModelBase;

class AnimModelBase {
public:
    virtual void vf00();
    virtual void vf04();
    virtual int vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual int vf1c();
    virtual int vf20();
    virtual void vf24();
    virtual int vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual int vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual AnimModelBase* vf54();
};

class AnimModelLods {
public:
    char pad0[4];
    AnimModelBase* currentModel;
    void RequestLodModel(int level, int role, int a, int b, int c, int d);
    void RequestLodLikeCurrent(int lod, int reason);
};

// FUNCTION: 0x00A68640
void AnimModelLods::RequestLodLikeCurrent(int lod, int reason)
{
    if (lod != -1) {
        int a = currentModel->vf08();
        int iVar1 = currentModel->vf54() != 0 ? currentModel->vf54()->vf28() : 0;
        int b = currentModel->vf3c();
        int c = -1;
        if (currentModel->vf54() != 0) {
            AnimModelBase* p = currentModel->vf54();
            c = p->vf20();
        }
        RequestLodModel(lod, reason, a, b, c, iVar1);
    }
}
