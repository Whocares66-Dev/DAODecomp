namespace std {
template<class T>
struct vector {
    vector(int alloc);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Graphics {
class IWindWorld {
public:
    virtual ~IWindWorld();
    virtual void SetWind(void* wind) = 0;
    virtual void Update() = 0;
    virtual void CreateWindProxy() = 0;
    virtual void DestroyWindProxy(void* proxy) = 0;
};
}

namespace GraphicsStructures {
class SpeedTreeWorld : public Graphics::IWindWorld {
public:
    SpeedTreeWorld();
    virtual ~SpeedTreeWorld();
    virtual void SetWind(void* wind);
    virtual void Update();
    virtual void CreateWindProxy();
    virtual void DestroyWindProxy(void* proxy);

    int unk4;
    float unk8;
    std::vector<unsigned int> windProxies;
};
}

// FUNCTION: 0x005364A0
GraphicsStructures::SpeedTreeWorld::SpeedTreeWorld()
    : unk4(0), unk8(0.0f), windProxies(0)
{
}
