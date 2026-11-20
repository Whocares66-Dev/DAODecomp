typedef void (__thiscall *FirstCallback)(void*);
typedef void (__fastcall *SecondCallback)(void*, int);
struct Callbacks { FirstCallback first; SecondCallback second; };
struct Payload { void FUN_00939BB0(unsigned*, int, bool); };
struct Entry { int pad[2]; Callbacks* functions; int padC; Payload payload; };
struct State { char pad[0x7c]; unsigned char flag; char pad7D[0x5b]; Entry** entries; unsigned count; };
// Invokes callbacks around processing the last entry, if present.
// FUNCTION: 0x0093A830
void __fastcall FUN_0093A830(State* self, void*, unsigned* arg1, int arg2)
{
    Entry** slot = self->entries + self->count - 1;
    if (*slot) (*slot)->functions->first(*slot);
    Entry* entry = *slot;
    if (entry) {
        entry->payload.FUN_00939BB0(arg1, arg2, self->flag > 6);
        entry->functions->second(entry, 0);
    }
}
