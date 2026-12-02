#pragma once
#include <EASTL/list.h>
#include "Fesl/AchievementService.h"
#include "Fesl/FeslDateTime.h"
#include <stddef.h>

namespace Fesl
{
class FeslUnknown_0041F960;
// Copy constructor 0x00437A50, assignment 0x00437AD0; list nodes are 0x68 bytes.
struct FeslUnknown_00437A50
{
    FeslUnknown_00437A50(const FeslUnknown_00437A50 &);
    FeslUnknown_00437A50 &operator=(const FeslUnknown_00437A50 &); // 0x00437AD0
    AchievementService::Owner owner;
    FeslDateTime date;
    int unk1C;
    char name[32], group[32];
};

// The history's abstract interface; its table folds into 0x00AE1A0C (destructor 0x00422490, three pure slots).
class FeslUnknown_00439280Base
{
  public:
    virtual ~FeslUnknown_00439280Base()
    {
    }
    virtual unsigned Size() const = 0;
    virtual FeslUnknown_00437A50 *At(int index) = 0;
    virtual void Sort(int(__cdecl *)(const FeslUnknown_00437A50 *, const FeslUnknown_00437A50 *)) = 0;
};

// History list at +0x7C in the award. Its four-entry vftable is 0x00AE5674.
class FeslUnknown_00439280 : public FeslUnknown_00439280Base
{
  public:
    virtual ~FeslUnknown_00439280();                                                               // 0x00439280
    virtual unsigned Size() const;                                                                 // 0x0043FB10
    virtual FeslUnknown_00437A50 *At(int index);                                                   // 0x00438D40
    virtual void Sort(int(__cdecl *)(const FeslUnknown_00437A50 *, const FeslUnknown_00437A50 *)); // 0x004383E0
    eastl::list<FeslUnknown_00437A50> history;
};

// 0x004392B0 restores the fourteen-slot base table 0x00AE55A0.
class FeslUnknown_00437190
{
  public:
    virtual ~FeslUnknown_00437190(); // 0x00437190
    virtual const char *GetName() const = 0;
    virtual int vf08() = 0;
    virtual int vf0C() = 0;
    virtual const void *vf10() const = 0;
    virtual bool vf14(const char *, char *, unsigned) = 0;
    virtual bool vf18(int, const char *, char *, unsigned) = 0;
    virtual bool vf1C(const char *, char *, unsigned) = 0;
    virtual void vf20() = 0;
    virtual void vf24() = 0;
    virtual void vf28() = 0;
    virtual void vf2C(int) = 0;
    virtual FeslUnknown_00439280 *vf30() = 0;
    virtual void vf34() = 0;
};

// 0x00439480 copies the award and its history, and 0x004392B0 destroys them.
class FeslUnknown_004371B0 : public FeslUnknown_00437190
{
  public:
    virtual ~FeslUnknown_004371B0(); // 0x004392B0
    FeslUnknown_004371B0();
    void SetIndex(int i);                                          // 0x0043A470
    FeslUnknown_004371B0(const FeslUnknown_004371B0 &);            // 0x00439480
    FeslUnknown_004371B0 &operator=(const FeslUnknown_004371B0 &); // 0x00439EF0
    virtual const char *GetName() const;
    virtual int vf08();
    virtual int vf0C();
    virtual const void *vf10() const;
    virtual bool vf14(const char *, char *, unsigned);
    virtual bool vf18(int, const char *, char *, unsigned);
    virtual bool vf1C(const char *, char *, unsigned);
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C(int);
    virtual FeslUnknown_00439280 *vf30();
    virtual void vf34();
    bool FUN_004371B0();                            // 0x004371B0
    void FUN_0043E500(FeslUnknown_0041F960 *, int); // 0x0043E500
    void FUN_0043E640(FeslUnknown_0041F960 *, int); // 0x0043E640
    char name[32], text24[32], text44[32];
    AchievementService::Owner owner;
    int index;
    FeslUnknown_00439280 history;
};
typedef char AwardIndex[offsetof(FeslUnknown_004371B0, index) == 0x78 ? 1 : -1];
typedef char AwardSize[sizeof(FeslUnknown_004371B0) == 0x90 ? 1 : -1];
} // namespace Fesl
