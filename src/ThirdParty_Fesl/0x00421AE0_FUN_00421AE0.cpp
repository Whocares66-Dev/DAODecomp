// Stores its argument at +0, looks up the "personas.[]" tag field in it and records the
// field's number at +8 (0 when the lookup fails). Returns this.
// Class name is a placeholder: no evidence in the exe for the class itself.

namespace DirtySDK {
int TagFieldGetNumber(void* tag, int index);
}

struct FeslTagHolder {
    void* ptr;      // +0
    int unk4;       // +4
    int count;      // +8

    FeslTagHolder* FUN_00421AE0(void* p);
    void* FUN_0041FC40(const char* name);   // address library has no name yet
};

// FUNCTION: 0x00421AE0
FeslTagHolder* FeslTagHolder::FUN_00421AE0(void* p) {
    this->ptr = p;
    void* tag = ((FeslTagHolder*)p)->FUN_0041FC40("personas.[]");
    this->count = tag ? DirtySDK::TagFieldGetNumber(tag, 0) : 0;
    this->unk4 = 0;
    return this;
}

