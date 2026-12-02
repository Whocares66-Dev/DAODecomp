// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <string.h>
#include <intrin.h>
#include <stddef.h>
#include "Fesl/Allocator.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_00431810.h"
#include "Fesl/FeslUnknown_00436AA0.h"
#include "Fesl/FeslUnknown_00437630.h"
#include "Fesl/FeslUnknown_00437920.h"
#include "Fesl/FeslUnknown_004371B0.h"
#include "Fesl/FeslUnknown_0043C330.h"

#include "Fesl/ConnectionListener.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/FeslUnknown_00428460.h"
#include "Fesl/FeslUnknown_00431AA0.h"
#include "Fesl/FeslUnknown_00431D60.h"
#include "Fesl/FeslUnknown_004337B0.h"
#include "Fesl/FeslUnknown_00435070.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"

int FUN_0041E7E0(int, int, int);

using Fesl::ConnectionListener;
using Fesl::FeslUnknown_00431AA0;
using Fesl::FeslUnknown_00433210;

// The listener dispatch resolves to the folded out-of-line body 0x00438090.
extern template void FeslUnknown_00433210::FUN_00438090<ConnectionListener>(void (ConnectionListener::*)(int), int);

// Defined before the pragma below: ConnectionListener callbacks keep the one-word form, while the
// handler callbacks after it use two words.
static __forceinline void NotifyLoginError(FeslUnknown_00431AA0 *owner, int code)
{
    (owner->overrideListeners ? owner->overrideListeners : &owner->listeners)
        ->FUN_00438090(&ConnectionListener::OnLoginError, code);
}

#pragma pointers_to_members(full_generality, multiple_inheritance)

namespace Physics
{
struct MemoryReadStream
{
    void vfunction8(const char *);
};
} // namespace Physics
struct FeslVector
{
    int unk0, unk4, unk8;
    Physics::MemoryReadStream unkC;
    void FUN_00434E40(int);
};
struct FeslState
{
    FeslVector *unk0;
    void FUN_00433890();
    void FUN_00436160(int);
};
// From src/ThirdParty_Fesl/0x00434950_FUN_00434950.cpp
// FUNCTION: 0x00434950
void Fesl::FeslUnknown_004337B0::FUN_00434950(FeslUnknown_0041F960 *response, int unused)
{
    nameTransaction = 0;
    unsigned error = response->GetStatus();
    if (!error)
    {
        struct Local
        {
            FeslUnknown_0041F960 *response;
            int buf[32];
            __int64 id;
        } local;
        local.response = response;
        response->FUN_0041FDE0("lkey", (unsigned char *)local.buf, 128);
        local.id = local.response->FUN_00424630("userId", 0);
        char *src = name;
        char *dst = static_cast<FeslUnknown_00431AA0 *>(dispatcher)->session->name86C;
        if (!src)
            *dst = 0;
        else
            strncpy(dst, src, 64);
        static_cast<FeslUnknown_00431AA0 *>(dispatcher)->FUN_00431A30((char *)local.buf, src, local.id);
        dispatcher->FUN_0042C430(14, 0);
    }
    else if (!FUN_00433F20(response->GetStatus()))
    {
        FeslUnknown_00431AA0 *owner = static_cast<FeslUnknown_00431AA0 *>(dispatcher);
        if (error == 0xa0 || error == 0xa3)
            FUN_0041E7E0(0x41434354, 0x45525252, error);
        NotifyLoginError(owner, error);
    }
}

// From src/ThirdParty_Fesl/0x00435360_FUN_00435360.cpp
// FUNCTION: 0x00435360
void Fesl::FeslUnknown_00431D60::FUN_00435360(const char *nuid, const char *password, const char *info, char encrypted,
                                              const char *tos)
{
    if (!unk4B8)
    {
        int buffer[256];
        FeslUnknown_0041F960 request((unsigned char *)buffer, 0x400);
        bool hasText = false;
        if (info)
        {
            hasText = *info != 0;
            _ReadWriteBarrier();
        }
        if (info && hasText)
            static_cast<FeslUnknown_00428460 *>(static_cast<FeslUnknown_00431AA0 *>(dispatcher)->hub->services[0])
                ->vf48(&request, 0, 0, encrypted, info, tos);
        else
            static_cast<FeslUnknown_00428460 *>(static_cast<FeslUnknown_00431AA0 *>(dispatcher)->hub->services[0])
                ->vf48(&request, nuid, password, encrypted, 0, tos);
        void (FeslUnknown_00431D60::*method)(FeslUnknown_0041F960 *, int) = &FeslUnknown_00431D60::FUN_004341F0;
        int zero = 0;
        FeslUnknown_00428460 *account =
            static_cast<FeslUnknown_00428460 *>(static_cast<FeslUnknown_00431AA0 *>(dispatcher)->hub->GetService0());
        reinterpret_cast<TransactorImpl *>(account->vf00())->FUN_00433700(&request, this, method, zero, 20000);
        unk4B8 = request.GetUnk24();
        data = FeslUnknown_004311F0(nuid, password, info, encrypted);
    }
}

