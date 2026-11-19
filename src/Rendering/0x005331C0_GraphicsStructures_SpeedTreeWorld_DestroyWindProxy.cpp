namespace Core {
class Vector {
public:
    template <class T> void VectorRemoveValue(T const& value);
};
}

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

    void DestroyWindProxy(WindProxy* proxy);

    char pad0[0xC];
    Core::Vector windProxies;
};
}

// FUNCTION: 0x005331C0
void GraphicsStructures::SpeedTreeWorld::DestroyWindProxy(WindProxy* proxy)
{
    WindProxy* p = proxy;
    windProxies.VectorRemoveValue<void*>(proxy);
    if (p != 0) {
        delete p;
    }
}
