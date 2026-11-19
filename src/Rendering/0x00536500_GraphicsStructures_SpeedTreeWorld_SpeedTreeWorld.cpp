namespace std {
template<class T> struct vector {
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace ECBase {
template<class T> struct ECDynArray {
    void DeleteAll(bool deleteElements);
};
}

namespace Graphics {
class IWindWorld {
public:
    virtual ~IWindWorld() {}
    virtual void SetWind(void* wind) = 0;
    virtual void Update() = 0;
    virtual void CreateWindProxy() = 0;
    virtual void DestroyWindProxy(void* proxy) = 0;
};
}

namespace GraphicsStructures {
class SpeedTreeWorld : public Graphics::IWindWorld {
public:
    virtual ~SpeedTreeWorld();
    virtual void SetWind(void* wind);
    virtual void Update();
    virtual void CreateWindProxy();
    virtual void DestroyWindProxy(void* proxy);

    int unk0;
    int unk4;
    std::vector<void*> windProxies;  // +0x0C
};
}

// FUNCTION: 0x00536500
GraphicsStructures::SpeedTreeWorld::~SpeedTreeWorld()
{
    ((ECBase::ECDynArray<void*>*)&windProxies)->DeleteAll(true);
}
