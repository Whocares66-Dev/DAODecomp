struct UnknownOwner {
    int pad[0x9d];
    unsigned* value;
    void FUN_00936340(int);
    void FUN_00939190();
};

// FUNCTION: 0x00939190
void UnknownOwner::FUN_00939190() {
    unsigned* p = value;
    if (p != 0 && *p > 0) return;
    reinterpret_cast<UnknownOwner*>(reinterpret_cast<char*>(this) + 0x274)->FUN_00936340(0);
}
