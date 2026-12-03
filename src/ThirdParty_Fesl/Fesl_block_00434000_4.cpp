// FLAGS: /O2 /Ob2 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/AchievementDefinition.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/ConnectionListener.h"
#include "Fesl/ConnectionSession.h"
#include "Fesl/ConnectionState12.h"
#include "Fesl/ConnectionStateMachine.h"
#include "Fesl/CountryTable.h"
#include "Fesl/DebugImpl.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/ListenerList.h"
#include "Fesl/ListenerSlot.h"
#include "Fesl/NameActivation.h"
#include "Fesl/PersonaListReader.h"
#include "Fesl/TextList.h"
#include "Fesl/TxnPacket.h"
#include <EASTL/algorithm.h>
#include <EASTL/string.h>
#include <new>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

using namespace Fesl;

extern template void ListenerList::FUN_00438090<ConnectionListener>(void (ConnectionListener::*)(int), int);
extern template void ListenerList::FUN_00438090<ConnectionListener, void>(void (ConnectionListener::*)(void *), void *);

int FUN_0041E7E0(int, int, int);
void __fastcall FUN_00434ED0(int **, void *, int *, int *); // 0x00434ED0, the pointer vectors' insert body
void __fastcall FUN_004361C0(TextStore *, int, const eastl::string *);

struct FeslBuffer
{
    char pad0[4];
    unsigned char *data;
    char pad8[0x400];
    unsigned size;
    char pad40c[4];
    unsigned pos;
    int error;
};
struct FeslReader
{
    char pad0[4];
    FeslBuffer *buffer;
    void FUN_00436C50(int *out);
};

struct AwardOwnerFields
{
    int a, b, c, d;
};
struct AwardRecordSource
{
    int a, b, c, d;
    char first[32];
    char second[32];
    Fesl::FeslDateTime date;
    int reserved[3];
    int awardCount;
};
__forceinline void copyAwardString(char *dst, const char *src)
{
    if (!src)
        *dst = 0;
    else
        strncpy(dst, src, 32);
}
class AwardHistoryEntry
{
    int a, b, c, d;
    Fesl::FeslDateTime date;
    int count;
    char second[32], first[32];

  public:
    AwardHistoryEntry(const AwardRecordSource &source);
};

struct FeslData
{
    char pad0[0x18];
    char firstText[0x24];
    char secondText[0x28];
    int numericValue;
    char pad68[0xc];
    bool hasValue;
    void FUN_00437580(int, char *);
};

// From src/ThirdParty_Fesl/0x00434880_FUN_00434880.cpp
// FUNCTION: 0x00434880
void Fesl::ConnectionState12::FUN_00434880(Fesl::TxnPacket *result, int unused)
{
    recordTransaction = 0;
    unsigned code = result->GetStatus();
    if (!code)
    {
        dispatcher->EnterState(12, 0);
        return;
    }
    if (code == 0xa0 && record->flag)
    {
        char storage[sizeof(NameActivation)];
        new (storage) NameActivation(record);
        dispatcher->EnterState(13, reinterpret_cast<int>(storage));
        reinterpret_cast<NameActivation *>(storage)->record.FUN_00431710(0, 0);
        return;
    }
    ConnectionStateMachine *owner = static_cast<ConnectionStateMachine *>(dispatcher);
    if (code == 0xa0 || code == 0xa3)
        FUN_0041E7E0(0x41434354, 0x45525252, code);
    owner->GetListeners()->FUN_00438090(&ConnectionListener::OnPersonaListFailed, code);
}

// From src/ThirdParty_Fesl/0x00434A70_FUN_00434A70.cpp
// FUNCTION: 0x00434A70
void Fesl::ConnectionState12::FUN_00434A70(Fesl::TxnPacket *s, int)
{
    valueTransaction = 0;
    unsigned int code = s->GetStatus();
    if (code == 0)
    {
        dispatcher->EnterState(0xc, 0);
        return;
    }
    ConnectionStateMachine *owner = static_cast<ConnectionStateMachine *>(dispatcher);
    if (code == 0xa0 || code == 0xa3)
        FUN_0041E7E0(0x41434354, 0x45525252, code);
    owner->GetListeners()->FUN_00438090(&ConnectionListener::vf34, code);
}

