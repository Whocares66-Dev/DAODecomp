struct Index { int pad; int** FUN_004381C0(int**, unsigned*); };
struct FeslObject { int pad; Index index; unsigned FUN_004385C0(unsigned); };
__forceinline int* Find(Index* index, int** result, unsigned key) {
    return *index->FUN_004381C0(result, &key);
}
// Finds a value by key, returning zero when the entry is absent.
// FUNCTION: 0x004385C0
unsigned FeslObject::FUN_004385C0(unsigned key) {
    int* result;
    int* node = Find(&index, &result, key);
    if (node == (int*)((char*)this + 8)) return 0;
    return *(unsigned*)((char*)node + 0x14);
}
