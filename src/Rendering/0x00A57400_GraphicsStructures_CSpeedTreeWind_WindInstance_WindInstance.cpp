#include "Math/Matrix4x4f.h"  // verified class header (tools/adopt.py)
namespace Math {

class Matrix4x4fArray {
public:
    int pad[2];
    ~Matrix4x4fArray();
};
}

namespace Core {
class PointerArray {
public:
    int pad[3];
    void Free() throw();
    ~PointerArray() throw() { Free(); }
};
}

namespace Graphics {
class IWindInstance {
public:
    virtual ~IWindInstance() {}
    virtual void vf04() = 0;
    virtual void GetSmoothedOscillationValues(float* out3) = 0;
    virtual void vf0C() = 0;
    virtual void* GetWindMatrix(unsigned int index) = 0;
    virtual void vf14() = 0;
    virtual void* GetLeafAngleMatrix(unsigned int index) = 0;
    virtual bool GetRustleAngles(void* out) = 0;
    virtual bool GetRockAngles(void* out) = 0;
    virtual void GetElapsedTime() = 0;
    virtual void* GetOwnerParameters() = 0;
};
}

namespace GraphicsStructures {
namespace CSpeedTreeWind {
class WindInstance : public Graphics::IWindInstance {
public:
    virtual ~WindInstance();
    virtual void vf04();
    virtual void GetSmoothedOscillationValues(float* out3);
    virtual void vf0C();
    virtual void* GetWindMatrix(unsigned int index);
    virtual void vf14();
    virtual void* GetLeafAngleMatrix(unsigned int index);
    virtual bool GetRustleAngles(void* out);
    virtual bool GetRockAngles(void* out);
    virtual void GetElapsedTime();
    virtual void* GetOwnerParameters();
    int pad0[(0x18 - 4) / 4];
    Core::PointerArray field_0x18;
    Core::PointerArray field_0x24;
    Core::PointerArray rockAngles;
    Core::PointerArray rustleAngles;
    int pad1[(0x88 - 0x48) / 4];
    Math::Matrix4x4fArray windMatrices;
    Math::Matrix4x4fArray leafAngleMatrices;
    float phase;
};
}
}

// FUNCTION: 0x00A57400
GraphicsStructures::CSpeedTreeWind::WindInstance::~WindInstance()
{
}
