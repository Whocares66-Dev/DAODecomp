#pragma once
#include "Fesl/FeslUnknown_00436F10.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_004384C0.h"
#include <EASTL/list.h>
#include "Fesl/AchievementService.h"
#include "Fesl/FeslUnknown_00429F00.h"
#include "ServiceHubImpl.h"
namespace Fesl
{
class TxnPacket;
class AchievementDefinitionEntry;
class AchievementGrant : public AchievementGrantBase
{
  public:
    virtual ~AchievementGrant() // 0x00438FB0
    {
        if (Transactions())
            Transactions()->CancelByOwner(this);
    }
    virtual const char *GetName() const // folded to 0x00A11390
    {
        return name;
    }
    virtual const char *vf08() const // folded to 0x006EF100
    {
        return key;
    }
    virtual bool vf0C(char *attribute, char *out, unsigned size); // 0x0043A050: the definition's attribute
    virtual const AchievementService::Owner *vf10() const         // folded to 0x00A58300
    {
        return &owner;
    }
    virtual bool vf14(); // 0x0043A090: the definition's flag (+0x74)
    virtual int vf18();
    virtual bool HasDate();
    virtual FeslDateTime *GetDate(); // 0x0043A140
    virtual void vf24(AchievementService::DateRange *range);
    virtual Collection<AchievementHistoryEntry> *vf28() // folded to 0x00439020: the history
    {
        return &history;
    }
    virtual void vf2C(); // 0x00439030: clears the award history
    virtual void vf30(); // 0x0043F2E0
    virtual void vf34(); // 0x0043F5A0
    virtual void vf38();
    AchievementGrant();
    // Implicit copy constructor is 0x00439DA0.
    AchievementGrant &operator=(const AchievementGrant &); // 0x00439E70
    bool IsOffline();                                      // 0x00436F30
    // 0x0043E0C0: grants an offline award once (definition flag +0x74 set, count +0x64 still 0), or an error.
    int FUN_0043E0C0(AchievementDefinitionEntry *definition);
    void FUN_0043E110(TxnPacket *, int);                   // 0x0043E110
    void FUN_0043E340(TxnPacket *, int);                   // 0x0043E340
    void FUN_00439050(TxnPacket *response, int);           // 0x00439050
    void FUN_0043A0D0();                                   // 0x0043A0D0
    __forceinline void SetDate(const FeslDateTime *value)
    {
        if (value)
            date = *value;
    }
    void SetOwner(const AchievementService::Owner *owner); // 0x00436EC0
    char key[32], name[32];
    int count;
    AchievementService::Owner owner;
    FeslDateTime date;
    AchievementHistoryList history;

  private:
    static inline TransactionCanceller *Transactions()
    {
        AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
        return service ? service->vf00() : 0;
    }
};
} // namespace Fesl
