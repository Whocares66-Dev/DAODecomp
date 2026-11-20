struct Unknown {
    int pad[0x22];
    unsigned long long FUN_00425560();
};
// FUNCTION: 0x00425560
unsigned long long Unknown::FUN_00425560() { return *(unsigned long long*)((char*)this + 0x88); }
