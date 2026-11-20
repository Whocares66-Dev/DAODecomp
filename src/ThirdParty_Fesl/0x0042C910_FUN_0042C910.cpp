#include <stdio.h>
struct Data { unsigned lo, hi, type; };
struct Message { char pad[0x18]; int tag; void FUN_0041FE20(); void FUN_00424690(const char*, const char*); void FUN_00424580(const char*, unsigned); };
extern char* DAT_00BF197C;
extern void __cdecl FUN_0042C2E0(Message*, const char*, int, int);
extern char DAT_00ADFF52[];
// Builds a message with session and owner information and sends it.
// FUNCTION: 0x0042C910
void __stdcall FUN_0042C910(Message* msg, char* session, Data* owner, int a, int b) {
    struct { int data[8]; } buffer;
    char* txn = DAT_00BF197C;
    msg->FUN_0041FE20();
    msg->tag = 0x6773756d;
    msg->FUN_00424690( "TXN", txn);
    msg->FUN_00424690( "sessionId", session);
    msg->FUN_00424580( "ownerType", owner->type);
    sprintf((char*)&buffer, "%I64d", owner->lo, owner->hi);
    msg->FUN_00424690( "ownerId", (char*)&buffer);
    FUN_0042C2E0(msg, DAT_00ADFF52, a, b);
}

