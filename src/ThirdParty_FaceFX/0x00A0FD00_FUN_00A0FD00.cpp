namespace OC3Ent { namespace Face { void FxFree(void*, unsigned); } }
struct Entry {
 virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
 virtual void unk10(); virtual void unk14(); virtual void unk18(); virtual void unk1C();
 virtual void unk20(); virtual void unk24(); virtual void unk28(); virtual unsigned unk2C();
};
struct Data { ~Data(); };
struct Object { Entry* unk00; int pad04[2]; char unk0C; char pad0D[7]; char* unk14; unsigned unk18; char* unk1C; unsigned unk20; int unk24; Data* unk28; void FUN_00A0E8A0(bool); };

// Releases the object's buffers, data, and wrapped object.
// FUNCTION: 0x00A0FD00
void __fastcall FUN_00A0FD00(Object* self, void*) {
 if (self->unk14) { OC3Ent::Face::FxFree(self->unk14, self->unk18 + 1); self->unk14 = 0; self->unk18 = 0; }
 if (self->unk1C) { OC3Ent::Face::FxFree(self->unk1C, self->unk20 + 1); self->unk1C = 0; self->unk20 = 0; }
 self->FUN_00A0E8A0(false);
 if (self->unk28) self->unk28->~Data();
 OC3Ent::Face::FxFree(self->unk28, 0x638); *(Data* volatile*)&self->unk28 = 0;
 Entry* entry = *(Entry* volatile*)&self->unk00;
 if (entry) { unsigned size = entry->unk2C(); self->unk00->unk0C(); self->unk00->unk28(); OC3Ent::Face::FxFree(self->unk00, size); self->unk00 = 0; }
 self->unk0C = 0;
}



