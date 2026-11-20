struct FeslDate { int data[4]; FeslDate& operator=(const FeslDate&); };
typedef struct { int unk0; char a[32], b[32], c[32]; int unk64; int v68,v6c,v70,v74,v78,unk7c; FeslDate date; } Record;
// Copies the record fields and its date.
// FUNCTION: 0x00439EF0
Record* __fastcall FUN_00439EF0(Record* self, void*, const Record* other) {
 for (int i=0;i<32;++i) self->a[i]=other->a[i];
 for (int i=0;i<32;++i) self->b[i]=other->b[i];
 for (int i=0;i<32;++i) self->c[i]=other->c[i];
 self->v68=other->v68; self->v6c=other->v6c; self->v70=other->v70; self->v74=other->v74; self->v78=other->v78;
 self->date=other->date;
 return self;
}

