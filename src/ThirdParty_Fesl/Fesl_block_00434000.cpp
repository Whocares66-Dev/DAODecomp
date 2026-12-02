// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include <stddef.h>
#include "Fesl/FeslDateTime.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include "Fesl/Allocator.h"
#include "Fesl/AchievementService.h"
#include "Fesl/ConnectionListener.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/FeslUnknown_00431350.h"
#include "Fesl/FeslUnknown_00431810.h"
#include "Fesl/FeslUnknown_00431AA0.h"
#include "Fesl/FeslUnknown_0041CC70.h"
#include "Fesl/FeslUnknown_00432DF0.h"
#include "Fesl/FeslUnknown_004340E0.h"
#include "Fesl/FeslUnknown_00431B50.h"
#include "Fesl/FeslUnknown_00433E60.h"
#include "Fesl/FeslUnknown_00431E30.h"
#include "Fesl/FeslUnknown_00432A00.h"
#include "Fesl/FeslUnknown_00432B50.h"
#include "Fesl/FeslUnknown_004328C0.h"
#include "Fesl/FeslUnknown_004337B0.h"
#include "Fesl/FeslUnknown_00435070.h"
#include "Fesl/FeslUnknown_00436AA0.h"
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/FeslUnknown_004371B0.h"
#include "Fesl/FeslUnknown_00437630.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include "ServiceHubImpl.h"
#include <EASTL/sort.h>
#include "TransactorImpl.h"

using namespace Fesl;

// The out-of-line reserve body (0x00434E40, shared by the FESL pointer vectors).
template <> void FeslUnknown_00433800::Entries::reserve(FeslUnknown_00433800::Entries::size_type);

// The listener dispatches resolve to the folded out-of-line bodies (0x00438090, 0x004380E0).
extern template void FeslUnknown_00433210::FUN_00438090<ConnectionListener>(void (ConnectionListener::*)(int), int);
extern template void FeslUnknown_00433210::FUN_00433210<FeslUnknown_0041CC70>(void (FeslUnknown_0041CC70::*)());
extern template void FeslUnknown_00433210::FUN_004380E0<ConnectionListener, int, int, int>(
    void (ConnectionListener::*)(int, int, int), int, int, int);

static __forceinline FeslUnknown_00433210 *ListenersOf(FeslUnknown_00431AA0 *owner)
{
    return owner->overrideListeners ? owner->overrideListeners : &owner->listeners;
}
static __forceinline void NotifyAuthFailed(FeslUnknown_00431AA0 *owner, int code)
{
    ListenersOf(owner)->FUN_004380E0(&ConnectionListener::OnAuthFailed, code, 0, 0);
}
static __forceinline void NotifyLoginFailed(FeslUnknown_00431AA0 *owner, int code)
{
    ListenersOf(owner)->FUN_004380E0(&ConnectionListener::OnLoginFailed, code, 0, 0);
}
// The slot-2 notice is expanded inline (the vcall thunk 0x00437B80 called per entry).
static __forceinline void NotifyConnectionReady(FeslUnknown_00433210 *l)
{
    void (ConnectionListener::*callback)() = &ConnectionListener::vf08;
    void **p = l->entries.first;
    void **end = l->entries.last;
    ++l->dispatchDepth;
    while (p != end)
    {
        if (*p)
            (static_cast<ConnectionListener *>(*p)->*callback)();
        ++p;
    }
    if (l->extraEntry)
        (static_cast<ConnectionListener *>(l->extraEntry)->*callback)();
    --l->dispatchDepth;
}
// Slot 18 takes the session's account.
static __forceinline void NotifyAccountCreated(FeslUnknown_00431AA0 *owner, int account)
{
    ListenersOf(owner)->FUN_00438090(&ConnectionListener::OnAccountCreated, account);
}

int FUN_0041E7E0(int, int, int);
extern Fesl::FeslUnknown_00431810 *DAT_00C1DA20;

// The exe passes three arguments (include/DirtySDK/NetConn.h declares NetConnConnect without them).
namespace DirtySDK
{
int NetConnConnect(int, int, int);
}

extern const char *g_localeCodes[];
void *FUN_0041E210(size_t);

