struct Unknown;
struct Array { Unknown** data; int count; void FUN_0098C350(int); };
struct Ref { Array* object; int index; __forceinline bool IsFinished() const { return !object || index < 0 || index >= object->count; } __forceinline void Next() { if (index < object->count) ++index; } };
struct Unknown { int unk0; unsigned unk4; int pad[5]; int unk1C; void FUN_00984FA0(int); void FUN_0098AF80(unsigned, int); void FUN_0098BD90(void*, Unknown*, unsigned, unsigned, unsigned); };
struct TextThing {
 virtual void vf0(); virtual void vf4(); virtual void vf8(); virtual void vfC(int, unsigned); virtual void vf10(); virtual void vf14(Unknown*);
 int unk4, unk8, unkC; void* unk10;
 unsigned FUN_009884B0();
 Ref* FUN_00987A30(Ref*, int, unsigned*);
 void FUN_0098D650(Ref*, Unknown*);
 Array unk14;
 void FUN_0098CB70();
 void FUN_0098D690(int, unsigned);
};
extern char DAT_00C3FB72;
int FUN_00985FE0(int, int, int);
Ref* TextThing::FUN_00987A30(Ref* result, int key, unsigned* distance) {
 int index = FUN_00985FE0((int)&unk14, (int)&key, (int)&DAT_00C3FB72);
 if (index != -1) {
  if (distance) *distance = key - unk14.data[index]->unk1C;
  result->object = &unk14; result->index = index;
 } else { result->object = 0; result->index = -1; }
 return result;
}
void TextThing::FUN_0098D650(Ref* ref, Unknown* p) {
 vf14(p);
 p->FUN_00984FA0((int)unk10);
 if (ref->object && ref->index >= 0 && ref->index < ref->object->count)
  ref->object->FUN_0098C350(ref->index);
}
// Removes a range of text and adjusts subsequent paragraph offsets.
// FUNCTION: 0x0098D690
void TextThing::FUN_0098D690(int pos, unsigned count) {
 if (count == (unsigned)-1) count = FUN_009884B0();
 unsigned remaining = count;
 vfC(pos,remaining);
 unsigned offset;
 Ref ref;
 FUN_00987A30(&ref,pos,&offset);
 Unknown* previous = 0;
 bool join = false;
 if (!ref.IsFinished()) {
  Unknown* p = ref.object->data[ref.index];
  unsigned available = p->unk4 - offset;
  unsigned n = remaining < available ? remaining : available;
  if (n <= p->unk4) {
   join = offset + n >= p->unk4;
   previous = p;
   p->FUN_0098AF80(offset, offset+n);
   remaining -= n;
   ref.Next();
  }
 }
 do {
  if (ref.IsFinished()) break;
  Unknown* p = ref.object->data[ref.index];
  unsigned n = p->unk4;
  if (remaining < n) {
   if (previous && join) {
    previous->FUN_0098BD90(unk10,p,remaining,previous->unk4,n-remaining);
    FUN_0098D650(&ref,p);
    join = false;
   }
   break;
  }
  FUN_0098D650(&ref,p);
  remaining -= n;
 } while (remaining != 0);
 if (!ref.IsFinished()) {
  Unknown* p = ref.object->data[ref.index];
  if (p->unk4 == 0) FUN_0098D650(&ref,p);
  else if (previous && join) {
   previous->FUN_0098BD90(unk10,p,0,previous->unk4,p->unk4);
   FUN_0098D650(&ref,p);
  }
 }
 while (!ref.IsFinished()) {
  ref.object->data[ref.index]->unk1C -= count;
  ref.Next();
 }
end:
 FUN_0098CB70();
}

