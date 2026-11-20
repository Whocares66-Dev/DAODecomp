#include <string.h>
struct Input {
    int unk00;
    int first;
    int last;
    int unk0C[3];
    char text[0x20];
    int unk38;
};

struct Helper {
    void FUN_00439D00(int count);
    void FUN_0043ADA0(int first, int last, const Input* owner);
};

struct Owner {
    int unk00;
    Helper helper;
    int pad08[4];
    char text[0x20];
    int unk38;
    Owner* FUN_0043C190(const Input* other);
};

// Copies the sequence, text, and trailing field from another object.
// FUNCTION: 0x0043C190
Owner* Owner::FUN_0043C190(const Input* other) {
    helper.FUN_00439D00((other->last - other->first) >> 5);
    helper.FUN_0043ADA0(other->first, other->last, (const Input* volatile&)other);
    strcpy(text, other->text);
    unk38 = other->unk38;
    return this;
}




