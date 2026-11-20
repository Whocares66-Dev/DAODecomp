struct Entry { void FUN_00983480(unsigned char*); };
struct State {
    char pad[0x7c]; unsigned char flag; char pad7D[0x5b]; Entry** entries; unsigned count;
    Entry* FUN_009391B0(unsigned*);
    void FUN_0093CC30(unsigned*, unsigned char*);
};
void __fastcall FUN_0093A830(State*, void*, unsigned*, int);
// FUN_0093CC30 validates the final entry, then dispatches processing or its callback.
// FUNCTION: 0x0093CC30
void State::FUN_0093CC30(unsigned* param1, unsigned char* param2)
{
    if (count != 0 && entries[count - 1] != 0) {
        Entry* entry = FUN_009391B0(param1);
        if (entry == 0) {
            FUN_0093A830(this, param2, param1, (int)(unsigned char* volatile&)param2);
            return;
        }
        entry->FUN_00983480((unsigned char* volatile&)param2);
    }
}


