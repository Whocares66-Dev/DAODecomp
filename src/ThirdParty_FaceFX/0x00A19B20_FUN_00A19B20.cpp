// Counts non-zero fields among four ints of each of 512 records (stride 0x30) starting at this+0x24.
// Stand-in class: the record table at +0x24 is 0x200 entries of 0x30 bytes.

class FaceFXRecordTable {
public:
    int CountNonZero() const;
};

// FUNCTION: 0x00A19B20
int FaceFXRecordTable::CountNonZero() const
{
    int count = 0;
    const int* p = (const int*)((const char*)this + 0x24);
    int n = 0x200;
    do {
        if (p[-3] != 0) count++;
        if (p[0] != 0) count++;
        if (p[3] != 0) count++;
        if (p[6] != 0) count++;
        p += 0xc;
        n--;
    } while (n != 0);
    return count;
}
