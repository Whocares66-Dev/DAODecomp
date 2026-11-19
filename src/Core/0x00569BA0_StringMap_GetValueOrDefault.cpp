void __cdecl _invalid_parameter_noinfo();

struct StringMap {
    int pad0[0x11];
    void* GetValueOrDefault(const void* iterator);
};

// FUNCTION: 0x00569BA0
void* StringMap::GetValueOrDefault(const void* iterator) {
    const int* it = (const int*)iterator;
    if (*((const char*)iterator + 8) != 0) {
        if (*(const int*)iterator == 0) {
            _invalid_parameter_noinfo();
        }
        if (it[1] == ((const int*)it[0])[1]) {
            _invalid_parameter_noinfo();
        }
        return (void*)(it[1] + 0x24);
    }
    return (void*)((char*)this + 0x44);
}
