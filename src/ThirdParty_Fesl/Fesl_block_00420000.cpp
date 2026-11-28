#include <stdio.h>
#include <string.h>

typedef void(__thiscall *LogCall)(void *, const char *);
typedef void(__thiscall *NotifyCall)(void *, int, int);
extern void ***DAT_00C1D9E8;

class TagFieldOwner
{
  public:
    int FUN_0041FC40(const char *);
    bool FUN_004202F0(const char *, void *, int);
};
struct FeslLogVtable
{
    void *pad[5];
    void(__cdecl *log)(void *, int, const char *);
};
struct FeslLog
{
    FeslLogVtable *vtable;
};
extern FeslLog *DAT_00c1d9e8;
namespace DirtySDK
{
int __cdecl TagFieldGetString(int, char *, int, const char *);
int __cdecl Base64Decode(int, char *, void *);
} // namespace DirtySDK
// Decodes a named tag field into the supplied buffer.

struct UnnamedRecord
{
    const char *unk0;
    const char *unk4;
    int unk8;
    bool FUN_00420780(const UnnamedRecord &other);
};
// Compares the strings and optional value of two records.

// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, zero bytes
// differ; checker wrongly rejects FUN_0041FB90::FUN_0041FBE0 at 0x0041FBE0
// because names_agree matches the class placeholder address 0x0041FB90 before
// the method address. Existing matched callee declares this exact class and
// method; no truthful rename is indicated. Initializing the return byte before
// copying fields fixed all register differences.
extern "C" int __cdecl printf(const char *, ...);
struct FUN_0041FB90
{
    int unk0, unk4;
    short unk8;
    char padA[2];
    char *data;
    unsigned length;
    unsigned count;
    int unk18, unk1C;
    char pad20[12];
    char unk2C;
    char pad2D[3];
    char *chunkBegin;
    char *chunkEnd;
    char *FUN_0041FBE0(char *, unsigned);
};
struct Result
{
    int unk0, unk4;
    char *unk8;
    unsigned unkC;
    char unk10;
    char pad11[7];
    int unk18;
    short unk1C;
};
// Copies fields and selects or allocates the string buffer.

typedef struct
{
    void *unk0;
    void *unk4;
    unsigned(__thiscall *unk8)(void *);
} ClockVtable;
extern struct
{
    ClockVtable *unk0;
} DAT_00BF1DD4;
typedef struct
{
    int pad[20];
    unsigned unk50;
} FeslEntry;
typedef struct
{
    int pad[7];
    unsigned unk1C;
    void FUN_004209F0(FeslEntry *entry, unsigned delay);
} FeslContext;
// Updates an entry delay and the earliest stored delay.

struct FeslThing
{
    int pad[45];
    int unkB4;
};

struct FeslObject
{
    int FUN_0041FC40(void *);
};
extern void *DAT_00BF1494;
namespace DirtySDK
{
int TagFieldGetNumber(int, int);
}
// Looks up a tag field from the object, then parses its number.

struct Obj
{
    int pad[7];
    unsigned flags;
};

struct FUN_00420B00_Arg
{
    int pad[7];
    unsigned flags;
};

extern const char *PTR_DAT_00bf1084;
namespace Fesl
{
class FeslDateData
{
  public:
    FeslDateData() : day(1), month(1), year(1970), hour(0), minute(0), second(0)
    {
    }
    unsigned char day, month;
    unsigned short year;
    unsigned char hour, minute, second;
};
class FeslDateTime : public FeslDateData
{
  public:
    virtual ~FeslDateTime();
    FeslDateTime()
    {
    }
};
} // namespace Fesl
struct FeslText
{
    char text[32];
    int a, b;
    __forceinline void init(const char *s)
    {
        if (!s)
            text[0] = 0;
        else
            strncpy(text, s, 32);
        a = 0;
        b = 0;
    }
};
struct FeslRecord
{
    int a, b, c;
    char pad0[4];
    char text1[32];
    char text2[32];
    Fesl::FeslDateTime date1, date2;
    int unk68, unk6c;
    FeslText text3;
};

#include <time.h>
union TimeValue {
    __int64 value;
    struct
    {
        unsigned low;
        int high;
    } parts;
};
class FeslDateTime
{
  public:
    void FUN_0041DB20(unsigned low, int high);
    void vfunction3();
};

// From src/ThirdParty_Fesl/0x00420820_FUN_00420820.cpp
// FUNCTION: 0x00420820
void __fastcall FUN_00420820(void *self)
{
    ((LogCall)(*DAT_00C1D9E8)[4])(DAT_00C1D9E8, "conn made\n");
    void ***object = *(void ****)((char *)self + 0x33bc);
    ((NotifyCall)(*object)[2])(object, 3, 0);
}

// From src/ThirdParty_Fesl/0x004209F0_FUN_004209F0.cpp
// FUNCTION: 0x004209F0
void FeslContext::FUN_004209F0(FeslEntry *entry, unsigned delay)
{
    unsigned now = DAT_00BF1DD4.unk0->unk8(&DAT_00BF1DD4);
    entry->unk50 = now + delay;
    if (!unk1C || entry->unk50 < unk1C)
        unk1C = entry->unk50;
}

// From src/ThirdParty_Fesl/0x00420A70_FUN_00420A70.cpp
// FUNCTION: 0x00420A70
int __stdcall FUN_00420A70(FeslThing *p, int unused)
{
    return p->unkB4;
}

// From src/ThirdParty_Fesl/0x004221B0_FUN_004221B0.cpp
// Initializes the record and its two date values.
// FUNCTION: 0x004221B0
FeslRecord *__fastcall FUN_004221B0(FeslRecord *p)
{
    p->a = 0;
    p->b = 0;
    p->c = 0;
    p->date1.Fesl::FeslDateTime::FeslDateTime();
    p->date2.Fesl::FeslDateTime::FeslDateTime();
    p->date2.hour = 0;
    p->date2.minute = 0;
    p->date2.second = 0;
    p->text3.init(PTR_DAT_00bf1084);
    p->text1[0] = 0;
    p->text2[0] = 0;
    p->unk68 = 0;
    return p;
}

// From src/ThirdParty_Fesl/0x00422BC0_FUN_00422BC0.cpp
// FUNCTION: 0x00422BC0
void FeslDateTime::vfunction3()
{
    TimeValue now;
    _time64(&now.value);
    FUN_0041DB20(now.parts.low, now.parts.high);
}
