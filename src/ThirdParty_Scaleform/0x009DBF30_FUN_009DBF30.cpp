__forceinline bool Contains(unsigned a, unsigned b, unsigned s) { return b > 0 && a <= s && s < a + b; }
struct ScaleformUnknown { int a; unsigned b; int FUN_00985120(); };
struct Entry { unsigned start, length; int delta; unsigned adjustedStart, adjustedLength; char pad[20]; };
struct Source { char pad[0x1c]; ScaleformUnknown value; char pad2[0x14]; unsigned start; };
struct Context { Entry* entries; unsigned count; char pad[8]; unsigned start, length; bool flag18, flag19; void FUN_009DBF30(Source* source); };
// Initializes adjusted ranges from the supplied source.
// FUNCTION: 0x009DBF30
void Context::FUN_009DBF30(Source* source) {
    length = 0; start = 0;
    if (source) { start = source->start; length = source->value.FUN_00985120(); }
    unsigned n = count;
    flag18 = false; flag19 = false;
    for (unsigned i = 0; i < n; ++i) {
        Entry* e = &entries[i];
        unsigned a = e->start, b = e->length;
        e->adjustedStart = a; e->adjustedLength = b;
        if (length > 0) {
            if (Contains(a, b, start)) {
                if (e->delta >= 0) e->adjustedStart = e->delta + a;
                else e->adjustedLength = length + b;
            } else if (a > start) e->adjustedStart = length + a;
        }
    }
}


