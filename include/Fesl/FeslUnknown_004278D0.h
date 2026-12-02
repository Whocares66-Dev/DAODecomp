#pragma once

#include "Fesl/FeslUnknown_00421660.h"
#include "Fesl/FeslUnknown_00431180.h"
#include "Fesl/GameSummaryService.h"

class ServiceHubImpl;

namespace Fesl
{

class FeslUnknown_0041F960;
struct LegacyCommand;

// The FESL game summary ("gsum") service: GetSessionId, StartReport, AddGameEvents and the other summary requests
// (command table 0x00422F20). The factory at 0x00427DC0 allocates 0xC bytes: primary vftable 0x00AE3BD8 (19 slots)
// and the FeslUnknown_00421660 base at +4 (vftable 0x00AE3BC4, hub at +8). Slots marked "unread" have not had
// their parameters read from the exe yet.
class FeslUnknown_004278D0 : public FeslUnknown_00431180, public FeslUnknown_00421660
{
  public:
    // One AddGameEvents event (0x50 bytes).
    struct Event
    {
        __int64 userId; // +0x00
        char type[64];  // +0x08
        unsigned time;  // +0x48
        int unk4C;
    };

    // An event's attribute list.
    struct Attributes
    {
        unsigned count;
        const GameSummaryField *fields;
    };

    virtual int vf00();                                        // slot 0, 0x00428460 (folded)
    virtual LegacyCommand *vf04(FeslUnknown_0041F960 *fields); // slot 1, 0x004278D0
    virtual __forceinline ~FeslUnknown_004278D0()
    {
    } // slot 2, 0x0042B840 (folded scalar deleting)
    virtual void FUN_00427980(); // slot 3, 0x00427980 (unread)
    virtual void FUN_004279C0(); // slot 4, 0x004279C0 (unread)
    virtual void FUN_0042C4A0(); // slot 5, 0x0042C4A0 (unread)
    virtual void FUN_0042C580(); // slot 6, 0x0042C580 (unread)
    virtual void FUN_0042C620(); // slot 7, 0x0042C620 (unread)
    virtual void FUN_0042C910(); // slot 8, 0x0042C910 (unread)
    // slot 9, 0x0042C7B0: AddGameEvents with one attribute list per event.
    virtual void FUN_0042C7B0(FeslUnknown_0041F960 *fields, const char *sessionId, const Event *events,
                              const Attributes *attributes, unsigned count);
    virtual void FUN_00427A10(); // slot 10, 0x00427A10 (unread)
    virtual void FUN_00427B00(); // slot 11, 0x00427B00 (unread)
    virtual void FUN_0042CA80(); // slot 12, 0x0042CA80 (unread)
    virtual void FUN_00427B40(); // slot 13, 0x00427B40 (unread)
    virtual void FUN_0042CCB0(); // slot 14, 0x0042CCB0 (unread)
    virtual void FUN_00427B80(); // slot 15, 0x00427B80 (unread)
    virtual void FUN_00427BD0(); // slot 16, 0x00427BD0 (unread)
    virtual void FUN_00427C20(); // slot 17, 0x00427C20 (unread)
    virtual void FUN_0042C9B0(); // slot 18, 0x0042C9B0 (unread)

    // 0x00427C70: writes "<name>.[]" and the indexed key/value pairs of both lists (the receiver is unused).
    void FUN_00427C70(FeslUnknown_0041F960 *fields, const char *name, const GameSummaryField *first,
                      unsigned firstCount, const GameSummaryField *second, unsigned secondCount);
};

typedef char FeslUnknown_004278D0_Event_size[sizeof(FeslUnknown_004278D0::Event) == 0x50 ? 1 : -1];
typedef char FeslUnknown_004278D0_size[sizeof(FeslUnknown_004278D0) == 0xC ? 1 : -1];

} // namespace Fesl
