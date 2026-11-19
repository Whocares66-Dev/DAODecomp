#include <xmmintrin.h>

namespace Graphics {
class IWindProxy {
public:
    virtual ~IWindProxy();
    virtual void SetPosition(void* position) = 0;
    virtual void vf08() = 0;
};
}

class Vector3 {
public:
    static bool NotEquals(const void* a, const void* b);
};

namespace GraphicsStructures {
class SpeedTreeWorld {
public:
    void* GetWindByFraction(void* position, float fraction);

    class WindProxy : public Graphics::IWindProxy {
    public:
        WindProxy(void* world, void* position);
        virtual ~WindProxy() {}
        virtual void SetPosition(void* position);
        virtual void vf08();

        SpeedTreeWorld* world;   // +0x04
        void* wind;              // +0x08
        int unk0C;               // +0x0C
        float position[4];       // +0x10
        float fraction;          // +0x20
    };
};
}

// FUNCTION: 0x0052E680
void GraphicsStructures::SpeedTreeWorld::WindProxy::SetPosition(void* pos)
{
    if (Vector3::NotEquals(pos, &position[0])) {
        wind = world->GetWindByFraction(pos, fraction);
        *(__m128*)&position[0] = *(__m128*)pos;
    }
}
