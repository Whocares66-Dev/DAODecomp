struct RefCounted { int pad[3]; int refCount; void Release(); };
struct FUN_0097B320_t { int pad[2]; RefCounted* second; RefCounted* first; void ReleasePair(); };

// Decrements the two referenced objects and releases each one when its count reaches zero.
// FUNCTION: 0x0097B320
void FUN_0097B320_t::ReleasePair() {
    RefCounted* p = first;
    if (--p->refCount == 0)
        p->Release();
    p = second;
    if (--p->refCount == 0)
        p->Release();
}
