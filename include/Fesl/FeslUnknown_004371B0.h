#pragma once
#include "Fesl/Collection.h"
#include "Fesl/AchievementService.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_00429F00.h"
#include "ServiceHubImpl.h"
#include <stddef.h>

namespace Fesl
{
class TxnPacket;
struct AchievementHistoryPacket;
// Copy constructor 0x00437A50, assignment 0x00437AD0; list nodes are 0x68 bytes.
struct AwardHistoryRecord
{
    explicit AwardHistoryRecord(const AchievementHistoryPacket &packet); // 0x00437470
    AwardHistoryRecord(const AwardHistoryRecord &);
    AwardHistoryRecord &operator=(const AwardHistoryRecord &); // 0x00437AD0
    AchievementService::Owner owner;
    FeslDateTime date;
    int count;
    char name[32], group[32];
};

// History list at +0x7C in the award. Its four-entry vftable is 0x00AE5674.
class AwardHistoryList : public Collection<AwardHistoryRecord>
{
  public:
    virtual ~AwardHistoryList() // 0x00439280
    {
    }
    virtual unsigned Count() const;            // 0x0043FB10
    virtual AwardHistoryRecord *At(int index); // 0x00438D40
    virtual void Sort(Compare compare);        // 0x004383E0

    eastl::list<AwardHistoryRecord> values;
};

// 0x004392B0 restores the fourteen-slot base table 0x00AE55A0.
class AchievementAwardBase
{
  public:
    virtual ~AchievementAwardBase() // scalar deleting 0x00437190
    {
    }
    virtual const char *GetName() const = 0;
    virtual int vf08() = 0;
    virtual int vf0C() = 0;
    virtual const AchievementService::Owner *vf10() const = 0;
    virtual bool vf14(const char *, char *, unsigned) = 0;
    virtual bool vf18(int, const char *, char *, unsigned) = 0;
    virtual bool vf1C(const char *, char *, unsigned) = 0;
    virtual void vf20() = 0;
    virtual void vf24() = 0;
    virtual void vf28() = 0;
    virtual void vf2C(AchievementService::DateRange *range) = 0;
    virtual AwardHistoryList *vf30() = 0;
    virtual void vf34() = 0;
};

// 0x00439480 copies the award and its history, and 0x004392B0 destroys them.
class AchievementAward : public AchievementAwardBase
{
  public:
    virtual ~AchievementAward() // 0x004392B0
    {
        if (Transactions())
            Transactions()->CancelByOwner(this);
    }
    AchievementAward();
    void SetIndex(int i); // 0x0043A470
    // Compiler-generated copy constructor is at 0x00439480.
    AchievementAward &operator=(const AchievementAward &); // 0x00439EF0
    virtual const char *GetName() const;
    virtual int vf08();
    virtual int vf0C();
    virtual const AchievementService::Owner *vf10() const // 0x00439320 (folded, returns +0x68)
    {
        return &owner;
    }
    virtual bool vf14(const char *, char *, unsigned);
    virtual bool vf18(int, const char *, char *, unsigned);
    virtual bool vf1C(const char *, char *, unsigned);
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C(AchievementService::DateRange *range);
    virtual AwardHistoryList *vf30() // 0x0089AFB0 (folded, returns +0x7C)
    {
        return &history;
    }
    virtual void vf34();
    bool FUN_004371B0();                 // 0x004371B0
    void FUN_00438C30(TxnPacket *, int); // 0x00438C30
    void FUN_0043E500(TxnPacket *, int); // 0x0043E500
    void FUN_0043E640(TxnPacket *, int); // 0x0043E640
    char name[32], text24[32], text44[32];
    AchievementService::Owner owner;
    int index;
    AwardHistoryList history;

  private:
    static __forceinline TransactionCanceller *Transactions()
    {
        AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
        return service ? service->vf00() : 0;
    }
};
} // namespace Fesl
