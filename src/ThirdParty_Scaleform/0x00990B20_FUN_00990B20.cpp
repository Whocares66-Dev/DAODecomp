struct FUN_00990B20 {
    char pad0[0x1c];
    void* ptr;
    void Update(int, int, int, int);
};
// FUNCTION: 0x00990B20
void FUN_00990B20::Update(int, int, int, int) {
    if (ptr) *(unsigned char*)((char*)ptr + 0x18) = 1;
}
