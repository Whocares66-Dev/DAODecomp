struct FeslRecord { int data[23]; };
struct FeslArray {
    FeslRecord* first; FeslRecord* last; FeslRecord* end;
    FeslRecord* FUN_0042A2D0(unsigned);
    void FUN_0042E7F0(FeslRecord*, FeslRecord*);
    void FUN_004215A0(FeslRecord*, int);
    void FUN_0042ED70(unsigned);
};
FeslRecord** __cdecl FUN_00425BC0(FeslRecord**, FeslRecord*, FeslRecord*, FeslRecord*, unsigned);
// Reserves space for a range of 92-byte records.
// FUNCTION: 0x0042ED70
void FeslArray::FUN_0042ED70(unsigned count)
{
    FeslRecord* oldFirst = first;
    if (count > (unsigned)(end - oldFirst)) {
        FeslRecord* oldLast = last;
        unsigned capacity = count;
        FeslRecord* dest = FUN_0042A2D0(count);
        FUN_00425BC0((FeslRecord**)&count, oldFirst, oldLast, dest, count);
        FUN_0042E7F0(first, last);
        FUN_004215A0(first, end - first);
        int size = last - first;
        first = dest;
        last = dest + size;
        end = dest + capacity;
    }
}

