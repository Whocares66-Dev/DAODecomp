struct Temp28 { int v[7]; void FUN_00946330(void* a, int* b); };
struct Result24 { void* p[6]; unsigned char unk18; volatile unsigned char unk19; short pad; void FUN_00947A50(int flag); };
unsigned int* __fastcall FUN_0094CA60(unsigned int* p);
namespace GMemory { void __stdcall Free(void* ptr); }
struct Frame { Temp28 local; Result24 result; };
struct Obj { int pad[12]; };
// Initializes temporary state, processes two fields, and releases the result buffer.
// FUNCTION: 0x009DBC30
void __fastcall FUN_009DBC30(Obj* self) {
    Frame frame;
    FUN_0094CA60((unsigned int*)&frame.local);
    frame.result.unk19 = 1;
    frame.local.FUN_00946330((char*)self + 0x30, (int*)((char*)self + 0x3c));
    frame.result.FUN_00947A50(0);
    if (frame.result.p[0]) GMemory::Free(frame.result.p[0]);
}






