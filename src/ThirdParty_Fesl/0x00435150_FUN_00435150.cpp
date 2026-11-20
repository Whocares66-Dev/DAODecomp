namespace FESL { void Free(void*, unsigned); }
struct FESLSub { void FUN_00433890(); };
struct FESLObject {
    void* Dispose(unsigned char flags);
};
// FUNCTION: 0x00435150
void* FESLObject::Dispose(unsigned char flags) {
    FESLSub* sub = this ? (FESLSub*)((char*)this + 4) : 0;
    sub->FUN_00433890();
    *(int*)this = 0x00AE4B7C;
    if (flags & 1) FESL::Free(this, 8);
    return this;
}
