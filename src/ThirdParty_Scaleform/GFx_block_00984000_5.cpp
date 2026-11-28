
typedef unsigned short wint_t;
extern "C" wint_t __cdecl _towlower(int);
void FUN_009879C0();

struct Entry
{
    int unk0;
    unsigned unk4;
    char pad8[20];
    unsigned unk1C;
};
struct Array
{
    Entry **data;
};
__forceinline int compare(Entry *entry, unsigned *key)
{
    unsigned value = *key;
    unsigned start = entry->unk1C;
    if (value >= start && value < start + entry->unk4)
        return 0;
    return start - value;
}
// Searches sorted ranges for the address in the key.

struct Ref;
struct RefOps
{
    void(__fastcall *add)(Ref *);
    void(__fastcall *release)(Ref *, int);
};
struct Ref
{
    int unk0, unk4;
    RefOps *unk8;
};
typedef struct
{
    int unk0, unk4, unk8;
    Ref *unkC;
    void *FUN_00985D30(int a, int b, int c, Ref *p);
} Data;
// Copies three values and replaces a reference-counted pointer.

struct Stream
{
    char *unk0;
    char *unk4;
    char *unk8;
    int unkC;
    bool unk10;
    void FUN_00986310();
    __forceinline void advance();
};
int __stdcall FUN_0090E7B0(char **);
void Stream::advance()
{
    unk0 = unk4;
    if (unk10 && *unk4 == '&')
        FUN_00986310();
    else if (unk4 < unk8)
        unkC = FUN_0090E7B0(&unk4);
}
struct Parser
{
    int unk0;
    Stream stream;
    void FUN_00986FA0();
};
// Advances through a comment terminator and consumes the next character.

int __cdecl _iswspace(unsigned int);
struct Cursor
{
    unsigned short *current;
    unsigned short *next;
    unsigned short *end;
    unsigned int ch;
    bool entities;
    void FUN_009866A0();
};
struct Buffer
{
    int unk0;
    Cursor cursor;
    unsigned short *data;
    unsigned int capacity;
    unsigned int length;
    void Append(const void *, unsigned int);
    void FUN_00985840(unsigned int);
    void FUN_00987570(unsigned short **, int *);
};
// Reads a token, expanding entities into the buffer when needed.

struct FormatRef;

struct RangeEntry
{
    int start;
    unsigned length;
    FormatRef *format;
};

struct IndexRange
{
    RangeEntry *data;
    unsigned count;
};

struct IndexResult
{
    IndexRange *owner;
    int index;

    __forceinline bool Valid() const
    {
        return index >= 0 && (unsigned)index < owner->count;
    }

    __forceinline const RangeEntry &Entry() const
    {
        return owner->data[index];
    }

    __forceinline void Next()
    {
        if (index < (int)owner->count)
            ++index;
    }
};

struct TextBuffer
{
    const wchar_t *text;
    unsigned length;
};

struct CursorState
{
    unsigned pad[5];
    IndexResult pos;
    TextBuffer *buffer;
    unsigned cursor;

    void FUN_00987800();
};

// Advances the text cursor to the next range boundary or to the end of the
// buffer.

struct FUN_00987A30_Object
{
    int pad0[5];
    int unk14;
    int *Get(int *result, int key, int *distance);
};
extern char DAT_00C3FB72;
int FUN_00985FE0(int a, int b, int c);

struct FUN_00987A90Owner
{
    int pad[5];
    int *table;
    int *FUN_00987A90(int *param_1, int param_2, int *param_3);
};

struct ItemAt1C
{
    int pad[7];
    int offset;
};

extern char DAT_00C3FB73;
int FUN_00986000(int param_1, int param_2, int param_3);

// From src/ThirdParty_Scaleform/0x00985200_FUN_00985200.cpp
// FUNCTION: 0x00985200
int FUN_00985200(Array *array, int count, unsigned *key)
{
    int low = 0;
    int high = count - 1;
    if (high > 0)
    {
        do
        {
            if (high == -1)
                break;
            int mid = (high + low) / 2;
            int cmp = compare(array->data[mid], key);
            if (cmp == 0)
                return mid;
            if (cmp < 0)
                low = mid + 1;
            else
                high = mid - 1;
        } while (low < high);
    }
    if (low == high && compare(array->data[low], key) == 0)
        return low;
    return -1;
}

// From src/ThirdParty_Scaleform/0x00985D30_FUN_00985D30.cpp
// FUNCTION: 0x00985D30
void *Data::FUN_00985D30(int a, int b, int c, Ref *p)
{
    unk0 = a;
    unk4 = b;
    unk8 = c;
    if (p)
        p->unk8->add(p);
    if (unkC)
        unkC->unk8->release(unkC, 0);
    unkC = p;
    return this;
}

// From src/ThirdParty_Scaleform/0x00987800_FUN_00987800.cpp
// FUNCTION: 0x00987800
void CursorState::FUN_00987800()
{
    if (pos.Valid())
    {
        const RangeEntry &entry = pos.Entry();
        if (cursor < (unsigned)entry.start)
        {
            cursor = entry.start;
        }
        else
        {
            cursor += entry.length;
            pos.Next();
        }
    }
    else
    {
        cursor = buffer->length;
    }
}

// From src/ThirdParty_Scaleform/0x00987A10_FUN_00987A10.cpp
// FUNCTION: 0x00987A10
void __stdcall FUN_00987A10(unsigned count)
{
    for (; count > 0; --count)
        FUN_009879C0();
}
