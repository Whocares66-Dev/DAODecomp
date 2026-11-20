struct Inner { void FUN_0041CEC0(int* p, int n); };
struct Entry { int* data; int unk4; int* end; Inner inner; };
// FUNCTION: 0x00438650
void __stdcall FUN_00438650(Entry* first, Entry* last)
{
    for (; first < last; first = (Entry*)((char*)first + 16)) {
        int* p = first->data;
        int n = (int)first->end - (int)p;
        if (n > 1 && p != 0)
            first->inner.FUN_0041CEC0(p, n);
    }
}
