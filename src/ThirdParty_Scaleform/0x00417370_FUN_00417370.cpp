// Candidate for 0x00417370 FUN_00417370. Check: python tools/daocheck.py <this file>
// Copies the 8-byte entries of another array into this one, resizing this array first.

struct Entry8 { unsigned lo; unsigned hi; };

// Stand-in for the class (unknown): data at +0, count at +4.
class StandInArray8 {
public:
    Entry8* items;      // +0
    unsigned count;     // +4
    void FUN_004172D0(unsigned n);
    void CopyFrom(StandInArray8* other);
};

// FUNCTION: 0x00417370
void StandInArray8::CopyFrom(StandInArray8* other)
{
    FUN_004172D0(other->count);
    for (unsigned i = 0; i < count; ++i) {
        unsigned off = i * 8;
        Entry8* s = (Entry8*)((char*)other->items + off);
        Entry8* d = (Entry8*)((char*)items + off);
        d->lo = s->lo;
        d->hi = s->hi;
    }
}
