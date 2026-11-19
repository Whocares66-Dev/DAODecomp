class AnimModelBase {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual AnimModelBase* vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual bool vf32(void* name, void* treeName);
};

class AnimModelLods {
public:
    int pad0;
    AnimModelBase* currentModel;
};

class AnimBase {
public:
    virtual ~AnimBase();
    int pad4[5];
    AnimModelLods* modelLods;
    bool HasAnimationByName(void* name, void* treeName);
};

// FUNCTION: 0x00A5CB50
bool AnimBase::HasAnimationByName(void* name, void* treeName)
{
    AnimModelBase* m = modelLods->currentModel->vf19();
    return m->vf32(name, treeName);
}
