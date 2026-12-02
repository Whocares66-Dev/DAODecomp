#include <string.h>
#include "OC3Ent/Face/FxString.h" // verified class header (tools/adopt.py)

struct FaceText
{
    char *data;
    unsigned capacity, length;
    FaceText &FUN_00A08C90(const FaceText &);
    FaceText(const FaceText &x)
    {
        FUN_00A08C90(x);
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
    FaceHashEntry(const FaceText &x, unsigned *v) : text(x), value(*v)
    {
    }
};
struct Bucket
{
    FaceHashEntry *data;
    unsigned capacity, length;
    void FUN_00A15D40(const FaceHashEntry &);
};
bool __cdecl FUN_00A08DE0(unsigned *, const char *);
struct FaceHash
{
    unsigned count, unk4, collisions, duplicates;
    Bucket buckets[2048];
    bool FUN_00A16010(const char *, unsigned *);
};
// Inserts a string and value into a hash bucket unless it is already present.

// From src/ThirdParty_FaceFX/0x00A16010_FUN_00A16010.cpp
// FUNCTION: 0x00A16010
bool FaceHash::FUN_00A16010(const char *text, unsigned *value)
{
    unsigned hash = 0x1505;
    unsigned len = strlen(text);
    for (unsigned i = 0; i < len; ++i)
        hash = hash * 33 + text[i];
    Bucket &bucket = buckets[hash & 0x7ff];
    FaceHashEntry *p = bucket.data;
    FaceHashEntry *end = p + bucket.length;
    for (;;)
    {
        if (p == end)
        {
            if (bucket.length)
                ++collisions;
            ++count;
            OC3Ent::Face::FxString str(text, 0xffffffff);
            FaceHashEntry e(*(FaceText *)&str, value);
            bucket.FUN_00A15D40(e);
            return 1;
        }
        if (FUN_00A08DE0((unsigned *)&p->text, text))
        {
            ++duplicates;
            return 0;
        }
        ++p;
    }
}
