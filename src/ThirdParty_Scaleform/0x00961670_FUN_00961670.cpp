struct HashObject { unsigned FUN_00961670(unsigned mask); };
// FUNCTION: 0x00961670
unsigned HashObject::FUN_00961670(unsigned mask) {
    unsigned count = 4;
    unsigned result = 0x1505;
    do {
        result *= 0x1003f;
        --count;
        result += *((unsigned char*)this + count + 4);
    } while (count > 0);
    return result & mask;
}
