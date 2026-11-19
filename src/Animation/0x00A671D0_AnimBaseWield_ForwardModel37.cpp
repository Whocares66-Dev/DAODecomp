class AnimModelLods {
public:
    int unk0;
    void* currentModel;
};

class AnimBase {
public:
    virtual ~AnimBase();
    void CallModelSlot37(void* model, int arg);
    void ForwardModel37(unsigned param_1);
};

class AnimBaseWield : public AnimBase {
public:
    char pad0[0x230 - 4];
    AnimModelLods* weaponLods[2];
    void ForwardModel37(unsigned param_1);
};

// FUNCTION: 0x00A671D0
void AnimBaseWield::ForwardModel37(unsigned param_1)
{
    AnimModelLods** p = weaponLods;
    int i = 2;
    do {
        if (*p != 0) {
            void* model = (*p)->currentModel;
            if (model != 0) {
                AnimBase::CallModelSlot37(model, param_1);
            }
        }
        ++p;
    } while (--i != 0);
    AnimBase::ForwardModel37(param_1);
}
