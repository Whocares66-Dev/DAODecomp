class FeslStorage {
public:
    char* first;
    char* last;
    int unk08;
    int unk0C;
    FeslStorage* FUN_0042A250(char*, char*);
};
struct FeslEntry { FeslStorage first, second; };
// Copies pairs of storage ranges into the destination.
// FUNCTION: 0x00438BD0
FeslEntry* FUN_00438BD0(FeslEntry* first, FeslEntry* last, FeslEntry* dest)
{
    if (first != last) {
    FeslStorage* dst2 = &dest->second;
    FeslStorage* src2 = &first->second;
    do {
        if (&first->first != &dest->first)
            dest->first.FUN_0042A250(first->first.first, (src2 - 1)->last);
        if (src2 != dst2)
            dst2->FUN_0042A250(src2->first, src2->last);
        ++first;
        ++dest;
        dst2 += 2;
        src2 += 2;
    } while (first != last);
    }
    return dest;
}



