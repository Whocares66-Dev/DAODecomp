#pragma once

#include "Fesl/FeslAlloc.h"
#include "Fesl/FeslUnknown_00433210.h"
#include "Fesl/FeslDateTime.h"

namespace Fesl
{
class ConnectionListener;
class FeslUnknown_00431AA0;
class FeslUnknown_0041CC70;

// Base table 0x00AE52F0. The constructor at 0x00433970 initializes
// two listener lists and two date-time values.
#pragma pack(push, 4)
class FeslUnknown_00431810
{
  public:
    virtual void AddConnectionListener(ConnectionListener *);    // 0x00436290
    virtual void RemoveConnectionListener(ConnectionListener *); // 0x004332E0
    virtual int GetConnectionState() const;                      // 0x00431820
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17(bool value); // 0x00432550: forwards to the dispatcher's active handler (slot 11)
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22(const char *value); // 0x004325E0: forwards to the dispatcher's active handler (slot 16)
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual FeslDateTime *GetServerTime(); // 0x00431880: now plus serverTimeOffset, into serverTime
    // 0x004318B0: like GetServerTime but through _gmtime64/_mktime64 (local
    // zone, plus an hour under DST), into localServerTime.
    virtual FeslDateTime *GetLocalServerTime();
    virtual void vf30();
    virtual void vf31();
    virtual ~FeslUnknown_00431810();
    virtual void vf33() = 0;
    // 0x004319A0: serverTimeOffset = the given UTC time - now.
    virtual void SetServerTimeFields(int month, int day, int year, int hour, int minute, int second);
    virtual void SetServerTime(FeslDateTime *time); // 0x00431950: serverTimeOffset = time - now
    virtual int vf36() = 0;
    virtual void vf37() = 0;
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();

    // Clears listener from stateListeners (+0x48); called by ~FeslUnknown_0041E4B0.
    void FUN_00433310(FeslUnknown_0041CC70 *listener); // 0x00433310

    static void operator delete(void *p, unsigned int size)
    {
        FESL::Free(p, size);
    }

  private:
    FeslUnknown_00431AA0 *dispatcher;
    FeslUnknown_00433210 listeners;
    FeslUnknown_00433210 stateListeners;
    FeslDateTime serverTime;      // +0x88
    FeslDateTime localServerTime; // +0x94
    __int64 serverTimeOffset;     // +0xA0: seconds from the local clock to the server's
};

#pragma pack(pop)

typedef char ConnectionSize[sizeof(FeslUnknown_00431810) == 0xA8 ? 1 : -1];
} // namespace Fesl

Fesl::FeslUnknown_00431810 *FUN_0041E260(); // 0x0041E260
