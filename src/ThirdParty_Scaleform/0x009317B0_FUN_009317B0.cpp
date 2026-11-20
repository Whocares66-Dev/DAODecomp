struct FUN_00982C80 { unsigned char type; int unk04, unk08, unk0C; void* Run(int*); };
struct FUN_00983360 { void Run(); };
struct FUN_009317B0 {
 virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
 virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
 virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c();
 virtual void f30(int**, char*, void*, unsigned char*);
 void Run(int**, int*);
};
// Constructs a temporary and forwards it to a virtual method.
// FUNCTION: 0x009317B0
void FUN_009317B0::Run(int** a, int* b) {
 char* p = (char*)*a;
 struct { unsigned char pad0, pad1, pad2, tag; FUN_00982C80 temp; } local;

 local.tag = 3;
 p += 0x128;
 f30(a, p, local.temp.Run(b), &local.tag);
 if (local.temp.type >= 5) ((FUN_00983360*)&local.temp)->Run();
}





