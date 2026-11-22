void __cdecl operator_delete(void*) throw();
void __cdecl _invalid_parameter_noinfo();
#include "GRefCountBaseImpl.h"
#include "GFxResource.h"
#include "Messages/MessageReceiver.h"
class GFxMovieDef : public GFxResource { public: __forceinline void AddRef() { reinterpret_cast<GRefCountBaseImpl*>(this)->AddRef(); } };
template<class T> class GPtr { public: T* p; GPtr(T* v = 0):p(v) {} GPtr(const GPtr& v) { if(v.p) v.p->AddRef(); p = v.p; } ~GPtr() { if(p) p->Release(); } };
namespace std {
struct string { int pad; union { char buf[16]; char* ptr; } data; unsigned size, capacity; ~string() { if(capacity >= 16) operator_delete(data.ptr); capacity=15; size=0; data.buf[0]=0; } char* c_str() { return capacity >= 16 ? data.ptr : data.buf; } };
struct wstring { int unk0; wchar_t data[8]; unsigned size, capacity; wstring(const wstring&); ~wstring(); void append(const wchar_t*); string FUN_004C3AE0(); };
template<class K, class V> struct pair { K first; V second; pair(const K& k, const V& v):first(k),second(v) {} };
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
namespace ECBase { class ECString { public: std::wstring text; ECString(const std::wstring& s):text(s) {} ECString Right(unsigned); bool FUN_004C0E80(const wchar_t*); }; }
// GFxLoader.h redeclares GRefCountBaseImpl without AddRef, conflicting with its verified header.
// This function only needs the loader's size and CreateMovie signature.
class GFxImageCreator;
class GFxResourceLib;
class GFxFileConstants {};
class GFxSharedState : public GFxFileConstants {
public:
    virtual void vf00();
    virtual ~GFxSharedState() throw();
    virtual void FUN_0090C2C0(int, void*);
    virtual void vf0C();
    virtual void vf10();
    GFxImageCreator* impl;
    GFxResourceLib* stateBag;
};
class GFxLoader : public GFxSharedState {
public:
    virtual void vf00();
    virtual ~GFxLoader() throw();
    virtual int vfunction6(unsigned);
    int CreateMovie(char*, unsigned);
};
namespace GUI { class ScaleformManager : public Messages::MessageReceiver { public: GFxLoader loader; int unk14; std::map<std::wstring,GPtr<GFxMovieDef> > movieDefs; GPtr<GFxMovieDef> GetMovieDef(const std::wstring&); }; }
// FUNCTION: 0x005146E0
GPtr<GFxMovieDef> GUI::ScaleformManager::GetMovieDef(const std::wstring& name) {
    ECBase::ECString key(name);
    if (key.Right(4).FUN_004C0E80(L".swf") && key.Right(4).FUN_004C0E80(L".gfx"))
        key.text.append(L".swf");
    if (movieDefs.find(name) != movieDefs.end()) return movieDefs.FUN_006003E0(name);
    GPtr<GFxMovieDef> created((GFxMovieDef*)loader.CreateMovie(key.text.FUN_004C3AE0().c_str(), 0));
    movieDefs.insert(name, created);
    return created;
}