// From src/ThirdParty_Fesl/0x00435C60_FUN_00435C60.cpp
// FUNCTION: 0x00435C60
void Fesl::CountryTable::vf10(const char *code, int destination)
{
    Entry record;
    unsigned index = 0;
    for (unsigned i = 0; i < GetCount(); ++index, ++i)
    {
        Entry *p = GetAt(i);
        if (strcmp(p->code, code) == 0)
        {
            record = *p;
            break;
        }
    }
    if (index < GetCount())
    {
        // HACK(0x00435C60): eastl's erase written out on the vector's pointers; the exe re-reads begin and end after
        // the bounds check, which eastl::vector::erase does not.
        int **v = reinterpret_cast<int **>(entries); // HACK(0x00435C60)
        if (v && (int)index < v[1] - v[0] && (int)index >= 0)
        {
            int *pos = ((int *volatile *)v)[0] + index; // HACK(0x00435C60)
            int value = *pos;
            int *last = ((int *volatile *)v)[1]; // HACK(0x00435C60)
            if (pos + 1 < last)
                eastl::copy(pos + 1, last, pos);
            --v[1]; // HACK(0x00435C60)
            Fesl::Allocator::GetInstance()->vf08_Free((void *)value, 0);
        }
        if (entries)
        {
            Entry *p = (Entry *)Fesl::Allocator::GetInstance()->vf07_Allocate(0x90, 0);
            int value = (int)p;
            if (p)
                memset(p, 0, 0x90);
            *p = record;
            // HACK(0x00435C60): the vector's insert written out on its three pointers (eastl's insert keeps p out
            // of ebx); the slow path is the shared out-of-line insert body 0x00434ED0.
            int **v = reinterpret_cast<int **>(entries); // HACK(0x00435C60)
            int *pos = v[0] + destination;               // HACK(0x00435C60)
            if (v[1] == v[2] || pos != v[1])             // HACK(0x00435C60)
                FUN_00434ED0(v, pos, pos, &value);       // HACK(0x00435C60)
            else
            {
                int *last = v[1]++; // HACK(0x00435C60)
                if (last)
                    *last = (int)p;
            }
        }
    }
}

// From src/ThirdParty_Fesl/0x00436410_FUN_00436410.cpp
// FUNCTION: 0x00436410
void Fesl::ConnectionState12::FUN_00436410(Fesl::TxnPacket *input, int unused)
{
    PersonaListReader tags;
    tags.FUN_00421AE0(input);
    TextList *list = static_cast<ConnectionStateMachine *>(dispatcher)->session->list08;
    unsigned error = input->GetStatus();
    if (error)
    {
        Fesl::Debug::GetInstance()->Printf(0x80, "ConnMgr: Error enumerating Personas (%d)\n", error);
        reinterpret_cast<TextStore *>(&list->strings)->FUN_00433890();
    }
    else
    {
        int count = 0;
        int bufferWords[64];
        char *buffer = (char *)bufferWords;
        while (tags.FUN_00421B20(buffer, 256))
            ++count;
        reinterpret_cast<TextStore *>(&list->strings)->FUN_00436160(count);
        reinterpret_cast<int *>(&tags)[1] = 0;
        while (tags.FUN_00421B20(buffer, 256))
        {
            eastl::string value(buffer);
            ((void(__thiscall *)(TextStore *, const eastl::string *))FUN_004361C0)(
                reinterpret_cast<TextStore *>(&list->strings), &value);
        }
    }
    static_cast<ConnectionStateMachine *>(dispatcher)
        ->GetListeners()
        ->FUN_00438090(&ConnectionListener::OnPersonaListReceived, static_cast<void *>(list));
}

// From src/ThirdParty_Fesl/0x00436C50_FUN_00436C50.cpp
// FUNCTION: 0x00436C50
void FeslReader::FUN_00436C50(int *out)
{
    __int64 value = 0;
    FeslBuffer *b = buffer;
    if (*(volatile unsigned *)&b->pos + 4 > b->size)
        b->error = -1004;
    else
    {
        unsigned char *data = b->data;
        if (!b->error)
        {
            value = (__int64)data[b->pos++] << 24;
            value |= (__int64)data[b->pos++] << 16;
            value |= (__int64)data[b->pos++] << 8;
            value |= (__int64)data[b->pos++];
        }
    }
    if ((unsigned __int64)value >= 0x80000000ui64)
    {
        *out = (int)(value - 0x80000000ui64);
        return;
    }
    *out = (int)(value + 0x80000000ui64);
}

// From src/ThirdParty_Fesl/0x00437470_FUN_00437470.cpp
// FUNCTION: 0x00437470
AwardHistoryEntry::AwardHistoryEntry(const AwardRecordSource &source) : a(0), b(0), c(0)
{
    *(AwardOwnerFields *)&a = *(const AwardOwnerFields *)&source.a;
    date = source.date;
    count = source.awardCount;
    copyAwardString(second, source.second);
    copyAwardString(first, source.first);
}

// From src/ThirdParty_Fesl/0x00437560_FUN_00437560.cpp
// FUNCTION: 0x00437560
void Fesl::AchievementDefinition::FUN_00437560(const char *s)
{
    copyAwardString(description, s);
}

// From src/ThirdParty_Fesl/0x00437580_FUN_00437580.cpp
// FUNCTION: 0x00437580
void FeslData::FUN_00437580(int type, char *value)
{
    if (type == 2 || type == 3)
    {
        char *p = strstr(value, ";");
        *p = 0;
        sscanf(value, "%32s", secondText);
        char *q = strstr(p + 1, ";");
        *q = 0;
        sscanf(p + 1, "%32s", firstText);
        sscanf(q + 1, "%d", &numericValue);
        hasValue = true;
    }
}
