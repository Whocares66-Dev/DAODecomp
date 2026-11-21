#include <windows.h>

class RefHandle { public: int unk0, unk4; };
namespace std {
class wstring;
template<class K, class V> class _Tree {
public:
    struct _Node { int pad0[10]; V value; };
    int unk0;
    _Node* head;
    int pad8[10];
    void find(void* out, const K& key);
};
}

class SafePointerNameMap {
public:
    char pad0[0x30];
    RefHandle& FindOrDefault(const std::wstring& name);
};

namespace Graphics { class Texture; }
class ResourceHandle {
public:
    Graphics::Texture* object;
    unsigned char weak;
    ResourceHandle& operator=(const ResourceHandle& p);
};
namespace Multithreading {
template<class T> class SynchSafePointer : public ResourceHandle {
public:
    SynchSafePointer(void* object);
    SynchSafePointer(const SynchSafePointer&);
    ~SynchSafePointer();
    void CommitReference();
};
}
void _invalid_parameter_noinfo();

namespace TexManager {
class TextureManager {
public:
    virtual ~TextureManager();
    std::_Tree<std::wstring, RefHandle> map04;
    SafePointerNameMap map34;
    Multithreading::SynchSafePointer<Graphics::Texture> FindCachedTexture(const std::wstring& name);
};
}

struct FindRes {
    std::_Tree<std::wstring, RefHandle>* volatile first;
    std::_Tree<std::wstring, RefHandle>::_Node* volatile second;
    unsigned char found;
};

// FUNCTION: 0x00845600
Multithreading::SynchSafePointer<Graphics::Texture> TexManager::TextureManager::FindCachedTexture(const std::wstring& name)
{
    FindRes r;
    Multithreading::SynchSafePointer<Graphics::Texture> out(0);
    this->map04.find(&r, name);
    RefHandle* node;
    if (r.found) {
        std::_Tree<std::wstring, RefHandle>* first = r.first;
        if (first == 0) {
            _invalid_parameter_noinfo();
        }
        std::_Tree<std::wstring, RefHandle>::_Node* second = r.second;
        if (second == first->head) {
            _invalid_parameter_noinfo();
        }
        node = &second->value;
        out.ResourceHandle::operator=(*(const ResourceHandle*)node);
    } else {
        out.ResourceHandle::operator=(*(const ResourceHandle*)&this->map34.FindOrDefault(name));
    }

    if (out.object != 0) {
        out.CommitReference();
    }
    return out;
}




