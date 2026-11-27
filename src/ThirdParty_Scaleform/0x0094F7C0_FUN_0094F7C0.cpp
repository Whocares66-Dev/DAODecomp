struct RCPtr {
  int *p;
  void Assign(const RCPtr &other);
};

struct ScaleformObject {
  int unk0[9];
  RCPtr unk24;
  int unk28;
  volatile int state2C;
  unsigned char unk30;
  bool FUN_0094F7C0(RCPtr *source, int *outValue, unsigned char *outByte);
};

// FUNCTION: 0x0094F7C0
bool ScaleformObject::FUN_0094F7C0(RCPtr *source, int *outValue,
                                   unsigned char *outByte) {
  int state = state2C;
  if (state != 1)
    return false;
  source->Assign(unk24);
  *outValue = unk28;
  *outByte = unk30;
  return true;
}
