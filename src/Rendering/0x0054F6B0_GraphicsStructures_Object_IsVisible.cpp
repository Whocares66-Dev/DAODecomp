#include "Graphics/IRenderable.h"  // verified class header (tools/adopt.py)
#include "Graphics/IAnimatable.h"  // verified class header (tools/adopt.py)
namespace Graphics {




class IBaseObject {
public:
    virtual ~IBaseObject();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual unsigned int GetFlags();
};
}

namespace GraphicsStructures {
class Object : public Graphics::IAnimatable, public Graphics::IRenderable, public Graphics::IBaseObject {
public:
    bool IsVisible();
};
}

// FUNCTION: 0x0054F6B0
bool GraphicsStructures::Object::IsVisible()
{
    Graphics::IBaseObject* base = reinterpret_cast<Graphics::IBaseObject*>(reinterpret_cast<char*>(this) + 8);
    return (base->GetFlags() & 0x20) == 0x20;
}
