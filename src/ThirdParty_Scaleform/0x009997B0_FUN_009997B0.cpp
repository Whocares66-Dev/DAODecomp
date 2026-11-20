struct FUN_00990BB0_This { void FUN_00990BB0(int); };
struct FUN_009DBEF0_t { void* Find(int); };
void* __fastcall FUN_009940B0(char*);
struct FUN_009995F0_This { char pad0[0x10]; char* unk10; char pad14[0x51]; unsigned char unk65; void FUN_009995F0(unsigned, int, int); };
struct Record { int a, b, c; char pad[12]; int x,y,z; char w; };
struct Item { int x,y,z; char w; char pad[3]; };
struct FUN_009997B0_This {
 char pad0[0x14]; FUN_009995F0_This* unk14; char pad18[0x20]; unsigned unk38; char pad3c[0xc]; unsigned char unk48; char pad49[3]; Item items[5]; char pad9c[4]; int keys[10]; unsigned char count;
 void FUN_009997B0(int a, unsigned b, int index);
};
// Adds a record and updates the affected range.
// FUNCTION: 0x009997B0
void FUN_009997B0_This::FUN_009997B0(int a, unsigned b, int index) {
 unk48 = 1;
 if (count < 10) {
  FUN_009DBEF0_t* table = (FUN_009DBEF0_t*)FUN_009940B0(unk14->unk10);
  Record* r = (Record*)table->Find(keys[count++]);
  r->a = unk38;
  r->c = a;
  r->b = b;
  Item* item = &items[index];
  r->x = item->x;
  r->y = item->y;
  r->z = item->z;
  r->w = item->w;
  ((FUN_00990BB0_This*)unk14->unk10)->FUN_00990BB0((int)r);
  if (b > 0) {
   unk14->FUN_009995F0(unk38 + a + b, 0, unk14->unk65 & 0xffffff01);
   unk14->FUN_009995F0(unk38 + a, 0, unk14->unk65 & 0xffffff01);
  }
 }
}


