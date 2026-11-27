#pragma optimize("s", on)
extern int DAT_00C3FAD4;
struct LcdFunctions {
  int unused[12];
  unsigned long(__stdcall *readSoftButtons)(int, unsigned long *);
};
extern LcdFunctions *DAT_00C4DAE4;

// FUNCTION: 0x0090905B
unsigned long __stdcall lgLcdReadSoftButtons(int device,
                                             unsigned long *buttons) {
  if (!DAT_00C3FAD4)
    return 0x426;
  LcdFunctions *table = DAT_00C4DAE4;
  return table->readSoftButtons(device, buttons);
}
