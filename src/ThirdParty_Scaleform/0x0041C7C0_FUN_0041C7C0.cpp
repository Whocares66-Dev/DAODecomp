int FUN_0041C590();
class GFILEFile {
public:
 virtual void v0();
 virtual void v1();
 virtual void v2();
 virtual void v3();
 virtual void v4();
 virtual __int64 vfunction6();
 virtual void v6();
 virtual __int64 LGetLength();
 int pad[7];
 int unk20;
 int FUN_0041C7C0();
};
// Returns the remaining length, or records an error if either position is invalid.
// FUNCTION: 0x0041C7C0
int GFILEFile::FUN_0041C7C0() {
 __int64 pos = vfunction6();
 __int64 len = LGetLength();
 if (pos != -1 && len != -1) {
  unk20 = 0;
  return (int)len - (int)pos;
 }
 unk20 = FUN_0041C590();
 return 0;
}