extern int DAT_00AE1A8C, DAT_00AE54AC, DAT_00AE54A4, DAT_00AE52EC;
struct Fesl_Buffer
{
    char data[0x34];
    Fesl_Buffer *Reset();
};
struct FeslObject
{
    void *unk0;
    char pad04[0x28];
    void *volatile unk2C;
    void *unk30;
    Fesl_Buffer buf;
    int unk68, unk6C, unk70, unk74, unk78;
    void *unk7C;
    int unk80;
    char unk84;
    char pad85[0x7f];
    char unk104;
    char pad105[0x1f];
    int unk124;
    char unk128, unk129, unk12A, pad12B;
    int unk12C, unk130;
    char unk134;
    char pad135[0x7f];
    char unk1B4;
    FeslObject();
    FeslObject *FUN_00435190(int, int);
    FeslObject *FUN_00435070();
    ~FeslObject();
    FeslObject *vfunction3(unsigned char flags);
};
// Initializes the object and its buffer and allocates its associated state.

namespace FESL
{
void Free(void *p, int size);
}

// From src/ThirdParty_Fesl/0x004340E0_FUN_004340E0.cpp
// FUNCTION: 0x004340E0
void Fesl::FeslUnknown_004340E0::OnActivate(int unused)
{
    static_cast<FeslUnknown_00431AA0 *>(dispatcher)->unk78 = 1;
    DAT_00C1DA20->GetStateListeners()->FUN_00433210(&FeslUnknown_0041CC70::vf14);
    FeslUnknown_00433210 *list = DAT_00C1DA20->GetStateListeners();
    bool ok = true;
    unsigned i = 0;
    while (ok && i < list->FUN_00433250())
    {
        FeslUnknown_0041CC70 *p = static_cast<FeslUnknown_0041CC70 *>(list->entries.first[i]);
        int state = p->vf28();
        if (state == 5)
        {
            FeslUnknown_00431AA0 *target = static_cast<FeslUnknown_00431AA0 *>(dispatcher);
            int value = p->vf30();
            target->FUN_00433B10(value, 3, 5, "");
            return;
        }
        ok = state == 0 || state == 3;
        ++i;
    }
    if (ok)
    {
        static_cast<FeslUnknown_00431AA0 *>(dispatcher)->unk78 = 2;
        NotifyConnectionReady(ListenersOf(static_cast<FeslUnknown_00431AA0 *>(dispatcher)));
        dispatcher->FUN_0042C430(0x11, 0);
    }
}
// From src/ThirdParty_Fesl/0x00434480_FUN_00434480.cpp
// FUNCTION: 0x00434480
void Fesl::FeslUnknown_00431E30::FUN_00434480(FeslUnknown_0041F960 *response, int unused)
{
    if (response->HasError())
    {
        FeslUnknown_00431AA0 *owner = static_cast<FeslUnknown_00431AA0 *>(dispatcher);
        unsigned code = response->GetStatus();
        if (code == 0xa0 || code == 0xa3)
            FUN_0041E7E0(0x41434354, 0x45525252, code);
        NotifyAuthFailed(owner, code);
    }
    else
    {
        FeslUnknown_004311F0 login(data.text04, data.text84, data.textA4, data.unk4A4);
        dispatcher->FUN_0042C430(7, reinterpret_cast<int>(&login));
    }
}

// From src/ThirdParty_Fesl/0x00434D90_FUN_00434D90.cpp
// FUNCTION: 0x00434D90
void Fesl::FeslUnknown_00432DF0::OnActivate(int unused)
{
    static_cast<FeslUnknown_00431AA0 *>(dispatcher)->unk74 = 1;
    bool success = DirtySDK::NetConnConnect(0, 0, 0) >= 0;
    connected = success;
    if (!success)
    {
        connected = success;
        static_cast<FeslUnknown_00431AA0 *>(dispatcher)->FUN_00433B10(0xffffff37, 2, 5, "");
    }
}
// From src/ThirdParty_Fesl/0x00435070_FUN_00435070.cpp
// FUNCTION: 0x00435070
Fesl::FeslUnknown_00435070::FeslUnknown_00435070() : settings(g_localeCodes[0])
{
    void *memory = FUN_0041E210(sizeof(FeslUnknown_00431B50));
    countries = memory ? new (memory) FeslUnknown_00431B50 : 0;
    memory = FUN_0041E210(sizeof(FeslUnknown_00433E60));
    list04 = memory ? new (memory) FeslUnknown_00433E60 : 0;
    memory = FUN_0041E210(sizeof(FeslUnknown_00433E60));
    list08 = memory ? new (memory) FeslUnknown_00433E60 : 0;
    account = new FeslUnknown_00431350;
    text46C[0] = 0;
    name86C[0] = 0;
    termsOfService = 0;
}

// From src/ThirdParty_Fesl/0x00435150_FUN_00435150.cpp
// FUNCTION: 0x00435150 Fesl::FeslUnknown_00433E60::`scalar deleting destructor'

