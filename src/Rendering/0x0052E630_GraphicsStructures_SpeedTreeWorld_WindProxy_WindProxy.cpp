#include <stdlib.h>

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
    class WindProxy : public Graphics::IWindProxy {
    public:
        WindProxy(void* world, void* position);
        virtual ~WindProxy() {}
        virtual void SetPosition(void* position);
        virtual void vf08();

        void* world;       // +0x04
        void* wind;        // +0x08
        int unk0C;         // +0x0C
        float position[4]; // +0x10
        float fraction;    // +0x20
    };
};
}

// FUNCTION: 0x0052E630
GraphicsStructures::SpeedTreeWorld::WindProxy::WindProxy(void* world, void* position)
{
    this->world = world;
    wind = 0;
    float* p = (float*)position;
    this->position[0] = p[0];
    this->position[1] = p[1];
    this->position[2] = p[2];
    fraction = (float)rand() / 32767.0;
}
