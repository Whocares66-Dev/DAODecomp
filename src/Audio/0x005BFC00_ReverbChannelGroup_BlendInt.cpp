// Candidate for 0x005BFC00 ReverbChannelGroup_BlendInt.

extern "C" long long _ftol2_sse(double);

class ReverbChannelGroup {
public:
    char pad0[0x198];
    float blend;
    void BlendInt(int target, int start, int* out);
};

// FUNCTION: 0x005BFC00
void ReverbChannelGroup::BlendInt(int target, int start, int* out)
{
    float s = (float)start;
    s = s + ((float)target - s) * (1.0f - blend);
    *out = (int)s;
}
