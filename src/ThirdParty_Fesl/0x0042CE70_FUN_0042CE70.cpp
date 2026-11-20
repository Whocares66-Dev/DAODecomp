#include <stdio.h>
struct Message { void FUN_00424580(const char*, unsigned); void FUN_00424690(const char*, const char*); };
struct Owner { unsigned lo, hi, type, unkC; };
// Writes the owner count and each owner's ID and type to the message.
// FUNCTION: 0x0042CE70
void __stdcall FUN_0042CE70(Message* msg, Owner* owners, unsigned count) {
    struct { int data[8]; } key, value;
    msg->FUN_00424580("owners.[]", count);
    if (owners) {
        for (unsigned i = 0; i < count; ++i, ++owners) {
            sprintf((char*)&key, "owners.%d.ownerId", i);
            sprintf((char*)&value, "%I64d", owners->lo, owners->hi);
            msg->FUN_00424690((char*)&key, (char*)&value);
            sprintf((char*)&key, "owners.%d.ownerType", i);
            msg->FUN_00424580((char*)&key, owners->type);
        }
    }
}
