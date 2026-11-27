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
struct ScaleformUnknown {
  unsigned short *data;
  unsigned count;
  int unk8;
  Callback *unkC;
  Array unk10;
  int unk14, unk18, unk1C;
  unsigned short *FUN_00984FC0(unsigned);
  int FUN_009850D0();
  int FUN_00985120();
};
struct Owner {
  ScaleformUnknown *unk0;
  Owner &FUN_0098B8D0(Owner &);
};
struct List {
  Owner *unk0;
  unsigned unk4;
  void FUN_0098C1B0(unsigned);
};
struct GFxAllocOwner {
  ScaleformUnknown *FUN_0098B930(ScaleformUnknown *);
};
GFxAllocOwner *__fastcall FUN_00989E90(void *);
unsigned short *ScaleformUnknown::FUN_00984FC0(unsigned index) {
  if (data != 0 && index < count)
    return data + index;
  return 0;
}
int ScaleformUnknown::FUN_009850D0() {
  if (count > 0) {
    if (*FUN_00984FC0(count - 1) == 0)
      return 1;
  }
  return 0;
}
int ScaleformUnknown::FUN_00985120() {
  unsigned value = count;
  if (value > 0 && FUN_009850D0())
    --value;
  return value;
}
// Appends allocated data and sets its cumulative offset.
// FUNCTION: 0x0098C4A0
void __fastcall FUN_0098C4A0(void *object, void *, ScaleformUnknown *arg) {
  int offset = 0;
  if (((List *)((char *)object + 0x14))->unk4 > 0) {
    ScaleformUnknown *last =
        ((List *)((char *)object + 0x14))
            ->unk0[((List *)((char *)object + 0x14))->unk4 - 1]
            .unk0;
    offset = last->FUN_00985120();
    offset += last->unk1C;
  }
  arg = FUN_00989E90(object)->FUN_0098B930(arg);
  List *list = (List *)((char *)object + 0x14);
  unsigned count = list->unk4 + 1;
  list->FUN_0098C1B0(count);
  list->unk0[count - 1].FUN_0098B8D0(*(Owner *)&arg);
  if (arg) {
    Array *arr = &arg->unk10;
    arr->FUN_00986B80(0);
    void *p = arr->unk0;
    if (p)
      GMemory::Free(p);
    ScaleformUnknown *p2 = (ScaleformUnknown *volatile &)arg;
    Callback *cb = p2->unkC;
    if (cb)
      cb->unk8->unk4(cb, 0);
    GMemory::Free(p2);
  }
  ((List *)((char *)object + 0x14))
      ->unk0[((List *)((char *)object + 0x14))->unk4 - 1]
      .unk0->unk1C = offset;
}
