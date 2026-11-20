struct RefObj { int pad[3]; int refs; };
struct SmallObject { void FUN_0090EA90(void*, void*, unsigned int); };
struct Factory { int* FUN_00980540(void*, void*, void*, void*); };
struct ScaleformThing {
    int* vtable;
    int* FUN_00980650(int* out, unsigned int value);
};
// Builds a reference-counted result from the supplied value.
// FUNCTION: 0x00980650
int* ScaleformThing::FUN_00980650(int* out, unsigned int value) {
    char local[8];
    int* result = 0;
    ((SmallObject*)&result)->FUN_0090EA90(local, &result, value);
    int* vtable = this->vtable;
    Factory* factory = (Factory*)vtable[1];
    int* object = factory->FUN_00980540((void*)vtable[0], (void*)vtable[5], local, result);
    *out = (int)object;
    ((RefObj*)object)->refs++;
    return out;
}




