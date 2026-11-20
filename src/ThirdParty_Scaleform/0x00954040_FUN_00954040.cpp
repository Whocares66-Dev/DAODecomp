#include <intrin.h>
class GFxLoadQueueEntryMT {
public:
    char pad4[0x10];
    virtual ~GFxLoadQueueEntryMT() throw();
};
typedef void (__fastcall *ReleaseFn)(void*, int) throw();
class GFxLoadQueueEntryMT_LoadCSS : public GFxLoadQueueEntryMT {
public:
    void* unk14;
    void* unk18;
    virtual ~GFxLoadQueueEntryMT_LoadCSS() throw();
};
// Releases the two CSS resources and destroys the load queue entry.
// FUNCTION: 0x00954040
GFxLoadQueueEntryMT_LoadCSS::~GFxLoadQueueEntryMT_LoadCSS() throw() {
    _ReadWriteBarrier();
    if (unk18) (*(ReleaseFn**)((char*)unk18 + 8))[1](unk18, 0);
    if (unk14) (*(ReleaseFn**)((char*)unk14 + 8))[1](unk14, 0);
}
