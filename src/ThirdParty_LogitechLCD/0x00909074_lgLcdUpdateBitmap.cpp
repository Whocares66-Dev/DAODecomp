#pragma optimize("s", on)
struct LcdFunctions {
  int unk0[13];
  unsigned long(__stdcall *updateBitmap)(int, const void *, unsigned long);
};
extern int DAT_00C3FAD4;
extern LcdFunctions *DAT_00C4DAE4;

// FUNCTION: 0x00909074
unsigned long __stdcall lgLcdUpdateBitmap(int device, const void *bitmap,
                                          unsigned long priority) {
  if (!DAT_00C3FAD4)
    return 0x426;
  LcdFunctions *p = DAT_00C4DAE4;
  return p->updateBitmap(device, bitmap, priority);
}
