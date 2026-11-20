#include <intrin.h>
struct InputTag { int* FUN_0041FC40(const char* name); };
namespace DirtySDK { int TagFieldGetNumber(int* field, int zero); }
struct ZeroPair { int a; int b; };
struct TagNumber { void* input; int value; int number; TagNumber* FUN_00421A30(void* input); };
// Initializes a tag lookup and its numeric value from names.[].
// FUNCTION: 0x00421A30
TagNumber* TagNumber::FUN_00421A30(void* input) {
    this->input = input;
    int* field = ((InputTag*)input)->FUN_0041FC40("names.[]");
    if (field) {
        this->number = DirtySDK::TagFieldGetNumber(field, 0);
        this->value = 0;
    } else {
        ZeroPair zero = {};
        this->number = zero.a; _ReadWriteBarrier();
        this->value = zero.b;
    }
    return this;
}


