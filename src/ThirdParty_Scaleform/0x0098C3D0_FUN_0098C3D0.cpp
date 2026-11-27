namespace GMemory {
void __stdcall Free(void *);
}
struct Callback;
struct CallbackVtable {
  void *unk0;
  void(__fastcall *unk4)(Callback *, int);
};
struct Callback {
  int unk0[2];
  CallbackVtable *unk8;
};
struct Array {
  void *unk0;
  void FUN_00986B80(int);
};
struct Data {
  int unk0[3];
  Callback *unkC;
  Array unk10;
};
struct Owner {
  Data *unk0;
  Owner &FUN_0098B8D0(Owner &);
  __forceinline void Release();
};
void Owner::Release() {
  Data *p = unk0;
  if (p) {
    p->unk10.FUN_00986B80(0);
    if (p->unk10.unk0)
      GMemory::Free(p->unk10.unk0);
    Callback *cb = p->unkC;
    if (cb)
      cb->unk8->unk4(cb, 0);
    GMemory::Free(p);
  }
}
struct GFxTextParagraphFormat;
struct FormatTable;
struct ScaleformUnknown {
  int unk0;
  unsigned unk4;
  char pad8[20];
  int unk1C;
  __declspec(noinline) unsigned short *FUN_00984FC0(unsigned);
  __declspec(noinline) int FUN_009850D0();
  __declspec(noinline) int FUN_00985120();
};
struct FormatOwner {
  char pad0[0x1c];
  int unk1C;
  void FUN_0098BC90(FormatTable *, GFxTextParagraphFormat *);
};
struct ItemArray {
  Owner *data;
  unsigned size;
  void FUN_0098C1B0(unsigned);
};
struct GFxTextAllocator {
  Data *CreateItem();
};
GFxTextAllocator *__fastcall FUN_00989E90(void *);
struct TextObject {
  char pad0[0x10];
  FormatTable *table;
  ItemArray items;
  int unk1C;
  GFxTextParagraphFormat *format;
  FormatOwner *FUN_0098C3D0(GFxTextParagraphFormat *);
};
unsigned short *ScaleformUnknown::FUN_00984FC0(unsigned index) {
  if (unk0 && index < unk4)
    return (unsigned short *)unk0 + index;
  return 0;
}
int ScaleformUnknown::FUN_009850D0() {
  if (unk4 > 0) {
    if (*FUN_00984FC0(unk4 - 1) == 0)
      return 1;
  }
  return 0;
}
int ScaleformUnknown::FUN_00985120() {
  unsigned value = unk4;
  if (value > 0 && FUN_009850D0())
    --value;
  return value;
}

__declspec(noinline) Owner &Owner::FUN_0098B8D0(Owner &other) {
  Data *p = unk0;
  if (p != other.unk0 && p) {
    p->unk10.FUN_00986B80(0);
    if (p->unk10.unk0)
      GMemory::Free(p->unk10.unk0);
    Callback *cb = p->unkC;
    if (cb)
      cb->unk8->unk4(cb, 0);
    GMemory::Free(p);
  }
  unk0 = other.unk0;
  other.unk0 = 0;
  return *this;
}
// Appends a paragraph and initializes its format and starting position.
// FUNCTION: 0x0098C3D0
FormatOwner *TextObject::FUN_0098C3D0(GFxTextParagraphFormat *format) {
  TextObject *self = this;
  volatile int pos = 0;
  if (self->items.size > 0) {
    ScaleformUnknown *last =
        (ScaleformUnknown *)self->items.data[self->items.size - 1].unk0;
    pos = last->FUN_00985120() + last->unk1C;
  }
  Owner item;
  item.unk0 = FUN_00989E90(self)->CreateItem();
  unsigned size = self->items.size;
  ItemArray *array = &self->items;
  size += 1;
  array->FUN_0098C1B0(size);
  array->data[size - 1].FUN_0098B8D0(item);
  item.Release();
  FormatOwner *result = (FormatOwner *)array->data[self->items.size - 1].unk0;
  if (!format)
    format = self->format;
  result->FUN_0098BC90(self->table, format);
  result->unk1C = pos;
  return result;
}
