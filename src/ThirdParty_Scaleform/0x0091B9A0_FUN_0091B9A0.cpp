#include "GFxResource.h"  // verified class header (tools/adopt.py)

struct Result { int kind; GFxResource* resource; };

__forceinline Result* init(Result* r) { r->kind = 0; r->resource = 0; return r; }
struct Key { unsigned value; Key(const Key& k) : value(k.value) {} };
struct Lookup { bool FUN_0091A880(Result*, Key); };

struct Collection { void FUN_0091D8C0(GFxResource*, void*); };
struct Context { char pad[0x1c]; Lookup* lookup; };
__forceinline Lookup* prepare(Lookup* p, Result* r) { init(r); return p; }
__forceinline bool find(Context* p, Result* r, Key k) { return prepare(p->lookup,r)->FUN_0091A880(r, k); }
struct State { char pad[0x10]; Context* context; char pad14[8]; Collection collection; bool FUN_0091B9A0(Key, void*, int); };
// Looks up a resource and adds it to the collection when found.
// FUNCTION: 0x0091B9A0
bool State::FUN_0091B9A0(Key key, void* out, int unused) {
    Result r;
    if (find(context, &r, key)) {
        GFxResource* resource = ((volatile Result*)&r)->resource;
        collection.FUN_0091D8C0(resource, out);
        if (!r.kind && resource) resource->Release();
        return true;
    }
    if (!r.kind && r.resource) r.resource->Release();
    return false;
}






