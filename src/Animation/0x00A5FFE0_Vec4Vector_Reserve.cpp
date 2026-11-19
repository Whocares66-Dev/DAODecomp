// Candidate for 0x00A5FFE0 Vec4Vector::Reserve.

class Vec4Vector {
public:
    int unk0;
    int begin;
    int end;
    void FUN_00A5F690(unsigned int n);
    void Reserve(unsigned int n);
};

// FUNCTION: 0x00A5FFE0
void Vec4Vector::Reserve(unsigned int n)
{
    int cap;
    if (begin == 0) {
        cap = 0;
    } else {
        cap = (end - begin) >> 4;
    }
    if (n > (unsigned int)cap) {
        FUN_00A5F690(n);
    }
}
