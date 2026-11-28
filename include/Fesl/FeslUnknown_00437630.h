#pragma once

#include "Fesl/FeslUnknown_00437600.h"
#include "Fesl/FeslUnknown_0041CC70.h"
#include "Fesl/FeslUnknown_0041D440.h"
#include "Fesl/FeslUnknown_0041CCB0.h"
#include "Fesl/FeslUnknown_0041CBD0.h"
#include <stddef.h>

namespace Fesl
{
class FeslUnknown_0041F960;

// 0x00440070 constructs a 0x110-byte manager with its listener bases at
// +4 and +8. 0x00440230 adjusts the latter by -8 before destruction.
class FeslUnknown_00437630 : public FeslUnknown_00437600, public FeslUnknown_0041D440, public FeslUnknown_0041CC70
{
  public:
    virtual ~FeslUnknown_00437630();                           // 0x00440450 (scalar deleting 0x00440880)
    virtual void AddListener(AchievementManagerListener *);    // 0x00440400
    virtual void RemoveListener(AchievementManagerListener *); // 0x00440240
    virtual int GetStatus() const;                             // 0x00870300
    virtual void PrimarySlot10();                              // 0x00440270
    virtual int PrimarySlot14(char *buffer, int size);         // 0x0043E780
    virtual void PrimarySlot18(char *buffer, unsigned size);   // 0x00437C80
    virtual int PrimarySlot1C() const;                         // 0x00437DC0
    virtual int PrimarySlot20() const;                         // 0x00437630
    virtual void *PrimarySlot24();                             // 0x0043FD20
    virtual void *PrimarySlot28(const char *name);             // 0x0043FD30
    virtual void *PrimarySlot2C(const char *name);             // 0x0043B620
    virtual void *PrimarySlot30();                             // 0x0043B8F0
    virtual void *PrimarySlot34(const char *name);             // 0x0043B950
    virtual void PrimarySlot38(const void *owners, unsigned count, const char **names,
                               unsigned nameCount); // 0x0043C740
    virtual void PrimarySlot3C(const void *owners, unsigned count, const char **names,
                               unsigned nameCount); // 0x0043C840
    virtual void *PrimarySlot40();                  // 0x00533030
    virtual void PrimarySlot44();                   // 0x00440410
    virtual void PrimarySlot48(const void *owners, unsigned count, const char **names,
                               unsigned nameCount);                                    // 0x0043BE50
    virtual void *PrimarySlot4C();                                                     // 0x00537D70
    virtual void PrimarySlot50();                                                      // 0x00440430
    virtual void PrimarySlot54(const void *owner, const char **names, unsigned count); // 0x0043E900
    virtual void PrimarySlot58(const void *owner, const char **names, unsigned count); // 0x0043D650
    virtual void PrimarySlot5C(int a, int b, int c);                                   // 0x004377D0
    virtual void PrimarySlot60(int a, int b, int c);                                   // 0x00437870
    virtual void PrimarySlot64(int a, int b, int c);                                   // 0x00437910

    virtual void vf04(int value);     // 0x00455850 (+4 base)
    virtual void vf08(void *context); // 0x00455850 (+8 base)
    virtual void vf0C();              // 0x005BDCF0
    virtual void vf10();              // 0x004420E0
    virtual void vf14();              // 0x005BDCF0
    virtual void vf18();              // 0x004411A0
    virtual void vf1C();              // 0x005BDCF0
    virtual void vf20(void *context); // 0x00455850
    virtual int vf24();               // 0x00875210
    virtual int vf28();               // 0x004137B0
    virtual int vf2C();               // 0x00424040
    virtual int vf30();               // 0x004137B0
    virtual void vf04();              // 0x00441F80 (slot 1 of the +8 base)
    int FUN_004419B0(const FeslUnknown_0041CBD0::OfflineAwardId *ids, unsigned count); // 0x004419B0
    int FUN_00437650(int status);                                                      // 0x00437650
    void FUN_00441FE0();                                                               // 0x00441FE0
    void FUN_00442090(FeslUnknown_0041F960 *response, int unused);                     // 0x00442090

    char pad0C[4];
    FeslUnknown_0041CCB0 client;
    int lastStatus;
    char pad3C[12];
    int state;
    int error;
    char pad50[0xC0];
};

typedef char ManagerClientOffset[offsetof(FeslUnknown_00437630, client) == 0x10 ? 1 : -1];
typedef char ManagerStateOffset[offsetof(FeslUnknown_00437630, state) == 0x48 ? 1 : -1];
typedef char ManagerSize[sizeof(FeslUnknown_00437630) == 0x110 ? 1 : -1];
} // namespace Fesl
