// best attempt, score 8 (0 = match), GPT-6.1 Terra (Codex): Score 8, zero byte
// differences across all 320 bytes; checker incorrectly treats
// compiler-generated EH handler and funcinfo names containing FUN_00A0F0A0 as
// references to the function address, rejecting addresses 0x00AC9380 and
// 0x00BE4A78. Tried loop layouts, entry constructor, local order, and
// equivalent expressions; byte match achieved, reference checks remain
// erroneous.
#include <string.h>
#include "OC3Ent/Face/FxString.h" // verified class header (tools/adopt.py)
namespace OC3Ent
{
namespace Face
{
void __cdecl FxFree(void *, unsigned);

}
} // namespace OC3Ent
struct FaceText
{
    char *data;
    unsigned capacity, length;
    FaceText &FUN_00A08C90(const FaceText &);
    FaceText(const FaceText &src)
    {
        FUN_00A08C90(src);
    }
    ~FaceText()
    {
        OC3Ent::Face::FxFree(data, capacity);
    }
};
struct Entry
{
    FaceText text;
    unsigned short value;
    Entry(const FaceText &t, const unsigned short *v) : text(t), value(*v)
    {
    }
};
struct Bucket
{
    Entry *data;
    unsigned capacity, length;
    void FUN_00A0EE60(Entry *);
};
struct Table
{
    unsigned count, unk4, unk8, unkC;
    Bucket buckets[128];
};
bool __cdecl FUN_00A08DE0(unsigned *, const char *);

// Inserts a string and its associated value if the string is absent.
// FUNCTION: 0x00A0F0A0
bool __fastcall FUN_00A0F0A0(Table *self, void *, const char *text, const unsigned short *value)
{
    unsigned hash = 0x1505;
    unsigned length = strlen(text);
    for (unsigned i = 0; i < length; ++i)
        hash = hash * 33 + text[i];
    Bucket *bucket = &self->buckets[hash & 0x7f];
    Entry *p = bucket->data;
    Entry *end = bucket->data + bucket->length;
    for (;;)
    {
        if (p == end)
        {
            if (bucket->length)
                ++self->unk8;
            ++self->count;
            OC3Ent::Face::FxString str(text, 0xffffffff);
            Entry entry(*(FaceText *)&str, value);
            bucket->FUN_00A0EE60(&entry);
            return true;
        }
        if (FUN_00A08DE0((unsigned *)p, text))
        {
            ++self->unkC;
            return false;
        }
        ++p;
    }
}
