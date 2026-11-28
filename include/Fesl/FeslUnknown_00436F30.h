#pragma once
#include "Fesl/FeslUnknown_00436F10.h"
#include "Online/DatedRecord.h"
#include <EASTL/list.h>
#include <Fesl/AchievementService.h>
namespace Fesl
{
class FeslUnknown_0041F960;
// 0x00437920 copies a pair of dates and two 32-byte identifiers.
struct FeslUnknown_00437920
{
    FeslUnknown_00437920(const FeslUnknown_00437920 &); // 0x00437920
    AchievementService::Owner owner;
    FeslDateTime from, to;
    int unk28;
    char name[32], group[32];
};
class FeslUnknown_004384C0
{
  public:
    virtual ~FeslUnknown_004384C0();
    virtual unsigned Count() const;
    virtual FeslUnknown_00437920 *At(int);
    virtual void Sort(int(__cdecl *)(const FeslUnknown_00437920 *, const FeslUnknown_00437920 *));
    eastl::list<FeslUnknown_00437920> history;
};
class FeslUnknown_00436F30 : public FeslUnknown_00436F10
{
  public:
    virtual ~FeslUnknown_00436F30(); // 0x00438FB0
    virtual const char *GetText() const;
    virtual const char *vf08() const;
    virtual bool vf0C(char *key, char *out, unsigned size);
    virtual const void *vf10() const;
    virtual bool vf14();
    virtual int vf18();
    virtual bool HasDate();
    virtual const FeslDateTime *GetDate();
    virtual void vf24(int value);
    virtual FeslUnknown_00422490 *vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    FeslUnknown_00436F30();
    FeslUnknown_00436F30(const FeslUnknown_00436F30 &); // 0x00439DA0
    bool FUN_00436F30();                                // 0x00436F30
    void FUN_0043E110(FeslUnknown_0041F960 *, int);     // 0x0043E110
    void FUN_0043E340(FeslUnknown_0041F960 *, int);     // 0x0043E340
    char key[32], name[32];
    int count;
    AchievementService::Owner owner;
    FeslDateTime date;
    FeslUnknown_004384C0 history;
};
typedef char AwardDateOffset[offsetof(FeslUnknown_00436F30, date) == 0x58 ? 1 : -1];
} // namespace Fesl
