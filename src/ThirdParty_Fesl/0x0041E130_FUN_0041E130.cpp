char* __cdecl strncpy(char* dst, const char* src, unsigned int count);
struct Buffer40 {
    char data[0x40];
    Buffer40* FUN_0041E130(const char* src);
};
// FUNCTION: 0x0041E130
Buffer40* Buffer40::FUN_0041E130(const char* src) {
    if (this != (Buffer40*)src) {
        if (src == 0) {
            data[0] = 0;
        } else {
            strncpy(data, src, 0x40);
        }
    }
    return this;
}
