struct FUN_00987A30_Object { int* Get(int* result, int key, int* distance); };
struct LookupSource { int pad0[4]; FUN_00987A30_Object* lookup; };
struct LookupOwner { int pad0[4]; LookupSource* source; };
struct FUN_00998D60_Object {
    int pad0[5]; LookupOwner* owner; int pad1[8]; int key;
    int GetValue();
};
struct LookupResult { int* value; int distance; };
// FUNCTION: 0x00998D60
int FUN_00998D60_Object::GetValue() {
    LookupResult result;
    owner->source->lookup->Get((int*)&result, key, 0);
    if (result.value != 0 && result.distance >= 0 && result.distance < result.value[1])
        return ((int**)result.value)[0][result.distance];
    return 0;
}

