#include "Renderer/FrameBufferEffect.h"
#include "Renderer/FrameBufferResource.h"
typedef WStringMap<Renderer::FrameBufferResource *> RMap;
// Begin with the empty case first (the branch order here: jne to the begin()
// path).
static __forceinline void BeginE(RMap &m, RMap::Iterator &it)
{
    if (m.map.empty())
        it.valid = false;
    else
    {
        it.it = m.map.begin();
        it.valid = true;
    }
}
// FUNCTION: 0x0045F8A0
void Renderer::FrameBufferEffect::BlendFrom(void *otherPtr, float duration)
{
    FrameBufferEffect *other = (FrameBufferEffect *)otherPtr;
    if (other && other->name == name)
    {
        RMap::Iterator i, j;
        RMap &b = other->resources;
        BeginE(resources, i);
        BeginE(b, j);
        while (i.valid)
        {
            resources.Value(i)->BlendFrom(b.Value(j), duration);
            resources.Next(i);
            b.Next(j);
        }
    }
}
