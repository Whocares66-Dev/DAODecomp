class GFILEFile {
public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
 virtual __int64 v5();
 virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
 virtual __int64 v15(__int64, int);
 int FUN_0041C770(int);
};
// Returns the distance moved by a relative seek, or -1 on failure.
// FUNCTION: 0x0041C770
int GFILEFile::FUN_0041C770(int offset) {
 __int64 before = v5();
 __int64 after = v15(offset, 1);
 if (before != -1 && after != -1) return (int)after - (int)before;
 return -1;
}
