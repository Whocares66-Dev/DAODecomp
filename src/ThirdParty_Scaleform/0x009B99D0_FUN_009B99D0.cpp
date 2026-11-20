#include <intrin.h>
struct Record {
    unsigned char type;
    unsigned char pad[3];
    unsigned value;
    void FUN_00983360();
};
// FUNCTION: 0x009B99D0
void FUN_009B99D0(Record** holder)
{
    Record* record = holder[1];
    if (record->type >= 5)
        record->FUN_00983360();
    record->value = 0;
    _ReadWriteBarrier();
    record->type = 4;
}
