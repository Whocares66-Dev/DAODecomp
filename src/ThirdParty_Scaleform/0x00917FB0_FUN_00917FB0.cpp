struct Entry { int next; int hash; int state; int unkC; };
struct Table { int entryCount; unsigned sizeMask; };
struct Hash { Table* pTable; };
struct Iterator {
    Hash* pHash; unsigned Index;
    void FUN_00917FB0();
};
// Advances a hash iterator to the next non-empty entry.
// FUNCTION: 0x00917FB0
void Iterator::FUN_00917FB0() {
    if (Index <= pHash->pTable->sizeMask) {
        Index++;
        while (Index <= pHash->pTable->sizeMask) {
            if (((Entry*)pHash->pTable)[Index].state != -2) break;
            Index++;
        }
    }
}
