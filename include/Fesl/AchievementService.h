#pragma once
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_00421660.h"

class ServiceHubImpl;

namespace Fesl
{

class FeslDate;
class FeslUnknown_0041F960;

// 0x00426140 allocates 0xC bytes and installs the primary vftable at
// 0x00AE37CC and the secondary vftable at 0x00AE37BC.
class AchievementService : public FeslUnknown_00431180, public FeslUnknown_00421660
{
  public:
    struct Owner
    {
        __forceinline Owner() : id(0), type(0)
        {
        }
        explicit __forceinline Owner(__int64 value) : id(value), type(1)
        {
        }
        __int64 id;
        unsigned type;
        int unk0C;
    };

    struct Source
    {
        char type[32];
        __int64 id;
    };

    // A date range: start at +4 and end at +0x10, each written through its ToString slot (0x0042BA50).
    struct DateRange
    {
        int unk00;
        FeslDateTime start;
        FeslDateTime end;
    };

    explicit AchievementService(::ServiceHubImpl *hub);
    virtual int vf00();                                        // 0x00428460 (folded)
    virtual LegacyCommand *vf04(FeslUnknown_0041F960 *fields); // 0x00425EE0
    virtual __forceinline ~AchievementService()
    {
    } // 0x0042B840 (folded)
    virtual void FUN_0042BB70(FeslUnknown_0041F960 *, const Owner *, unsigned, const char **, unsigned,
                              unsigned); // 0x0042BB70
    virtual void FUN_0042BBF0(FeslUnknown_0041F960 *, const Owner *, unsigned, const char **, unsigned,
                              unsigned); // 0x0042BBF0
    virtual void FUN_00426020(FeslUnknown_0041F960 *, const char **, unsigned,
                              int); // 0x00426020
    virtual void FUN_00426080(FeslUnknown_0041F960 *, const char **, unsigned,
                              int); // 0x00426080
    virtual void FUN_004260E0(FeslUnknown_0041F960 *, const char **, unsigned,
                              int); // 0x004260E0
    virtual void FUN_0042BC70(FeslUnknown_0041F960 *, const Owner *, const char **, unsigned, DateRange *,
                              unsigned); // 0x0042BC70
    virtual void FUN_0042BD30(FeslUnknown_0041F960 *, const Owner *, const char **, unsigned, DateRange *,
                              unsigned); // 0x0042BD30
    virtual void FUN_0042BDF0(FeslUnknown_0041F960 *, const Owner *, const char **, unsigned,
                              const Source *); // 0x0042BDF0
    virtual void FUN_0042BE40(FeslUnknown_0041F960 *, const Owner *, const char **, unsigned,
                              const Source *);                                                 // 0x0042BE40
    virtual void FUN_0042BE90(FeslUnknown_0041F960 *, const Owner *, const char **, unsigned); // 0x0042BE90
    virtual void FUN_0042BF20(FeslUnknown_0041F960 *, const Owner *, const char **, unsigned); // 0x0042BF20
    virtual void FUN_0042BFB0(FeslUnknown_0041F960 *, const Owner *, const char **, unsigned); // 0x0042BFB0

  private:
    void FUN_00421E40(); // 0x00421E40
    void FUN_00425F90(FeslUnknown_0041F960 *, const char **, unsigned,
                      const char *);                                                                // 0x00425F90
    void FUN_0042B980(FeslUnknown_0041F960 *, const Owner *, unsigned, const char *, const char *); // 0x0042B980
    void FUN_0042BA50(FeslUnknown_0041F960 *, DateRange *, const char *,
                      const char *);                                                                   // 0x0042BA50
    void FUN_0042BAC0(FeslUnknown_0041F960 *, const Owner *, const char **, unsigned, const Source *); // 0x0042BAC0
};

typedef char AchievementService_size[sizeof(AchievementService) == 0xC ? 1 : -1];
typedef char AchievementService_Owner_size[sizeof(AchievementService::Owner) == 0x10 ? 1 : -1];

} // namespace Fesl
