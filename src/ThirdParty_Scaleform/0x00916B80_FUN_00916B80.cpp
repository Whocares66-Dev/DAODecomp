class GZLibFile {
public:
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
 virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
 virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
 virtual void f12(); virtual void f13(); virtual int vfunction15(int, int);
 int pad[3]; int* unk10;
 int FUN_00916B80();
};
// Returns the difference between the end position and the saved position, restoring the position.
// FUNCTION: 0x00916B80
int GZLibFile::FUN_00916B80() {
 if (!unk10) return 0;
 if (unk10[0x48/4]) return 0;
 int pos = unk10[0x4c/4];
 int end = vfunction15(0, 2);
 vfunction15(pos, 0);
 return end - pos;
}

