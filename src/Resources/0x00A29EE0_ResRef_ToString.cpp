namespace ECBase {
class ECString {
public:
    void Assign(const char* s);
};
}

struct ResRefBlock32 {
    int w[8];
};

class ResRef {
public:
    int pad0[8];          // +0x00..+0x1F
    char name[0x20];      // +0x21
    void ToString(void* outString);
};

// FUNCTION: 0x00A29EE0
void ResRef::ToString(void* outString)
{
    char buf[0x21];
    *(ResRefBlock32*)buf = *(ResRefBlock32*)((char*)this + 0x21);
    buf[0x20] = 0;
    ((ECBase::ECString*)outString)->Assign(buf);
}
