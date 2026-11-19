// Candidate for 0x00A5D870 AnimBase::ForwardModel37. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class AnimModelLods {
public:
    int unk0;
    void* currentModel;
};

class AnimBase {
public:
    struct AnimBaseData {
        int pad0[6];
        AnimModelLods* modelLods;
    } AnimBase_data;
    void CallModelSlot37(void* model, int arg);
    void ForwardModel37(unsigned param_1);
};

// FUNCTION: 0x00A5D870
void AnimBase::ForwardModel37(unsigned param_1)
{
    AnimModelLods* const& l = AnimBase_data.modelLods;
    void* const& m = l->currentModel;
    CallModelSlot37(m, param_1);
}
