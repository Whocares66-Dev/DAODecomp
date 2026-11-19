void* operator_new(unsigned int size);
inline void* operator new(unsigned int, void* p) { return p; }

namespace std {
template<class T>
struct vector {
    void push_back(const T& v);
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
        void UpdateWind();

        SpeedTreeWorld* world;
        void* wind;
        int unk0C;
        float position[4];
        float fraction;
        int unk24[3];
    };

    void* CreateWindProxy(void* position);

    char pad0[0xC];
    std::vector<unsigned int> windProxies;
};

// FUNCTION: 0x00536570
void* SpeedTreeWorld::CreateWindProxy(void* position)
{
    void* mem = operator_new(0x30);
    WindProxy* proxy = mem ? new (mem) WindProxy(this, position) : 0;
    position = proxy;
    proxy->UpdateWind();
    windProxies.push_back((unsigned int&)position);
    return proxy;
}

}
