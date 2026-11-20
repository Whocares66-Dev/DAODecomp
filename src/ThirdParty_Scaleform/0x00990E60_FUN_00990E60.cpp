#include <string.h>

typedef struct {
    void FUN_0098C2B0();
    void FUN_009907E0(const char*, int, int*, unsigned char, char, int);
} Data;
typedef struct {
    virtual void vfunction0();
    virtual void vfunction1(int);
    char pad4[12];
    Data* unk10;
    char pad14[0x139];
    unsigned char unk14D;
    void FUN_00990E60(const char*, int, char, int*, int);
} Object;

// Updates the text and notifies the object.
// FUNCTION: 0x00990E60
void Object::FUN_00990E60(const char* text, int length, char flag, int* arg, int last)
{
    unk10->FUN_0098C2B0();
    if (length == -1)
        length = strlen(text);
    unk10->FUN_009907E0(text, length, arg, (unk14D >> 2) & 1, flag, last);
    vfunction1(0x106);
}
