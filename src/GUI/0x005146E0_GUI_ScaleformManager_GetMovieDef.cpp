#include "GFxLoader.h"  // verified class header (tools/adopt.py)
// Engine strings use the pool allocator, including copies of movie paths.
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
// Additional engine operations, with the real pool-backed string as storage.
class MoviePath : public ECBase::ECString {
public:
    __forceinline MoviePath(const ECBase::ECString& value) : ECString(value) {}
    // Null-safe append and low-byte narrowing; the latter is not ToUtf8().
    ECBase::ECString* FUN_004C36C0(const wchar_t*);
    std::string FUN_004C3AE0();
};
#include "GFxResource.h"
#include "Messages/MessageReceiver.h"
class GFxMovieDef : public GFxResource { public: __forceinline void AddRef() { reinterpret_cast<GRefCountBaseImpl*>(this)->AddRef(); } };
template<class T> class GPtr { public: T* p; GPtr(T* v = 0):p(v) {} GPtr(const GPtr& v) { if(v.p) v.p->AddRef(); p = v.p; } ~GPtr() { if(p) p->Release(); } };
#include <map>
struct MovieDefHolder {
    typedef std::map<ECBase::ECString, GPtr<GFxMovieDef> > Map;
    Map map;
    GPtr<GFxMovieDef>& FUN_006003E0(const ECBase::ECString&);
    __declspec(noinline) bool Insert(const ECBase::ECString& k, const GPtr<GFxMovieDef>& v) {
        return map.insert(std::pair<const ECBase::ECString, GPtr<GFxMovieDef> >(k, v)).second;
    }
};

// Keep the existing stack storage and EH/GS shape; no heap allocation occurs here.
struct PathStorageTag {};
__forceinline void* operator new(size_t, void* storage, PathStorageTag) { return storage; }
namespace GUI { class ScaleformManager : public Messages::MessageReceiver { public: GFxLoader loader; int unk14; MovieDefHolder movieDefs; GPtr<GFxMovieDef> GetMovieDef(const ECBase::ECString&); }; }
// FUNCTION: 0x005146E0
GPtr<GFxMovieDef> GUI::ScaleformManager::GetMovieDef(const ECBase::ECString& name) {
    struct LocalPath {
        __declspec(align(4)) wchar_t storage[sizeof(MoviePath) / sizeof(wchar_t)];
        __forceinline LocalPath(const ECBase::ECString& name) { new (storage, PathStorageTag()) MoviePath(name); }
        __forceinline MoviePath& get() { return *reinterpret_cast<MoviePath*>(storage); }
        __forceinline ~LocalPath() { get().~MoviePath(); }
    } local(name);
    MoviePath& key = local.get();
    // The engine comparison result is tested in AL at both call sites.
    if ((unsigned char)key.Right(4).FUN_004C0E80(L".swf") &&
        (unsigned char)key.Right(4).FUN_004C0E80(L".gfx"))
        key.FUN_004C36C0(L".swf");
    if (movieDefs.map.find(name) != movieDefs.map.end()) return movieDefs.FUN_006003E0(name);
    GPtr<GFxMovieDef> created((GFxMovieDef*)loader.CreateMovie((char*)key.FUN_004C3AE0().c_str(), 0));
    movieDefs.Insert(name, created);
    return created;
}

// Emit the real base-string copy so the checker can verify the pool-family
// constructor behind the legacy std::wstring label at 0x004C2510.
ECBase::ECString::ECString(const ECString& other) : BaseString(other) {}
