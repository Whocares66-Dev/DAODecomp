// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <string.h>
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_0041E270.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/FeslUnknown_00428460.h"
#include "Fesl/FeslUnknown_00431810.h"
#include "Fesl/FeslUnknown_00431AA0.h"
#include "Fesl/FeslUnknown_00432A00.h"
#include "Fesl/FeslUnknown_004337B0.h"
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/FeslUnknown_00442710.h"
#include "Fesl/MemberCallback.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"

#pragma pointers_to_members(full_generality, multiple_inheritance)

using namespace Fesl;

struct FeslRecordHeader
{
    int a, b, c, d;
};
struct FeslRecordBlock
{
    int x[8];
};
struct FeslRecord
{
    FeslRecordHeader hdr;
    Fesl::FeslDateTime date;
    int value;
    FeslRecordBlock first, second;
    FeslRecord(const FeslRecord &);
    FeslRecord &operator=(const FeslRecord &);
};
struct Node
{
    Node *next;
    Node *prev;
    FeslRecord value;
};
struct InlineRecord
{
    FeslRecordHeader hdr;
    Fesl::FeslDateTime date;
    int value;
    FeslRecordBlock first, second;
};
typedef bool(__cdecl *Compare)(InlineRecord, FeslRecord);

// From src/ThirdParty_Fesl/0x00435560_FUN_00435560.cpp
// Requests the text for a country code.
// FUNCTION: 0x00435560
void FeslUnknown_00432A00::FUN_00435560(const char *code)
{
    FeslUnknown_0041F960 request;
    if (code && !*code)
        code = 0;
    static_cast<FeslUnknown_00428460 *>(static_cast<FeslUnknown_00431AA0 *>(dispatcher)->hub->services[0])
        ->vf1C(&request, const_cast<char *>(code));
    void (FeslUnknown_00432A00::*method)(FeslUnknown_0041F960 *, int) = &FeslUnknown_00432A00::FUN_00434530;
    TransactorImpl *transactor = reinterpret_cast<TransactorImpl *>(
        static_cast<FeslUnknown_00428460 *>(static_cast<FeslUnknown_00431AA0 *>(dispatcher)->hub->services[0])->vf00());
    transactor->FUN_004305B0(&request, MemberCallback(this, method), 0, 30000);
}

// From src/ThirdParty_Fesl/0x00436840_FUN_00436840.cpp
// Starts the login the activation asks for.
// FUNCTION: 0x00436840
void FeslUnknown_004337B0::OnActivate(int value)
{
    int zero = 0;
    const Activation *input = reinterpret_cast<const Activation *>(value);
    const Activation *p = input ? (input->type == 6 ? input : 0) : 0;
    int kind = p ? p->kind : zero;
    name[0] = zero;
    switch (kind)
    {
    case 0: {
        int buffer[32];
        FeslUnknown_0041F960 fields((unsigned char *)buffer, 128);
        static_cast<FeslUnknown_00428460 *>(static_cast<FeslUnknown_00431AA0 *>(dispatcher)->hub->services[0])
            ->vf64(&fields);
        void (FeslUnknown_004337B0::*method)(FeslUnknown_0041F960 *, int) = &FeslUnknown_004337B0::FUN_00436410;
        FeslUnknown_00428460 *account =
            static_cast<FeslUnknown_00428460 *>(static_cast<FeslUnknown_00431AA0 *>(dispatcher)->hub->GetService0());
        reinterpret_cast<TransactorImpl *>(account->vf00())->FUN_00433700(&fields, this, method, zero, 10000);
        break;
    }
    case 1:
        FUN_00435730(&p->record);
        break;
    case 2:
        FUN_00435840(p->name);
        break;
    }
}

static __forceinline bool IsUserId(__int64 id, const FeslUnknown_0041E270 *user)
{
    return id == user->GetUnk88();
}

// From src/ThirdParty_Fesl/0x00436F30_FUN_00436F30.cpp
// Checks the current state and compares the stored identifier.
// FUNCTION: 0x00436F30
bool FeslUnknown_00436F30::FUN_00436F30()
{
    return FUN_0041E260() && (FUN_0041E260()->GetConnectionState() == 5 || FUN_0041E260()->GetConnectionState() == 4) &&
           IsUserId(owner.id, static_cast<FeslUnknown_0041E270 *>(
                                  static_cast<FeslUnknown_00442710 *>(DAT_00C1D9E4->GetManager5())->FUN_004431A0()));
}

// From src/ThirdParty_Fesl/0x00437F20_FUN_00437F20.cpp
// Sorts records in a linked range using the supplied comparison.
// FUNCTION: 0x00437F20
void FUN_00437F20(Node *first, Node *last, Compare compare)
{
    if (first != last)
    {
        for (Node *i = first->next; i != last; i = i->next)
        {
            FeslRecord temp(i->value);
            Node *p = i;
            Node *prev = i->prev;
            while (p != first && compare(*(InlineRecord *)&temp, prev->value))
            {
                p->value = prev->value;
                p = p->prev;
                prev = prev->prev;
            }
            p->value = temp;
        }
    }
}
