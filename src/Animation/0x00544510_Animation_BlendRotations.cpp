// Candidate for 0x00544510 Animation::BlendRotations.

class Animation {
public:
    struct Quat {
        float x;
        float y;
        float z;
        float w;
    };
    class ModelAnimationNode {
    public:
        float* SampleRotation(void* out, unsigned short time, void* cache, void* entry);
    };
    float* GetNeutralRotation();
    void AccumulateWeightedRotation(void* accum, Quat* quat, float* totalWeight, float weight);

    float BlendRotations(float* out, void* entries, unsigned int count, void* tracks, unsigned int trackBase);
};

// FUNCTION: 0x00544510
float Animation::BlendRotations(float* out, void* entries, unsigned int count, void* tracks, unsigned int trackBase)
{
    float total;
    Animation::Quat sample;
    Animation::Quat buf;
    float* pfVar2 = GetNeutralRotation();
    sample.x = pfVar2[0];
    sample.y = pfVar2[1];
    sample.z = pfVar2[2];
    sample.w = pfVar2[3];
    total = 0.0f;
    pfVar2 = GetNeutralRotation();
    out[0] = pfVar2[0];
    out[1] = pfVar2[1];
    out[2] = pfVar2[2];
    out[3] = pfVar2[3];
    if (count > 0) {
        float* p = (float*)((char*)entries + 0xc);
        unsigned int n = count;
        do {
            float weight = *p;
            unsigned int idx = *(unsigned short*)(p + 1);
            if (idx != 0xffffffff && weight > 0.0f) {
                unsigned int* track = (unsigned int*)((char*)tracks + (idx + trackBase) * 8);
                Animation::ModelAnimationNode* keys = (Animation::ModelAnimationNode*)track[0];
                if (keys != 0) {
                    float* s = keys->SampleRotation((void*)&buf, *(unsigned short*)((char*)p + 6), track + 1, p - 3);
                    sample.x = s[0];
                    sample.y = s[1];
                    sample.z = s[2];
                    sample.w = s[3];
                    AccumulateWeightedRotation(out, &sample, &total, weight);
                }
            }
            p += 5;
            n = n - 1;
        } while (n != 0);
    }
    return total;
}
