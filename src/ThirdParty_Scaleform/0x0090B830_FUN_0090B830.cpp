#include "GFxResource.h"
struct GEvent { void Wait(int); };

struct Object {
    int pad0[6];
    GFxResource* volatile ref;
    int pad1[3];
    GEvent event;
    GFxResource* GetRef();
};
// Returns and retains the object stored at +0x18 after waiting on its event at +0x28.
// FUNCTION: 0x0090B830
GFxResource* Object::GetRef() {
    event.Wait(-1);
    if (ref) ref->AddRef();
    return ref;
}
