#pragma once
#include <stdlib.h>
#include <xmmintrin.h>

namespace Graphics {
class IWindProxy {
public:
    virtual ~IWindProxy();
    virtual void SetPosition(void* position) = 0;
    virtual void vf08() = 0;
};
}

namespace GraphicsStructures {
class SpeedTreeWorld {
public:
    void* GetWindByFraction(void* position, float fraction);
    class WindProxy : public Graphics::IWindProxy {
    public:
        WindProxy(SpeedTreeWorld* world, void* position);
        virtual ~WindProxy() {}
        virtual void SetPosition(void* position);
        virtual void vf08();
        void UpdateWind();

        SpeedTreeWorld* world;
        void* wind;
        int unk0C;
        float position[4];
        float fraction;
    };
};
}
