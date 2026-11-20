struct Data { int words[8]; float matrix[6]; int unk38; float unk3C; int key; char pad44[6]; char unk4A, unk4B; int unk4C; };
struct Object;
void __fastcall FUN_0096EBB0(Object*, void*, const Data&);
namespace Renderer { class ScaleformRenderer { public:
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual bool vf14(); virtual void vf18(); virtual void vf1C(int); virtual void vf20(int);
 char pad04[0x14]; int key; int unk1C; float unk20;
 void FUN_0096EB80(const float*); void FUN_0096EBB0(const Data&);
}; }
struct Entry { int flags; Renderer::ScaleformRenderer* value; };
struct Container { Entry* entries; unsigned count; int FUN_009DABB0(int); void FUN_009DAD90(const Data&); };
// Updates a matching entry from its supplied data.
// FUNCTION: 0x009DAD90
void Container::FUN_009DAD90(const Data& data) {
 int key = data.key;
 unsigned i = FUN_009DABB0(key);
 if (i < count) {
  Renderer::ScaleformRenderer* value = entries[i].value;
  if (value->key == key) {
   entries[i].flags &= ~2;
   if (value->vf14()) {
    if (data.unk4B) value->FUN_0096EBB0(data);
    if (data.unk4A) value->FUN_0096EB80(data.matrix);
    if (data.unk38) value->vf1C(data.unk38);
    if (data.unk4C) value->vf20(data.unk4C);
    value->unk20 = data.unk3C;
   }
  }
 }
}

