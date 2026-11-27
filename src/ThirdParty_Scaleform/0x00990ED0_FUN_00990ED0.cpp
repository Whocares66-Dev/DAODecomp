class FUN_0098C2B0_Class {
public:
  void Process();
  void FUN_009907F0(unsigned short *, int, int *, unsigned char, char, int);
};
int __cdecl FUN_0091F8A0(unsigned short *);
class FUN_00990ED0_Class {
public:
  virtual void vf0();
  virtual void vf1(int);
  char pad4[12];
  FUN_0098C2B0_Class *unk10;
  char pad14[0x139];
  unsigned char unk14D : 2;
  unsigned char flag : 1;
  void FUN_00990ED0(unsigned short *, int, char, int *, int);
};
// Processes text and notifies the object of the change.
// FUNCTION: 0x00990ED0
void FUN_00990ED0_Class::FUN_00990ED0(unsigned short *text, int length, char a,
                                      int *b, int c) {
  unk10->Process();
  if (length == -1)
    length = FUN_0091F8A0(text);
  unk10->FUN_009907F0(text, length, b, flag, a, c);
  vf1(0x106);
}
