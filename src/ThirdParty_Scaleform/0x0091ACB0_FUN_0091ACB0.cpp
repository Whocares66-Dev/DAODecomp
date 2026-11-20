class GLock { public: void Lock(); void Unlock(); };
struct Entry { int unk0; int unk4; int unk8; };
struct Table { Entry* unk0; int FUN_00918FC0(unsigned*); };
struct State { char pad0[0x70]; int unk70; char pad74[0x50]; GLock unkC4; char padC5[0x1b]; Table unkE0; };
struct Link2 { char pad0[0x1c]; State* unk1C; };
struct Link1 { char pad0[0x10]; Link2* unk10; };
struct Object { char pad0[0x1c]; Link1* unk1C; void* FUN_0091ACB0(unsigned); };
// Looks up an entry in the associated table while holding its optional lock.
// FUNCTION: 0x0091ACB0
void* Object::FUN_0091ACB0(unsigned key) {
    State* state = unk1C->unk10->unk1C;
    State* locked = 0;
    if (state->unk70 < 2) { locked = state; state->unkC4.Lock(); }
    Table* table = &unk1C->unk10->unk1C->unkE0;
    int index = table->FUN_00918FC0(&key);
    Entry* entry = index < 0 ? 0 : &table->unk0[index + 1];
    void* result = entry ? &entry->unk4 : 0;
    if (locked) locked->unkC4.Unlock();
    return result;
}
