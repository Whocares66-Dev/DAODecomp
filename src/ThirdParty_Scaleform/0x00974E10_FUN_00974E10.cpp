struct ScaleformOwner {
    void FUN_00974E10(unsigned* param_1, unsigned param_2);
    void FUN_00974450(void* local, unsigned hash);
};
struct LocalPair { unsigned* first; unsigned second; };

// FUNCTION: 0x00974E10
void ScaleformOwner::FUN_00974E10(unsigned* param_1, unsigned param_2) {
    LocalPair local = { param_1, param_2 };
    unsigned hash = ((unsigned char*)param_1)[7] ^ ((unsigned char*)param_1)[6];
    hash ^= (unsigned short)param_1[1];
    hash ^= param_1[0] >> 6;
    hash ^= param_1[0];
    FUN_00974450(&local, hash);
}
