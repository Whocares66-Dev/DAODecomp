#include <map>
#include <string>

namespace Renderer {
class FrameBufferResource {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual ~FrameBufferResource();
};
}

typedef std::map<std::wstring, Renderer::FrameBufferResource*>::_Mybase Tree;
template<> void Tree::_Erase(_Nodeptr);
template<> __declspec(noinline) Tree::const_iterator& Tree::const_iterator::operator++() {
    _Inc();
    return *this;
}

namespace Renderer {
class FrameBufferEffect : public std::map<std::wstring, FrameBufferResource*> {
public:
    void DeleteResources();
};
}

// FUNCTION: 0x0045FD50
void Renderer::FrameBufferEffect::DeleteResources()
{
    for (iterator it = begin(); it != end(); ++it) {
        delete it->second;
    }
    clear();
}
