#include "OC3Ent/Face/FxString.h" // verified class header (tools/adopt.py)
#include <string.h>

struct FaceText
{
    char *data;
    unsigned capacity, length;
    FaceText &FUN_00A08C90(const FaceText &);
    FaceText(const OC3Ent::Face::FxString &s)
    {
        FUN_00A08C90(*(const FaceText *)&s);
    }
    ~FaceText()
    {
        OC3Ent::Face::FxFree(data, capacity);
    }
};
struct FaceHashEntry
{
    FaceText text;
    unsigned value;
    FaceHashEntry(const OC3Ent::Face::FxString &s, unsigned *v) : text(s), value(*v)
    {
    }
};
struct Bucket
{
    FaceHashEntry *data;
    unsigned capacity, count;
    void FUN_00A15D40(const FaceHashEntry &);
};
struct FxTable
{
    unsigned count, unk4, collisions, hits;
    Bucket buckets[4096];
    bool FUN_00A09250(const char *, unsigned *);
};
bool __cdecl FUN_00A08DE0(unsigned *, const char *);
// Inserts a string and value into a hash bucket when the string is absent.

// From src/ThirdParty_FaceFX/0x00A09250_FUN_00A09250.cpp
// FUNCTION: 0x00A09250
bool FxTable::FUN_00A09250(const char *text, unsigned *value)
{
    unsigned hash = 0x1505;
    unsigned len = strlen(text);
    for (unsigned i = 0; i < len; ++i)
        hash = hash * 33 + text[i];
    Bucket *b = &buckets[hash & 0xfff];
    FaceHashEntry *p = b->data;
    FaceHashEntry *end = p + b->count;
    for (;;)
    {
        if (p == end)
            break;
        if (FUN_00A08DE0((unsigned *)&p->text, text))
        {
            ++hits;
            return 0;
        }
        ++p;
    }
    if (b->count)
        ++collisions;
    ++count;
    OC3Ent::Face::FxString str(text, 0xffffffff);
    FaceHashEntry entry(str, value);
    b->FUN_00A15D40(entry);
    return 1;
}
