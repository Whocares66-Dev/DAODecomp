#include <windows.h>
#include <math.h>
class GMemory { public: static void* __stdcall Alloc(unsigned); static void __stdcall Free(void*); };
struct Ref { unsigned unk0; int unk4; LONG refs; unsigned char text[1]; };
struct Entry { int state; Ref* first; Ref* second; int unkC; int unk10; };
struct Table { int unk0; unsigned sizeMask; Entry entries[1]; };
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
class GFxFontMapData { public: Table* table; void FUN_0090DD60() throw(); void FUN_0090DFF0(Ref**, unsigned); void FUN_0090DDF0(unsigned); };
// Resizes the table and transfers its occupied entries.
// FUNCTION: 0x0090DDF0
void GFxFontMapData::FUN_0090DDF0(unsigned n) {
    if (n <= 0) { FUN_0090DD60(); return; }
    unsigned count;
    if (n < 8) count = 8;
    else {
        float v = (float)log((float)(n - 1));
        v = (float)(v / 0.6931471824645996);
        v = (float)(v + 1.0);
        count = 1 << (unsigned)v;
    }
    GFxFontMapData tmp;
    tmp.table = 0;
    tmp.table = (Table*)GMemory::Alloc(count * 20 + 8);
    tmp.table->unk0 = 0;
    tmp.table->sizeMask = count - 1;
    for (unsigned i = 0; i < count; ++i) tmp.table->entries[i].state = -2;
    if (table) {
        unsigned limit = table->sizeMask;
        for (unsigned offset = 0; offset <= limit;) {
            Entry* entry = &((Entry*)((char*)table + 8))[offset];
            if (entry->state != -2) {
                unsigned length = entry->first->unk0 & 0x7fffffff;
                const unsigned char* text = entry->first->text;
                unsigned h = FUN_0090F100(text, length, 0x1505);
                Ref** pair = &entry->first;
                tmp.FUN_0090DFF0(pair, h);
                Ref* p = pair[1];
                if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0) GMemory::Free(p);
                p = pair[0];
                if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0) GMemory::Free(p);
                entry->state = -2;
            }
            ++offset;
        }
        GMemory::Free(table);
    }
    table = tmp.table;
    tmp.table = 0;
    tmp.FUN_0090DD60();
}




