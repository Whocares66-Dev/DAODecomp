class AnimBase {
public:
    virtual ~AnimBase();
    virtual void AddToScene(void* scene);
    void* GetSceneInstance();
};

class AnimHolder {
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
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual AnimBase* GetAnimation();
};

class CCObject {
public:
    char pad0[0x70];
    AnimHolder animHolder;
    void UpdateRoom();
    void ClearModelStateMasks();
    void AddToScene(void* scene);
};

// FUNCTION: 0x00696F00
void CCObject::AddToScene(void* scene)
{
    if (scene != 0) {
        AnimBase* anim = animHolder.GetAnimation();
        if (anim != 0) {
            if (scene != anim->GetSceneInstance()) {
                anim->AddToScene(scene);
                ClearModelStateMasks();
            }
        }
        UpdateRoom();
    }
}
