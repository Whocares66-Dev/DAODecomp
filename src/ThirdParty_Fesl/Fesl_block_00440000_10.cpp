// FLAGS: /O2 /Ob2 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/AchievementGroupDefinition.h"
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/AchievementService.h"
#include "Fesl/Allocator.h"
#include "Fesl/FeslUnknown_00420B10.h"
#include "Fesl/FeslUnknown_004424B0.h"
#include "Fesl/NextChunkReader.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/UserManagerImpl.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include <EASTL/list.h>
#include <EASTL/set.h>
#include <EASTL/string.h>
#include <new>
#include <stddef.h>
#include <string.h>

extern const char *DAT_00BF1E14;

typedef Fesl::GroupMap::mapped_type GroupValue;
template <> GroupValue &Fesl::GroupMap::operator[](const eastl::string &);

struct UserKeysStorage
{
    UserKeysStorage();
    Fesl::FeslUnknown_00420B10 user;
    eastl::set<Fesl::FeslUnknown_004424B0> keys;
};

// From src/ThirdParty_Fesl/0x00441B90_FUN_00441B90.cpp
// Reads achievement definitions and submits the resulting request.
// FUNCTION: 0x00441B90
void Fesl::AchievementManagerImpl::FUN_00441B90(TxnPacket *input, int unused)
{
    if (!input->HasError())
    {
        NextChunkReader iter(input);
        AchievementGroupDefinition info;
        char attribute[32];
        char value[32];
        int count;
        while (iter.FUN_00422120(&info))
        {
            GroupValue *lookup = &groups[eastl::string(info.name)];
            strncpy(lookup->name, info.name, 32);
            TagFieldReader *reader = &info.fields;
            count = reinterpret_cast<int>(reader->FUN_0041D2B0());
            while (reader->FUN_0041D2C0(reinterpret_cast<unsigned char **>(&count), value, 32))
                lookup->SetAttribute(value, attribute);
            lookup->FUN_00439950(DAT_00BF1E14, attribute, 32);
            eastl::string text(attribute);
            names.push_front(text);
            lookup->displayName = &names.front();
        }
        count = 0;
        const char **out = 0;
        FUN_00440600(&out, &count);
        TxnPacket fields;
        AchievementService *firstService = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
        firstService->FUN_00426080(&fields, out, count, 0);
        TransactorImpl::DefinitionCallback callback = &AchievementManagerImpl::FUN_00441450;
        AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
        reinterpret_cast<TransactorImpl *>(service->vf00())->FUN_00433700(&fields, this, callback, 0, 10000);
        Allocator::GetInstance()->vf08_Free(out, 2);
    }
    else
    {
        state = 5;
        unsigned code = input->GetStatus();
        AchievementManagerImpl *errors = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        error = errors->FUN_00437650(code);
    }
}

// From src/ThirdParty_Fesl/0x00443350_FUN_00443350.cpp
// FUNCTION: 0x00443350
void Fesl::UserManagerImpl::FUN_00443350(const unsigned char **packets, unsigned count)
{
    if (packets)
    {
        for (unsigned i = 0; i < count; ++i)
        {
            FeslUnknown_004424B0 local(7, 0);
            FUN_004432C0(&local, reinterpret_cast<FeslUnknown_0041E270 *>(const_cast<unsigned char *>(packets[i])));
        }
    }
}

// From src/ThirdParty_Fesl/0x00443450_FUN_00443450.cpp
// FUNCTION: 0x00443450
UserKeysStorage::UserKeysStorage()
{
}
