namespace Graphics {

class IWindWorld {
public:
    virtual void vf00();
    virtual unsigned vf04();
    virtual void* vf08(unsigned t);
};

}

namespace GraphicsStructures {

class SpeedTreeWorld {
public:
    void* GetWindByFraction(void* position, float fraction);

    int unk0;
    Graphics::IWindWorld* windWorld;   // +0x04
    float unk8;              // +0x08
    char pad0[0x4];
};

// FUNCTION: 0x0052D060
void* SpeedTreeWorld::GetWindByFraction(void* position, float fraction)
{
    if (windWorld != 0) {
        unsigned n = windWorld->vf04();
        if (n > 0) {
            double d = fraction - 0.00001f;
            float f = (float)n;
            unsigned t = (unsigned)(f * d);
            return windWorld->vf08(t);
        }
    }
    return 0;
}

}
