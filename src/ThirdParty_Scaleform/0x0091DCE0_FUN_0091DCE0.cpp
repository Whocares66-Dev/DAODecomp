struct RefData { int pad[16]; void FUN_0090F6E0(char* p); };
bool __cdecl FUN_0090C600(RefData* self);
void __fastcall FUN_0090FC30(RefData** self);
struct Holder { int pad[8]; char* p; };
struct Arg { int pad[7]; Holder* h; };
struct Outer { int pad[16]; RefData ref; void FUN_0091DCE0(Arg* arg); };
// FUNCTION: 0x0091DCE0
void Outer::FUN_0091DCE0(Arg* arg) {
    ref.FUN_0090F6E0(arg->h->p + 0xc);
    if (!FUN_0090C600(&ref)) FUN_0090FC30((RefData**)&ref);
}
