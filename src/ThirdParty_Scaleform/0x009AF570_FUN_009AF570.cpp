struct Entry { unsigned flags : 31; unsigned compact : 1; int unk04[3]; int value; unsigned short unk14, unk16; int unk18; __forceinline bool IsCompact() const { return compact ? true : false; } __forceinline float Value() const { if (IsCompact()) return (float)value; return (float)value; } };
struct Layout { Entry** entries; int unk04[4]; unsigned index; int unk18; float unk1C; int unk20; float unk24; };
__forceinline int fits(Layout* p, double x) { float r = p->unk24 - p->unk1C; return x <= r + 20.0; }
// Tests whether an entry fits within the current range.
// FUNCTION: 0x009AF570
int __fastcall FUN_009AF570(Layout* p, void*, const unsigned index0, float offset)
{
    unsigned index = index0;
    Entry* e = p->entries[index]; unsigned current = p->index;
    if (index == current) {
        float v = e->Value();
        return fits(p, v + offset);
    }
    if (index <= current) return 0;
    float v = e->Value();
    if (e->IsCompact()) index = e->unk16; else index = e->unk18;
    return fits(p, (float)(int)index + v + offset);
}