// From src/ThirdParty_Fesl/0x00436160_FUN_00436160.cpp
// FUNCTION: 0x00436160
void FeslState::FUN_00436160(int n)
{
    FUN_00433890();
    if (!unk0)
    {
        unk0 = (FeslVector *)Fesl::Allocator::GetInstance()->vf07_Allocate(16, 0);
        FeslVector *p = unk0;
        if (p)
        {
            p->unk0 = 0;
            p->unk4 = 0;
            p->unk8 = 0;
            p->unkC.vfunction8("EASTL vector");
        }
    }
    if (n > 0)
        unk0->FUN_00434E40(n);
}

// From src/ThirdParty_Fesl/0x004362B0_FUN_004362B0.cpp
// FUNCTION: 0x004362B0
void Fesl::FeslUnknown_00431810::FUN_004362B0(FeslUnknown_0041CC70 *listener)
{
    if (listener != 0)
        stateListeners.FUN_00440390(listener);
}

// From src/ThirdParty_Fesl/0x00436DE0_FUN_00436DE0.cpp
// Reads a length prefix (0x00436C50) for the text readers.
static __forceinline unsigned ReadLength(Fesl::FeslUnknown_00436AA0 *archive)
{
    int length = 0;
    archive->FUN_00436C50(&length);
    return length;
}

// FUNCTION: 0x00436DE0
void Fesl::FeslUnknown_00436AA0::FUN_00436DE0(char *out, int size)
{
    unsigned length = ReadLength(this);
    FeslUnknown_00436A50 *source = stream;
    if (source->position + length > source->capacity)
    {
        source->error = -1004;
        return;
    }
    unsigned count = length;
    if (length > 0)
    {
        source->FUN_00436A50(out, length);
    }
    if ((int)count >= size)
    {
        count = size;
    }
    out[count] = 0;
}

// From src/ThirdParty_Fesl/0x00437630_FUN_00437630.cpp
// FUNCTION: 0x00437630
int Fesl::FeslUnknown_00437630::PrimarySlot20() const
{
    int size = unk44 * 0x60;
    if (size != 0)
        return size + 0x80;
    return 0;
}

// From src/ThirdParty_Fesl/0x00437650_FUN_00437650.cpp
// FUNCTION: 0x00437650
int Fesl::FeslUnknown_00437630::FUN_00437650(int code)
{
    int result;
    switch (code)
    {
    case 0:
        result = 0;
        break;
    case -102:
        result = -102;
        break;
    case -109:
    case -105:
    case -104:
    case -103:
    case -100:
    case 20:
        result = -702;
        break;
    case 99:
        result = -701;
        break;
    case 19052:
        result = -722;
        break;
    case 19042:
        result = -709;
        break;
    case 19001:
        result = -721;
        break;
    case 19020:
    case 19021:
    case 19023:
        result = -717;
        break;
    default:
        result = code;
        break;
    }
    lastStatus = code;
    return result;
}

// From src/ThirdParty_Fesl/0x00437920_FUN_00437920.cpp
// FUNCTION: 0x00437920
Fesl::FeslUnknown_00437920::FeslUnknown_00437920(const FeslUnknown_00437920 &other)
    : owner(other.owner), from(other.from), to(other.to), unk28(other.unk28)
{
    memcpy(name, other.name, 32);
    memcpy(group, other.group, 32);
}

// From src/ThirdParty_Fesl/0x004379D0_FUN_004379D0.cpp
// FUNCTION: 0x004379D0
Fesl::FeslUnknown_00437920 &Fesl::FeslUnknown_00437920::operator=(const FeslUnknown_00437920 &other)
{
    FeslUnknown_00437920 *self = this;
    owner = other.owner;
    from = other.from;
    to = other.to;
    unk28 = other.unk28;
    for (int i = 0; i != 32; ++i)
        name[i] = other.name[i];
    for (int j = 0; j != 32; ++j)
        group[j] = other.group[j];
    return *self;
}

namespace Fesl
{
extern int(__cdecl *PTR_FUN_00BF1E0C)(const FeslUnknown_00437920 *, const FeslUnknown_00437920 *);
extern int(__cdecl *DAT_00BF1E10)(const FeslUnknown_00437A50 *, const FeslUnknown_00437A50 *);

// The by-value sort adaptors: they order two history entries by the comparator the sort installed.
// From src/ThirdParty_Fesl/0x00437BB0_FUN_00437BB0.cpp
// FUNCTION: 0x00437BB0
bool __cdecl FUN_00437BB0(FeslUnknown_00437920 a, FeslUnknown_00437920 b)
{
    return PTR_FUN_00BF1E0C(&a, &b) < 0;
}

// From src/ThirdParty_Fesl/0x00437BD0_FUN_00437BD0.cpp
// FUNCTION: 0x00437BD0
bool __cdecl FUN_00437BD0(FeslUnknown_00437A50 a, FeslUnknown_00437A50 b)
{
    return DAT_00BF1E10(&a, &b) < 0;
}
} // namespace Fesl

// From src/ThirdParty_Fesl/0x00437BF0_FUN_00437BF0.cpp
// FUNCTION: 0x00437BF0
Fesl::FeslUnknown_0043C3A0 *Fesl::FeslUnknown_0043C330::FUN_00437BF0(int index)
{
    eastl::vector_map<eastl::string, FeslUnknown_0043C3A0>::iterator it = entries.begin();
    eastl::vector_map<eastl::string, FeslUnknown_0043C3A0>::iterator end = entries.end();
    while (it != end)
    {
        FeslUnknown_0043C3A0 *result = &it->second;
        if (it->second.unk60 == index)
            return result;
        ++it;
    }
    return 0;
}
