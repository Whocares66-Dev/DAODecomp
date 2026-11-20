struct FeslRecord { int data[23]; };
// Copies a range of 92-byte records to the destination when it is non-null.
// FUNCTION: 0x00425BC0
FeslRecord** FUN_00425BC0(FeslRecord** out, FeslRecord* first, FeslRecord* last, FeslRecord* dest)
{
    *out = dest;
    if (first != last) {
        do {
            if (dest) *dest = *first;
            ++first;
            ++dest;
        } while (first != last);
        *out = dest;
    }
    return out;
}
