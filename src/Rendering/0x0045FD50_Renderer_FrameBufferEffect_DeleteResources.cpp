#include "Renderer/FrameBufferEffect.h"
#include <map>
#include <string>
// Keep the header's layout-only string distinct from the native map key type.
#include "Renderer/FrameBufferResource.h"

typedef std::map<std::wstring, Renderer::FrameBufferResource*> ResourceMap;
typedef ResourceMap::_Mybase Tree;
template<> void Tree::_Erase(_Nodeptr);
// FUNCTION: 0x0045FD50
void Renderer::FrameBufferEffect::DeleteResources() {
    ResourceMap* self = reinterpret_cast<ResourceMap*>(this);
    for (ResourceMap::iterator it = self->begin(); it != self->end(); it._Inc()) delete it->second;
    self->clear();
}
