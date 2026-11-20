struct Entry { int next; int hash; int state; int pad[5]; };
struct Table { int entryCount; unsigned sizeMask; };
struct Hash { Table* pTable; };
struct Iterator {
    Hash* pHash; unsigned Index;
    void FUN_0097BFC0();
};
// Advances a hash iterator to the next non-empty entry.
// FUNCTION: 0x0097BFC0
void Iterator::FUN_0097BFC0() {
    if (Index <= pHash->pTable->sizeMask) {
        Index++;
        while (Index <= pHash->pTable->sizeMask) {
            if (((Entry*)pHash->pTable)[Index].state != -2) break;
            Index++;
        }
    }
}
