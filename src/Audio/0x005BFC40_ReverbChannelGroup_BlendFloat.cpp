// Candidate for 0x005BFC40 ReverbChannelGroup_BlendFloat.

class ReverbChannelGroup {
public:
    char pad0[0x198];
    float blendAmount;
    void BlendFloat(float target, float start, float* out);
};

// FUNCTION: 0x005BFC40
void ReverbChannelGroup::BlendFloat(float target, float start, float* out)
{
    *out = (1.0f - blendAmount) * (target - start) + start;
}
