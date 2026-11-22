#define SetRefCountMode(...) SetRefCountMode(__VA_ARGS__); void AddRef()
#include "GFxLoader.h"  // verified class header (tools/adopt.py)
#undef SetRefCountMode
#include <xstring>
// Complete the game-specific overloads omitted from the wide-string specialization.
#define replace(...) append(const wchar_t*); bool FUN_004C0E80(const wchar_t*); std::string FUN_004C3AE0(); basic_string& replace(__VA_ARGS__)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef replace
void __cdecl _invalid_parameter_noinfo();
#include "GFxResource.h"
#include "Messages/MessageReceiver.h"
class GFxMovieDef : public GFxResource { public: __forceinline void AddRef() { reinterpret_cast<GRefCountBaseImpl*>(this)->AddRef(); } };
template<class T> class GPtr { public: T* p; GPtr(T* v = 0):p(v) {} GPtr(const GPtr& v) { if(v.p) v.p->AddRef(); p = v.p; } ~GPtr() { if(p) p->Release(); } };
namespace std {
template<class K, class V> struct map {
    int unk0; void* head; int pad[9];
    struct const_iterator {
        const map* owner; void* node;
        const_iterator(void* n, const map* m):node(n) { if(!m) _invalid_parameter_noinfo(); owner=m; }
        bool operator==(const const_iterator& b) const { if(!(owner && owner == b.owner)) _invalid_parameter_noinfo(); return node == b.node; }
        bool operator!=(const const_iterator& b) const { return !(*this == b); }
    };
    struct iterator : public const_iterator {
        iterator(void* n, const map* m):const_iterator(n,m) {}
    };
    iterator end() { return iterator(head, this); }
    iterator find(const K&);
    V& FUN_006003E0(const K&);
    struct InsertResult { iterator position; bool inserted; };
    InsertResult insert(const pair<const K,V>&);
    __declspec(noinline) bool insert(const K& k, const V& v) { return insert(pair<const K,V>(k,v)).inserted; }
};
}

struct PathStorageTag {};
__forceinline void* operator new(size_t, void* storage, PathStorageTag) { return storage; }
namespace GUI { class ScaleformManager : public Messages::MessageReceiver { public: GFxLoader loader; int unk14; std::map<std::wstring,GPtr<GFxMovieDef> > movieDefs; GPtr<GFxMovieDef> GetMovieDef(const std::wstring&); }; }
// FUNCTION: 0x005146E0
GPtr<GFxMovieDef> GUI::ScaleformManager::GetMovieDef(const std::wstring& name) {
    struct LocalPath {
        __declspec(align(4)) wchar_t storage[sizeof(ECBase::ECString) / sizeof(wchar_t)];
        __forceinline LocalPath(const std::wstring& name) { new (storage, PathStorageTag()) ECBase::ECString((const ECBase::ECString&)name); }
        __forceinline ECBase::ECString& get() { return *reinterpret_cast<ECBase::ECString*>(storage); }
        __forceinline ~LocalPath() { get().~ECString(); }
    } local(name);
    ECBase::ECString& key = local.get();
    if (key.Right(4).FUN_004C0E80(L".swf") && key.Right(4).FUN_004C0E80(L".gfx"))
        key.append(L".swf");
    if (movieDefs.find(name) != movieDefs.end()) return movieDefs.FUN_006003E0(name);
    GPtr<GFxMovieDef> created((GFxMovieDef*)loader.CreateMovie((char*)key.FUN_004C3AE0().c_str(), 0));
    movieDefs.insert(name, created);
    return created;
}

