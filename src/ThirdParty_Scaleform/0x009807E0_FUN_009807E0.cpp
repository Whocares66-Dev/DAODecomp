#include <string.h>
struct Control;
struct Owner { Control* control; void FUN_009807E0(const char* text); };
struct Manager { Control* FUN_009803E0(const char*, int); };
struct Control { int unk0; Manager* manager; int unk8; int refs; void FUN_009802B0(); };
// Replaces the referenced string with an interned copy and adjusts reference counts.
// FUNCTION: 0x009807E0
void Owner::FUN_009807E0(const char* text) {
    const char* start = text;
    int length = strlen(start);
    Manager* m = control->manager;
    Control* result = m->FUN_009803E0(start, length);
    ++result->refs;
    Control* old = control;
    if (--old->refs == 0) old->FUN_009802B0();
    control = result;
}

