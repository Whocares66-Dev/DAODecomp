#include <string.h>

typedef struct { void FUN_009907E0(const char*, int, int, bool, int, int); } Buffer;
typedef struct {
    virtual void vf0();
    virtual void vf4(int);
    char pad[12];
    Buffer* buffer;
    char pad14[0x139];
    unsigned char flags : 2; unsigned char bit : 1;
    void FUN_00990FD0(const char*, int, int);
} Object;
// Sets text on the buffer and notifies the object.
// FUNCTION: 0x00990FD0
void Object::FUN_00990FD0(const char* text, int length, int arg) {
    if (length == -1) length = strlen(text);
    buffer->FUN_009907E0(text, length, 0, bit, arg, 0);
    vf4(6);
}






