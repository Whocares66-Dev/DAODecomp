namespace GraphicsStructures {
class Object {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual int vf10(void* a);
    void SetCrustFollowedObject(void* target);
};

class ObjectAttachDependency {
public:
    char pad0[4];
    Object* target;          // +0x4
    int targetNode;          // +0x8
    int unk0C[7];            // +0xC (name, std::wstring-sized)
    int unk28;
    Object* child;           // +0x2C
    void SetTarget(void* target);
};
}

// FUNCTION: 0x00568EF0
void GraphicsStructures::ObjectAttachDependency::SetTarget(void* target)
{
    this->target = (Object*)target;
    if (target != 0) {
        child->SetCrustFollowedObject(target);
        int r = ((Object*)this->target)->vf10(&unk0C);
        if (r != 0) {
            this->targetNode = r;
        }
    }
}
