#include <map>
#include <string>
namespace Renderer {
class FrameBufferResource { public: virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual ~FrameBufferResource(); };
class FrameBufferEffect { public: void DeleteResources(); private: char pad0[0x34]; std::map<std::wstring, FrameBufferResource*> resources; };
}
typedef std::map<std::wstring, Renderer::FrameBufferResource*> ResourceMap;
typedef ResourceMap::_Mybase Tree;
template<> void Tree::_Erase(_Nodeptr);
// FUNCTION: 0x0045FD50
void Renderer::FrameBufferEffect::DeleteResources() {
    ResourceMap* self = reinterpret_cast<ResourceMap*>(this);
    for (ResourceMap::iterator it = self->begin(); it != self->end(); it._Inc()) delete it->second;
    self->clear();
}
