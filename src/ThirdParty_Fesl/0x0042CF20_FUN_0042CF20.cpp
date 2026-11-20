#include <stdio.h>
struct FeslObject {
    void FUN_00424690(const char*, const char*);
    void FUN_00424580(const char*, int);
    void FUN_00428530(FeslObject*, const char**, unsigned);
    void FUN_0042CF20(FeslObject*, const void*, const char**, unsigned, unsigned, int);
};
int FUN_0041E160(unsigned);
struct FeslOwner { __int64 unk0; int unk8; };
// Writes owner and period fields and forwards the list of values.
// FUNCTION: 0x0042CF20
void FeslObject::FUN_0042CF20(FeslObject* object, const void* ownerPtr, const char** values, unsigned count, unsigned period, int past)
{
    int buf[8];
    const FeslOwner* owner = (const FeslOwner*)ownerPtr;
    if (owner) {
        sprintf((char*)buf, "%I64d", owner->unk0);
        object->FUN_00424690("owner", (char*)buf);
        object->FUN_00424580("ownerType", owner->unk8);
    }
    object->FUN_00424580("periodId", FUN_0041E160(period));
    object->FUN_00424580("periodPast", past);
    FUN_00428530(object, values, count);
}
