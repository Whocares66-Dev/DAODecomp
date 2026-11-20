typedef void (__thiscall *Callback)(void*, void*, void*, int, int, int, int);

// Dispatches an indexed callback with the two stored values and event code 9.
// FUNCTION: 0x009DC9D0
void __fastcall FUN_009DC9D0(void** self, void*, int index)
{
    void** slot = self + index * 5 + 15;
    ((Callback)(*(void***)*slot)[1])(*slot, self[0], self[1], 9, 0, 0, 0);
}
