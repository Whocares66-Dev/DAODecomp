// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/AccountService.h"
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/AchievementService.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include "Fesl/FeslUnknown_00442250.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/UserManagerImpl.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include <EASTL/list.h>
#include <EASTL/string.h>
#include <EASTL/vector_map.h>
#include <string.h>

typedef eastl::vector_map<eastl::string, Fesl::FeslUnknown_0043C3A0> DefinitionMap;

template <> void eastl::string::RangeInitialize(const char *, const char *);
template <> eastl::pair<DefinitionMap::iterator, bool> DefinitionMap::insert(const DefinitionMap::value_type &);
template <> void eastl::ListBase<Fesl::FeslUnknown_00436F30, eastl::allocator>::DoClear();
template <> void eastl::ListBase<Fesl::FeslUnknown_004371B0, eastl::allocator>::DoClear();
template <> void eastl::ListBase<Fesl::FeslUnknown_00437050, eastl::allocator>::DoClear();
template <> void eastl::ListBase<eastl::string, eastl::allocator>::DoClear();
template <> void eastl::ListBase<Fesl::FeslDateTime, eastl::allocator>::DoClear();

void __fastcall FUN_00441010(Fesl::AchievementManagerImpl *);
ServiceHubImpl *FUN_0041E250();

namespace Fesl
{
__forceinline FeslUnknown_00439950::~FeslUnknown_00439950()
{
}
__forceinline FeslUnknown_0043C3A0::~FeslUnknown_0043C3A0()
{
}
} // namespace Fesl

// From src/ThirdParty_Fesl/0x00440D80_FUN_00440D80.cpp
// FUNCTION: 0x00440D80
void Fesl::FeslUnknown_0043C330::FUN_00440D80(const FeslUnknown_0043C3A0 &value)
{
    eastl::string key(value.key);
    entries.insert(DefinitionMap::value_type(key, value));
}

// From src/ThirdParty_Fesl/0x004411A0_FUN_004411A0.cpp
// FUNCTION: 0x004411A0
void Fesl::AchievementManagerImpl::vf18()
{
    ownedGrants.values.clear();
    ownedAwards.values.clear();
    groupList.values.clear();
    granted.values.clear();
    awards.values.clear();
    names.clear();
    dates.clear();
    TransactorImpl *ctx =
        reinterpret_cast<TransactorImpl *>(static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00());
    if (ctx)
        ctx->FUN_0042E390(this);
    FUN_00441010(this);
    state = 2;
}

// From src/ThirdParty_Fesl/0x00442E80_FUN_00442E80.cpp
// FUNCTION: 0x00442E80
int Fesl::FeslUnknown_00442250::FUN_00442E80(const FeslUnknown_004424B0 &key)
{
    Iterator it = FUN_00442250(key);
    Node *node = static_cast<Node *>(it.node);
    if (node != &sentinel)
    {
        count = count - 1;
        FUN_004210E0(node);
        FUN_00425630(node, &sentinel);
        node->value.FeslUnknown_004424B0::~FeslUnknown_004424B0();
        allocator.Free(node, sizeof(Node));
        return 1;
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00443C70_FUN_00443C70.cpp
// FUNCTION: 0x00443C70
void Fesl::UserManagerImpl::vf44(int a, int count, int values)
{
    int size = (count + 8) * 32;
    unsigned char *p = (unsigned char *)Fesl::Allocator::GetInstance()->vf07_Allocate(size, 2);
    TxnPacket src(p, size);
    static_cast<AccountService *>(FUN_0041E250()->GetService0())
        ->vf28(&src, 0, 0, 0, 0, reinterpret_cast<__int64 *>(a), count);
    FUN_00443B80(&src, reinterpret_cast<const int *>(values));
    Fesl::Allocator::GetInstance()->vf08_Free(p, 2);
}
