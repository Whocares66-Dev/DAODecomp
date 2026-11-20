namespace OC3Ent { namespace Face { void* __cdecl FxAlloc(unsigned int); } }
struct FUN_00A16800_Class {
    void* data;
    int count;
    int unk8;
    FUN_00A16800_Class(int count);
};
// Allocates storage for count 20-byte elements and initializes the array fields.
// FUNCTION: 0x00A16800
FUN_00A16800_Class::FUN_00A16800_Class(int count) : data(count == 0 ? 0 : OC3Ent::Face::FxAlloc(count * 20)), count(count), unk8(0) {}

