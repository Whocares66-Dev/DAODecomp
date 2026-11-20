struct FUN_009DCF80_owner {
    char pad0[0x2c];
    bool FUN_009DCF80(void* param);
};

// FUNCTION: 0x009DCF80
bool FUN_009DCF80_owner::FUN_009DCF80(void* param) {
    void* current = param;
    void* sentinel = (char*)this + 0x2c;
    while (true) {
        if (param == sentinel) return true;
        if (current == sentinel) break;
        param = *(void**)param;
        current = *((void**)current + 1);
    }
    return false;
}
