class AnimWeightRequests {
public:
    void SetRequest(unsigned int slot, int mode, float weight, float blendTime);
};

class AnimBase {
public:
    char pad0[0x208];
    AnimWeightRequests weightRequests;
    void SetWeightRequest(int slot, int mode, float value, float blend);
};

// FUNCTION: 0x0069F620
void AnimBase::SetWeightRequest(int slot, int mode, float value, float blend)
{
    weightRequests.SetRequest(slot, mode, value, blend);
}
