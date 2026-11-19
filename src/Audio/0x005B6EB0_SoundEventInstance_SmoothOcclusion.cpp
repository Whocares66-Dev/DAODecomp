class SoundEventInstance {
public:
    char pad0[0x24];
    float occlusionDirectWanted;
    float occlusionReverbWanted;
    float occlusionDirectApplied;
    float occlusionReverbApplied;

    void SetOcclusion(float direct, float reverb);
    void SmoothOcclusion(float dt);
};

// FUNCTION: 0x005B6EB0
void SoundEventInstance::SmoothOcclusion(float dt)
{
    float fVar1;
    float reverb;

    if (occlusionDirectWanted == occlusionDirectApplied) {
        return;
    }
    if (dt > 0.0f) {
        if (occlusionDirectApplied > occlusionDirectWanted) {
            fVar1 = occlusionDirectApplied - dt * 1.2000000476837158;
            occlusionDirectApplied = fVar1;
            if (!(fVar1 < occlusionDirectWanted)) goto LAB_005b6f33;
        }
        else {
            fVar1 = dt * 1.2000000476837158 + occlusionDirectApplied;
            occlusionDirectApplied = fVar1;
            if (!(occlusionDirectWanted < fVar1)) goto LAB_005b6f33;
        }
    }
    occlusionDirectApplied = occlusionDirectWanted;
LAB_005b6f33:
    reverb = occlusionReverbWanted;
    occlusionReverbApplied = reverb;
    SetOcclusion(occlusionDirectApplied, reverb);
}
