struct PairOut { void* first; unsigned second; };
struct RangeOwner { unsigned* data; void Get(PairOut* out); };
// FUNCTION: 0x0090B8C0
void RangeOwner::Get(PairOut* out)
{
    unsigned count = 0;
    unsigned* p = data;
    if (p == 0) { out->first = 0; out->second = 0; return; }
    unsigned limit = p[1];
    p += 2;
    while (count <= limit && *p == 0xfffffffe) { p += 2; ++count; }
    out->first = this;
    out->second = count;
}
