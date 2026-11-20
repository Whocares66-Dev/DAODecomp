// Computes a count from the object's offsets and block count.
// FUNCTION: 0x00922FA0
int __fastcall FUN_00922FA0(int* p) {
    unsigned count = (unsigned)p[7] - 1;
    return ((p[2] - p[3]) >> 4) + (count << 5);
}
