namespace FMOD {
class Event {
public:
    static void __stdcall set3DOcclusion(Event* self, float directOcclusion, float reverbOcclusion);
};
}

namespace EclipsePrivate {
class CContent_FMOD {
public:
    int pad0[4];
    float directOcclusion;
    float reverbOcclusion;
    int pad1[0x24];
    FMOD::Event* unkA8;
    bool HasEvent(bool flag);
    void SetOcclusion(float directOcclusion, float reverbOcclusion);
};
}

// FUNCTION: 0x005C08D0
void EclipsePrivate::CContent_FMOD::SetOcclusion(float directOcclusion, float reverbOcclusion)
{
    this->directOcclusion = directOcclusion;
    this->reverbOcclusion = reverbOcclusion;
    if (HasEvent(true)) {
        FMOD::Event::set3DOcclusion(unkA8, directOcclusion, reverbOcclusion);
    }
}
