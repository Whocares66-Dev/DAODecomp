// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/AchievementService.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include "Fesl/TxnPacket.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include <string.h>

typedef eastl::vector_map<eastl::string, eastl::string>::base_type AttributeVector;
template <> void AttributeVector::DoDestroyValues(AttributeVector::pointer, AttributeVector::pointer);

static __forceinline void AssignText(char (&text)[32], const char *source)
{
    if (!source)
        text[0] = 0;
    else
        strncpy(text, source, sizeof(text));
}

namespace Fesl
{
__forceinline AttributedRecord::AttributedRecord()
{
    name[0] = 0;
    displayName = 0;
}
__forceinline AchievementDefinitionEntry::AchievementDefinitionEntry()
{
    key[0] = 0;
    points = -1;
    awardIndex = -1;
    count = 0;
    binary = false;
}

// Sends a constructed request through the Fesl service when its state permits.
// From src/ThirdParty_Fesl/0x004377D0_FUN_004377D0.cpp
// FUNCTION: 0x004377D0
void AchievementManagerImpl::PrimarySlot5C(const AchievementService::Owner *owner, const char **names, unsigned count)
{
    if (FUN_0041E260() && (FUN_0041E260()->GetConnectionState() == 5 || FUN_0041E260()->GetConnectionState() == 4))
    {
        TxnPacket packet;
        static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->EvalAchievements(&packet, owner, names, count);
        static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00()->Send(&packet);
    }
}

// Validates both strings in each record, counts positive values, and inserts
// the records.
// From src/ThirdParty_Fesl/0x004419B0_FUN_004419B0.cpp
// FUNCTION: 0x004419B0
int AchievementManagerImpl::FUN_004419B0(const AchievementManagerParameters::OfflineAwardId *input, unsigned count)
{
    unk40 = 0;
    unk44 = count;
    for (unsigned i = 0; i < count; ++i)
    {
        AchievementDefinitionEntry record;
        const char *name = input[i].id;
        const char *text = input[i].group;
        if (!input[i].id[0])
        {
            lastStatus = -720;
            error = -720;
            state = 5;
            return -720;
        }
        AssignText(record.key, name);
        record.binary = true;
        if (!input[i].group[0])
        {
            error = TranslateError(-720);
            state = 5;
            return -720;
        }
        AssignText(record.name, text);
        record.points = input[i].xboxId;
        if (record.points > 0)
            ++unk40;
        FUN_00441330(record);
    }
    return 0;
}
} // namespace Fesl
