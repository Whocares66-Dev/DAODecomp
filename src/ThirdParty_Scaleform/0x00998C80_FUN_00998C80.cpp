struct FUN_009DBEF0_t { int* Find(int); };
struct FUN_00990BB0_This { void FUN_00990BB0(int*); };
FUN_009DBEF0_t* __fastcall FUN_009940B0(FUN_00990BB0_This*);
struct Link { int pad[4]; FUN_00990BB0_This* p; };
struct State { int pad[5]; Link* link; int pad18[12]; unsigned char unk48; char pad49[0x57]; int unkA0[10]; unsigned char unkC8; };
// Clears queued entries through the associated Scaleform object.
// FUNCTION: 0x00998C80
void __fastcall FUN_00998C80(State* self) {
    self->unk48 = 0;
    FUN_009DBEF0_t* table = FUN_009940B0(self->link->p);
    for (unsigned i = 0; i < self->unkC8; ++i) {
        int* entry = table->Find(self->unkA0[i]);
        entry[0] = 0;
        entry[1] = 0;
        self->link->p->FUN_00990BB0(entry);
    }
    self->unkC8 = 0;
}
