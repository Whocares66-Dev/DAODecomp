#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
class SharedStateOwner : public GRefCountBaseImpl { public:
    void FUN_0094DE00();
};
class GFxSharedState {
public:
    virtual ~GFxSharedState() {}
};
typedef void (__fastcall *ReleaseFn)(void*, int);
__forceinline void release(void* p) {
    if (p) (*(ReleaseFn**)((char*)p + 8))[1](p, 0);
}
// Releases four state references and destroys the shared state and reference-counted base.
// FUNCTION: 0x0094DE00
void SharedStateOwner::FUN_0094DE00()
{
    void** states = (void**)((char*)this + 0x14);
    release(states[3]);
    release(states[2]);
    release(states[1]);
    release(states[0]);
    GFxSharedState* shared = this ? (GFxSharedState*)((char*)this + 0x10) : 0;
    shared->GFxSharedState::~GFxSharedState();
    this->GRefCountBaseImpl::~GRefCountBaseImpl();
}