// From src/ThirdParty_Fesl/0x00435190_FUN_00435190.cpp
// FUNCTION: 0x00435190
FeslObject *FeslObject::FUN_00435190(int a, int b)
{
    this->FeslObject::FeslObject();
    unk2C = &DAT_00AE1A8C;
    unk0 = &DAT_00AE54AC;
    unk2C = &DAT_00AE54A4;
    _ReadWriteBarrier();
    unk30 = &DAT_00AE52EC;
    buf.Reset();
    int x = *(volatile int *)&a;
    int y = *(volatile int *)&b;
    unk68 = 0;
    unk6C = 0;
    _ReadWriteBarrier();
    unk70 = 0;
    unk74 = 0;
    unk78 = 0;
    unk80 = x;
    unk124 = 0;
    unk128 = 0;
    unk129 = 0;
    unk12A = 0;
    unk12C = y;
    unk130 = 0;
    unk1B4 = 0;
    unk84 = 0;
    void *p = FUN_0041E210(0x930);
    unk7C = p ? ((FeslObject *)p)->FUN_00435070() : 0;
    unk134 = 0;
    unk104 = 0;
    return this;
}
// From src/ThirdParty_Fesl/0x00435610_FUN_00435610.cpp
// FUNCTION: 0x00435610
void Fesl::FeslUnknown_00432A00::vf4C()
{
    FUN_00435560(record.countryCode);
}

// From src/ThirdParty_Fesl/0x00435620_FUN_00435620.cpp
// FUNCTION: 0x00435620
void Fesl::FeslUnknown_00432B50::FUN_00435620(FeslUnknown_0041F960 *response, int unused)
{
    FeslUnknown_00431AA0 *owner = static_cast<FeslUnknown_00431AA0 *>(dispatcher);
    unk10 = 0;
    FeslUnknown_00431350 *account = owner->session->account;
    unsigned int result = response->GetStatus();
    if (result == 0)
    {
        FeslUnknown_004311F0 login(account->name, account->password, flag1A);
        dispatcher->FUN_0042C430(7, reinterpret_cast<int>(&login));
        return;
    }
    if (result == 0x15)
    {
        result = FUN_004346A0(response);
        if (result == 0x15)
            return;
    }
    owner = static_cast<FeslUnknown_00431AA0 *>(dispatcher);
    if (result == 0xa0 || result == 0xa3)
        FUN_0041E7E0(0x41434354, 0x45525252, result);
    NotifyLoginFailed(owner, result);
}

// From src/ThirdParty_Fesl/0x00435990_FUN_00435990.cpp
// FUNCTION: 0x00435990
void Fesl::FeslUnknown_00433800::FUN_00435990(int count)
{
    FUN_00433800();
    if (!entries)
    {
        Entries *p = (Entries *)Fesl::Allocator::GetInstance()->vf07_Allocate(sizeof(Entries), 0);
        entries = p;
        if (p)
            new (p) Entries;
    }
    if (count > 0)
        entries->reserve(count);
}

// From src/ThirdParty_Fesl/0x00435C30_FUN_00435C30.cpp
// FUNCTION: 0x00435C30
FeslObject *FeslObject::vfunction3(unsigned char flags)
{
    this->~FeslObject();
    if ((flags & 1) != 0)
        FESL::Free(this, 0x1b8);
    return this;
}
// From src/ThirdParty_Fesl/0x00436140_FUN_00436140.cpp
// FUNCTION: 0x00436140
void Fesl::FeslUnknown_004337B0::vf44(const FeslUnknown_00431710 *source)
{
    if (recordTransaction == 0)
    {
        return FUN_00435730(source);
    }
}

// From src/ThirdParty_Fesl/0x00436150_FUN_00436150.cpp
// FUNCTION: 0x00436150
void Fesl::FeslUnknown_004337B0::vf40(const char *text)
{
    FUN_00435840(text);
}

// From src/ThirdParty_Fesl/0x00436370_FUN_00436370.cpp
// FUNCTION: 0x00436370
void Fesl::FeslUnknown_004328C0::vf4C()
{
    FUN_004362D0();
}

// From src/ThirdParty_Fesl/0x00436380_FUN_00436380.cpp
// Initialises from an optional kind-5 node, either starting a request or
// deferring via callback list.
// FUNCTION: 0x00436380
void Fesl::FeslUnknown_00432B50::OnActivate(int value)
{
    unk10 = 0;
    clearText = 0;
    Activation *node = reinterpret_cast<Activation *>(value);
    Activation *p = node ? (node->type == 5 ? node : 0) : 0;
    FeslUnknown_00431AA0 *owner = static_cast<FeslUnknown_00431AA0 *>(dispatcher);
    FeslUnknown_00431350 *account = owner->session->account;
    if (p)
    {
        unk14 = p->unk04;
        if (p->send)
        {
            FUN_00436020(account, p->unknown9);
            return;
        }
    }
    else
    {
        unk14 = 0;
    }
    NotifyAccountCreated(owner, reinterpret_cast<int>(account));
}

