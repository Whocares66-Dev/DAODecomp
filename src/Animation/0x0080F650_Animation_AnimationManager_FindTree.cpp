#include <windows.h>
#include <Multithreading/ScopedLock.h>
#include <ResourceHandle.h>
struct FindResult;
namespace std {
class wstring { public: wstring(); ~wstring(); int pad[7]; };
template<class K, class V> class _Tree { public: FindResult find(const wstring& key); int pad[0x8c/4]; };
}
class RefHandle;
namespace Multithreading {
template<class T> class SynchSafePointer : public ResourceHandle {
public:
    SynchSafePointer(void* object);
    ~SynchSafePointer();
    void CommitReference();
    __forceinline void Assign(const ResourceHandle& src) {
        ResourceHandle::operator=(src);
        if (target) CommitReference();
    }
};
}
class String { public: std::wstring* ToLowerAscii(std::wstring* out); };
void _invalid_parameter_noinfo();
struct TreeNode { TreeNode* left; TreeNode* parent; TreeNode* right; std::wstring key; ResourceHandle value; };
struct TreeBody { int unk0; TreeNode* head; };
struct TreeIter {
    TreeBody* cont; TreeNode* ptr;
    TreeIter(const volatile TreeIter& o) : cont(o.cont) { if (!cont) _invalid_parameter_noinfo(); ptr=o.ptr; }
    __forceinline ResourceHandle& operator*() const {
        if (ptr == cont->head) _invalid_parameter_noinfo();
        return ptr->value;
    }
};
struct FindResult { TreeIter it; bool found; };
namespace Animation {
class AnimationManager {
public:
    virtual Multithreading::SynchSafePointer<int> FindTree(String* name);
    int pad4[0x30/4];
    std::_Tree<std::wstring, RefHandle> mapA34;
    Multithreading::Mutex mutexC0;
};
}
// FUNCTION: 0x0080F650
Multithreading::SynchSafePointer<int> Animation::AnimationManager::FindTree(String* name) {
    Multithreading::ScopedLock lock(&mutexC0, false);
    lock.Lock(-1);
    static std::wstring s_keyString;
    name->ToLowerAscii(&s_keyString);
    Multithreading::SynchSafePointer<int> out(0);
    FindResult r = mapA34.find(s_keyString);
    if (r.found) { TreeIter it = r.it; out.Assign(*it); }
    lock.Unlock();
    return out;
}

