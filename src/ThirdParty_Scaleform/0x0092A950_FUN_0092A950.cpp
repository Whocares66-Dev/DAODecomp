// Candidate for 0x0092A950 FUN_0092A950. Check: python tools/daocheck.py <this file>
struct Object {
    int pad0[83];
    unsigned char state;
    unsigned char pad14d;
    unsigned char flags;
    void ChangeState(unsigned char value);
};

// FUNCTION: 0x0092A950
void Object::ChangeState(unsigned char value)
{
    flags |= 1;
    unsigned char temp = value;
    temp += temp;
    temp += temp;
    temp ^= state;
    temp &= 0x0c;
    state ^= temp;
}