// From src/ThirdParty_Fesl/0x00436400_FUN_00436400.cpp
// FUNCTION: 0x00436400
void Fesl::FeslUnknown_00432B50::vf34(int account, int flag)
{
    FUN_00436020(reinterpret_cast<const FeslUnknown_00431350 *>(account), flag);
}

// From src/ThirdParty_Fesl/0x00436A50_FUN_00436A50.cpp
// FUNCTION: 0x00436A50
void Fesl::FeslUnknown_00436A50::FUN_00436A50(void *out, unsigned size)
{
    if (size != 0)
    {
        if (position + size > capacity)
        {
            error = -1004;
            return;
        }
        memcpy(out, data + position, size);
        position += size;
    }
}

// From src/ThirdParty_Fesl/0x00436FA0_FUN_00436FA0.cpp
// Serializes the two fields and submits them when the service is in state 4
// or 5.
// FUNCTION: 0x00436FA0
void Fesl::FeslUnknown_00436F30::vf38()
{
    if (FUN_0041E260() && (FUN_0041E260()->GetConnectionState() == 5 || FUN_0041E260()->GetConnectionState() == 4))
    {
        int buffer[64];
        FeslUnknown_0041F960 request((unsigned char *)buffer, 256);
        const char *p = name;
        static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->FUN_0042BF20(&request, &owner, &p, 1);
        AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
        reinterpret_cast<TransactorImpl *>(service->vf00())->FUN_00430720(&request);
    }
}

// From src/ThirdParty_Fesl/0x00437910_FUN_00437910.cpp
// FUNCTION: 0x00437910
void Fesl::FeslUnknown_00437630::PrimarySlot64(int a, int b, int c)
{
    PrimarySlot60(a, b, c);
}

// From src/ThirdParty_Fesl/0x00437AD0_FUN_00437AD0.cpp
// FUNCTION: 0x00437AD0
Fesl::FeslUnknown_00437A50 &Fesl::FeslUnknown_00437A50::operator=(const FeslUnknown_00437A50 &other)
{
    owner = other.owner;
    date = other.date;
    unk1C = other.unk1C;
    for (int i = 0; i < 0x20; ++i)
        name[i] = other.name[i];
    for (int j = 0; j < 0x20; ++j)
        group[j] = other.group[j];
    return *this;
}

// From src/ThirdParty_Fesl/0x00437C20_FUN_00437C20.cpp
// Clears entry fields in each group unless the state is 3.
// FUNCTION: 0x00437C20
void Fesl::FeslUnknown_00437630::FUN_00437C20(int unused)
{
    if (state != 3)
    {
        GroupMap::iterator group = groups.begin();
        GroupMap::iterator end = groups.end();
        GroupMap::iterator cursor = group;
        for (; group != end; ++group, ++cursor)
        {
            eastl::vector_map<eastl::string, FeslUnknown_0043C3A0>::iterator entry = cursor->second.entries.begin();
            eastl::vector_map<eastl::string, FeslUnknown_0043C3A0>::iterator endEntry = cursor->second.entries.end();
            eastl::vector_map<eastl::string, FeslUnknown_0043C3A0>::iterator cursorEntry = entry;
            for (; entry != endEntry; ++entry, ++cursorEntry)
            {
                cursorEntry->second.unk60 = -1;
                cursorEntry->second.unk64 = 0;
            }
        }
    }
}

// From src/ThirdParty_Fesl/0x00437E70_FUN_00437E70.cpp
// Sorts records in a linked range using the supplied comparison.
typedef eastl::list<Fesl::FeslUnknown_00437920>::iterator HistoryIterator;
typedef bool(__cdecl *HistoryOrder)(Fesl::FeslUnknown_00437920, Fesl::FeslUnknown_00437920);

// The award history sort (FeslUnknown_004384C0::Sort, 0x004383A0) with the by-value adaptor 0x00437BB0.
// FUNCTION: 0x00437E70 eastl::insertion_sort
template void eastl::insertion_sort(HistoryIterator, HistoryIterator, HistoryOrder);

int DAT_00AE54AC = 4414512;
int DAT_00AE54A4 = 4411968;
int DAT_00AE52EC = 4405536;
