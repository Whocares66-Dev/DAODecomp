#include <windows.h>
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); char pad[12]; };
namespace GMemory { void __stdcall Free(void*); }
void __fastcall FUN_00924950(void*);
struct RefData { int unk0, unk4; LONG refs; };
struct CallData { int unk0, unk4; void (__fastcall **unk8)(CallData*, int); };
struct RefPtr { RefData* p; ~RefPtr() throw() { RefData* q = p; if (InterlockedExchangeAdd(&q->refs, -1) - 1 == 0) GMemory::Free(q); } };
struct CallPtr { CallData* p; ~CallPtr() throw() { if (p) p->unk8[1](p, 0); } };
struct OtherPtr { void* p; ~OtherPtr() throw() { if (p) FUN_00924950(p); } };
class GFxTextFormat : public GRefCountBaseImpl {
public:
    RefPtr unk10;
    RefPtr unk14;
    CallPtr unk18;
    OtherPtr unk1C;
    virtual ~GFxTextFormat() throw();
};
// Releases the format's referenced resources.
// FUNCTION: 0x00925640
GFxTextFormat::~GFxTextFormat() throw() {}
