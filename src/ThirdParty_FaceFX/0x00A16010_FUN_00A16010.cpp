// best attempt, score 8 (0 = match), GPT-6.1 Sol (Codex): Best score 13: one SIB byte differs at +0x57 (original [edx+esi], compiled [esi+edx]); infinite loop with insertion in the end-test branch fixed all later body differences (44 to 13). Reversed indexing, integer and signed pointer arithmetic, restrict, unsigned byte cast, signed index, forceinline helpers in both parameter orders, and split hash arithmetic left the SIB unchanged. Nonvolatile text changes loop code. Unsigned return worsened score to 48; break-if layout to 179. One common-result trial failed compilation. Suspect compiler operand ordering. TOOL: checker says original size 73 although full listing covers 320 bytes across split ranges, and reports unnamed EH handler at 0x00AC9380 and funcinfo at 0x00BE4A78 as name errors.
#include <string.h>
namespace OC3Ent { namespace Face {
void __cdecl FxFree(void*, unsigned);
struct FxString { char* data; unsigned capacity, length; FxString(const char*, unsigned); ~FxString() { FxFree(data, capacity); } };
} }
struct FaceText { char* data; unsigned capacity, length; FaceText& FUN_00A08C90(const FaceText&); FaceText(const FaceText& x) { FUN_00A08C90(x); } ~FaceText() { OC3Ent::Face::FxFree(data, capacity); } };
struct Entry { FaceText text; unsigned value; Entry(const FaceText& x, unsigned* v) : text(x), value(*v) {} };
struct Bucket { Entry* data; unsigned capacity, length; void FUN_00A15D40(const Entry&); };
bool __cdecl FUN_00A08DE0(unsigned*, const char*);
struct FaceHash { unsigned count, unk4, collisions, duplicates; Bucket buckets[2048]; bool FUN_00A16010(const char*, unsigned*); };
// Inserts a string and value into a hash bucket unless it is already present.
// FUNCTION: 0x00A16010
bool FaceHash::FUN_00A16010(const char* text, unsigned* value) {
    unsigned hash = 0x1505;
    unsigned len = strlen(text);
    for (unsigned i = 0; i < len; ++i) hash = hash * 33 + text[i];
    Bucket& bucket = buckets[hash & 0x7ff];
    Entry* p = bucket.data;
    Entry* end = p + bucket.length;
    for (;;) {
    if (p == end) {
    if (bucket.length) ++collisions;
    ++count;
    OC3Ent::Face::FxString str(text, 0xffffffff);
    Entry e(*(FaceText*)&str, value);
    bucket.FUN_00A15D40(e);
    return 1;
    }
    if (FUN_00A08DE0((unsigned*)&p->text, text)) { ++duplicates; return 0; }
    ++p;
    }
}
