struct FUN_009DF1C0_Class { void FUN_009DF1C0(void* values, unsigned hash); };
struct FUN_009E0210_Class { void FUN_009E0210(unsigned* param_1, unsigned param_2); };
struct Record { unsigned* first; unsigned second; };
// Computes a bytewise hash and forwards a two-word record.
// FUNCTION: 0x009E0210
void FUN_009E0210_Class::FUN_009E0210(unsigned* param_1, unsigned param_2) {
    Record record;
    record.first = param_1;
    record.second = param_2;
    unsigned hash = ((unsigned)*(signed char*)((char*)param_1 + 0xb) & 255u) ^
                    (unsigned)*(unsigned char*)((char*)param_1 + 9) * 2 ^
                    (unsigned)*(unsigned char*)((char*)param_1 + 10) ^
                    (unsigned)*(unsigned char*)((char*)param_1 + 8) ^
                    (unsigned)*(unsigned char*)((char*)param_1 + 7) ^
                    (unsigned)*(unsigned char*)((char*)param_1 + 6) ^
                    (unsigned)*(unsigned short*)((char*)param_1 + 4) ^
                    (param_1[0] >> 6) ^ param_1[0];
    ((FUN_009DF1C0_Class*)this)->FUN_009DF1C0(&record, hash);
}
