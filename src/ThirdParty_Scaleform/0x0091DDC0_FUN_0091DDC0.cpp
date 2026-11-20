void __cdecl FUN_0090C580(int, int);
struct Callback {
    virtual void unk00();
    virtual void invoke(int, int);
};
struct Data { int pad[5]; Callback* unk14; };
// Dispatches to the callback if present, otherwise calls the fallback.
// FUNCTION: 0x0091DDC0
void __fastcall FUN_0091DDC0(Data** object, void*, int a, int b) {
    Callback* p = object[4]->unk14;
    if (!p) FUN_0090C580(a, b);
    else p->invoke(a, b);
}
