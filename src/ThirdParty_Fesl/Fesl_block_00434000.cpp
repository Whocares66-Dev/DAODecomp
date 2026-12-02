// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR
#include "Stub.h"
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
#include "TransactorImpl.h"

using namespace Fesl;

// The listener dispatches resolve to the folded out-of-line bodies (0x00438090, 0x004380E0).
extern template void FeslUnknown_00433210::FUN_00438090<ConnectionListener>(void (ConnectionListener::*)(int), int);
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
// Slot 18 takes the session's account.
static __forceinline void NotifyAccountCreated(FeslUnknown_00431AA0 *owner, int account)
{
    ListenersOf(owner)->FUN_00438090(&ConnectionListener::OnAccountCreated, account);
}

typedef void(__thiscall *Callback)(void *);
void __fastcall FUN_00437B70(void *, void *);
void __fastcall FUN_00437B80(void *, void *);

struct Item
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual int v10();
    virtual void v11();
    virtual int v12();
    void FUN_00437B80();
};
struct List
{
    int unk0;
    Item **first;
    Item **last;
    char pad[0x38 - 12];
    Item *unk38;
    int unk3C;
};
struct FUN_00433B10_Class
{
    virtual void v0();
    virtual void v1(int, int);
    char pad[0x30 - 4];
    List list;
    List *unk70;
    int unk74;
    int unk78;
    void FUN_00433B10(int, int, int, char *);
};
struct Collection
{
    int data[16];
    void FUN_00433210(Callback);
    unsigned FUN_00433250();
};
struct Manager
{
    char pad[0x48];
    Collection list;
};
extern Manager *DAT_00C1DA20;
struct FUN_004340E0_Class
{
    int unk0;
    FUN_00433B10_Class *unk4;
    void FUN_004340E0(int);
};
// Updates the state after checking the pending items.

int FUN_0041E7E0(int, int, int);
// Handles an error response or constructs and dispatches a request.

namespace DirtySDK
{
int NetConnConnect(int, int, int);
}
struct NetConnection
{
    void SendError(int, int, int, const char *);
};

struct FeslConnection
{
    int pad0;
    NetConnection *connection;
    int pad8[2];
    unsigned char connected;

    void Run(int);
};

extern char *g_localeCodes[];
extern int DAT_00AE5394, DAT_00AE5494;
void *FUN_0041E210(size_t);
struct Thing
{
    char data[0x340];
    Thing() throw();
};

// Initializes locale, service objects, and buffers.

namespace FESL
{
void Free(void *, unsigned);
}
struct FESLSub
{
    void FUN_00433890();
};
struct FESLObject
{
    void *Dispose(unsigned char flags);
};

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

int FUN_0041E7E0(int, int, int);
unsigned int __fastcall FUN_004346A0(void *, void *, Stub *);
void FUN_00432020();
struct Request
{
    int type;
    int first[32];
    int second[8];
    int rest[256];
    int flag;
};
// This anonymous interface records only the observed slot layout, not a class
// name.
typedef union {
    int *words;
    struct
    {
        virtual void vf0();
        virtual void vf4(int, Request *);
    } *object;
} DispatchTarget;
// Handles an account response and dispatches its result.

namespace Physics
{
class MemoryReadStream
{
  public:
    void vfunction8(const char *);
};
} // namespace Physics
typedef struct
{
    int a, b, c;
    Physics::MemoryReadStream name;
    void FUN_00434E40(int);
} FeslVectorData;
void __fastcall FUN_00433800(void *);
// Initializes the vector storage and reserves space when requested.

namespace FESL
{
void Free(void *p, int size);
}

struct FeslPacketCopy
{
    int data[28];
    FeslPacketCopy(const FeslPacketCopy &);
    FeslPacketCopy *copy(const FeslPacketCopy &);
};
struct Node
{
    Node *next;
    Node *prev;
    FeslPacketCopy value;
};

