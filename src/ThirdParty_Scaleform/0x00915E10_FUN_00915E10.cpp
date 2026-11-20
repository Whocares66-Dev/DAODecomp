struct File {
 virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
 virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
 virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c();
 virtual void f30(); virtual void f34(); virtual int seek(int, int);
};
struct Buffer {
 int pad0[4]; File* unk10; char pad14; char unk15; char pad16[0x12];
 int unk28, unk2C, unk30;
 void FUN_00915E10(int);
};
// Seeks within the buffer or repositions the wrapped file.
// FUNCTION: 0x00915E10
void Buffer::FUN_00915E10(int pos) {
 int size = unk2C;
 unk15 = 0;
 if (size && pos >= unk30 - size && pos < unk30) {
  unk28 = size - unk30 + pos;
  return;
 }
 if (unk30 - size + unk28 != pos && unk10->seek(pos, 0) < 0) return;
 unk28 = 0; unk2C = 0; unk30 = pos;
}
