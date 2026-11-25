#include "Graphics/IRenderable.h"  // verified class header (tools/adopt.py)
#include "Graphics/IAnimatable.h"  // verified class header (tools/adopt.py)
#include "Graphics/IBaseObject.h"
#include "GraphicsStructures/Object.h"




// FUNCTION: 0x0054F6B0
bool GraphicsStructures::Object::IsVisible()
{
    Graphics::IBaseObject* base = reinterpret_cast<Graphics::IBaseObject*>(reinterpret_cast<char*>(this) + 8);
    return (base->GetFlags() & 0x20) == 0x20;
}