// From src/ThirdParty_Fesl/0x004340E0_FUN_004340E0.cpp
// FUNCTION: 0x004340E0
void FUN_004340E0_Class::FUN_004340E0(int unused)
{
    unk4->unk78 = 1;
    DAT_00C1DA20->list.FUN_00433210((Callback)FUN_00437B70);
    Collection *list = &DAT_00C1DA20->list;
    bool ok = true;
    unsigned i = 0;
    while (ok && i < list->FUN_00433250())
    {
        Item *p = ((Item **)list->data[1])[i];
        int state = p->v10();
        if (state == 5)
        {
            FUN_00433B10_Class *target = unk4;
            int value = p->v12();
            target->FUN_00433B10(value, 3, 5, "");
            return;
        }
        ok = state == 0 || state == 3;
        ++i;
    }
    if (ok)
    {
        unk4->unk78 = 2;
        FUN_00433B10_Class *owner = unk4;
        List *l = owner->unk70 ? owner->unk70 : &owner->list;
        Item **p = l->first;
        Item **end = l->last;
        ++l->unk3C;
        while (p != end)
        {
            if (*p)
                (*p)->FUN_00437B80();
            ++p;
        }
        if (l->unk38)
            l->unk38->FUN_00437B80();
        --l->unk3C;
        unk4->v1(0x11, 0);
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
void FeslConnection::Run(int)
{
    *(int *)((char *)connection + 0x74) = 1;
    bool success = DirtySDK::NetConnConnect(0, 0, 0) >= 0;
    connected = success;
    if (!success)
    {
        connected = success;
        connection->SendError(0xffffff37, 2, 5, "");
    }
}

// From src/ThirdParty_Fesl/0x00435070_FUN_00435070.cpp
// FUNCTION: 0x00435070
char *__fastcall FUN_00435070(char *p)
{
    char *src = g_localeCodes[0];
    *(int *)(p + 0x10) = 2;
    *(int *)(p + 0x14) = 0;
    p[0x18] = 0;
    p[0x418] = 0;
    *(volatile char *)(p + 0x458) = 0;
    *(volatile char *)(p + 0x459) = 0;
    p[0x45a] = 0;
    if (!src)
        p[0x45a] = 0;
    else
        strncpy((p + 0x45a), src, 16);
    int *a = (int *)FUN_0041E210(8);
    if (a)
    {
        a[1] = 0;
        a[0] = (int)&DAT_00AE5394;
    }
    else
        a = 0;
    *(int **)(p + 0) = a;
    a = (int *)FUN_0041E210(8);
    if (a)
    {
        a[1] = 0;
        a[0] = (int)&DAT_00AE5494;
    }
    else
        a = 0;
    *(int **)(p + 4) = a;
    a = (int *)FUN_0041E210(8);
    if (a)
    {
        a[1] = 0;
        a[0] = (int)&DAT_00AE5494;
    }
    else
        a = 0;
    *(int **)(p + 8) = a;
    void *mem = ::operator new(0x340);
    *(Thing **)(p + 0xc) = mem ? new (mem) Thing : 0;
    p[0x46c] = 0;
    p[0x86c] = 0;
    *(int *)(p + 0x92c) = 0;
    return p;
}

// From src/ThirdParty_Fesl/0x00435150_FUN_00435150.cpp
// FUNCTION: 0x00435150
void *FESLObject::Dispose(unsigned char flags)
{
    FESLSub *sub = this ? (FESLSub *)((char *)this + 4) : 0;
    sub->FUN_00433890();
    *(int *)this = 0x00AE4B7C;
    if (flags & 1)
        FESL::Free(this, 8);
    return this;
}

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
void __fastcall FUN_00435990(FeslVectorData **self, void *, int count)
{
    FUN_00433800(self);
    if (!*self)
    {
        FeslVectorData *p = (FeslVectorData *)Fesl::Allocator::GetInstance()->vf07_Allocate(16, 0);
        *self = p;
        if (p)
        {
            p->a = 0;
            p->b = 0;
            p->c = 0;
            p->name.vfunction8("EASTL vector");
        }
    }
    if (count > 0)
        (*self)->FUN_00434E40(count);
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
// FUNCTION: 0x00437E70
void FUN_00437E70(Node *first, Node *last, bool(__cdecl *compare)(FeslPacketCopy, FeslPacketCopy))
{
    if (first != last)
    {
        for (Node *i = first->next; i != last; i = i->next)
        {
            FeslPacketCopy value(i->value);
            Node *previous = i->prev;
            Node *current = i;
            while (current != first)
            {
                if (!compare(value, previous->value))
                    break;
                current->value.copy(previous->value);
                current = current->prev;
                previous = previous->prev;
            }
            current->value.copy(value);
        }
    }
}
