// Candidate for 0x00696AB0 CCObject::ClearModelStateMasks.

class ModelObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void* vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64(double value, unsigned int mask);
};

class CCObject {
public:
    void* GetModelObject();
    void ClearModelStateMasks();
};

// FUNCTION: 0x00696AB0
void CCObject::ClearModelStateMasks()
{
    ModelObject* m = (ModelObject*)GetModelObject();
    if (m != 0) {
        ModelObject* p = (ModelObject*)m->vf4C();
        if (p != 0) {
            p->vf64(0.0, 0x100);
            p->vf64(0.0, 1);
            p->vf64(0.0, 0x10000);
            p->vf64(0.0, 0x10);
            p->vf64(0.0, 0x1000);
            p->vf64(0.0, 0);
        }
    }
}
