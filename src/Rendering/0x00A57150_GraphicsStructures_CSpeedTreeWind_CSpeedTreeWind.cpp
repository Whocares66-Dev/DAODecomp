namespace Core {
class PointerArray {
public:
    void *data;
    int count;
    void Free() throw();
    ~PointerArray() throw() { Free(); }
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

namespace GraphicsStructures {
class CSpeedTreeWind;
}

namespace Graphics {
class IWindInstanceContainer {
public:
    virtual ~IWindInstanceContainer() {}
    virtual void GetParam() = 0;
    virtual GraphicsStructures::CSpeedTreeWind* GetWindInstance(unsigned int index) = 0;
    virtual void Advance(float time, void* cameraDirection, bool a, bool b) = 0;
};
}

namespace GraphicsStructures {
class CSpeedTreeWind : public Graphics::IWindInstanceContainer {
public:
    class WindInstance {
    public:
        virtual ~WindInstance() {}
    };
    char pad0[0xCC];
    Core::PointerArray windInstances;
    virtual ~CSpeedTreeWind();
    virtual void GetParam();
    virtual CSpeedTreeWind* GetWindInstance(unsigned int index);
    virtual void Advance(float time, void* cameraDirection, bool a, bool b);
};
}

// FUNCTION: 0x00A57150
GraphicsStructures::CSpeedTreeWind::~CSpeedTreeWind()
{
    unsigned int count = windInstances.count;
    unsigned int i = 0;
    if (count > 0) {
        do {
            WindInstance** pp;
            if (i >= (unsigned int)windInstances.count) {
                pp = &ECBase::ECDynArray<WindInstance*>::s_default;
            } else {
                pp = ((WindInstance**)windInstances.data) + i;
            }
            WindInstance* inst = *pp;
            if (inst != 0) {
                delete inst;
            }
            i = i + 1;
        } while (i < count);
    }

}
