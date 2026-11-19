// Candidate for 0x00A5CCC0 AnimBase::SetOrientation. Check: python tools/daocheck.py <this file>

class FacingDirection {
public:
    void SetFromRotation(void* quat);
};

class AnimModel {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void SetOrientation(void* orientation);
};

class AnimModelLods {
public:
    int pad0;
    AnimModel* currentModel;
};

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;
    char pad1[0x1B0 - 0x1C];
    FacingDirection* voiceEmitter;
    bool SetOrientation(void* orientation);
};

// FUNCTION: 0x00A5CCC0
bool AnimBase::SetOrientation(void* orientation)
{
    AnimModel* model = modelLods->currentModel;
    bool result = false;
    if (model) {
        model->SetOrientation(orientation);
        result = true;
    }
    FacingDirection* emitter = voiceEmitter;
    if (emitter) {
        emitter->SetFromRotation(orientation);
    }
    return result;
}
