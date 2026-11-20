struct Object;
struct Dispatch { void* unk0; void (__fastcall *release)(Object*, int); };
struct Object { int unk0; int unk4; Dispatch* unk8; };
struct State { Object* unk0; Object* unk4; unsigned char unk8; };
void __fastcall FUN_00980BF0(State* state);
struct RefCounted { int unk0[3]; int refs; void FUN_009802B0(); };
struct GMemory { static void __stdcall Free(void* ptr); };
struct Entry { int marker; int unk4; State state; };
struct Array { int unk0; int count; Entry entries[1]; };
struct Holder { Array* entries; void FUN_009357B0(); };

// Releases each live entry, then frees the entry array.
// FUNCTION: 0x009357B0
void Holder::FUN_009357B0()
{
    if (entries)
    {
        for (unsigned i = 0, n = entries->count; i <= n; i++)
        {
            Entry* entry = (Entry*)((char*)entries + 8) + i;
            if (entry->marker != -2)
            {
                FUN_00980BF0(&entry->state);
                RefCounted* ref = (RefCounted*)entry->unk4;
                --ref->refs;
                if (ref->refs == 0)
                    ref->FUN_009802B0();
                entry->marker = -2;
            }
        }
        GMemory::Free(entries);
        entries = 0;
    }
}
