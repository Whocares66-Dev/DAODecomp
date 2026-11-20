// Seek on a FILE*-backed file: SEEK_SET with the current position is a no-op.
extern "C" int __cdecl fseek(void* f, long off, int whence);

struct GFILEFile {
    virtual int vf0();
    virtual int vf1();
    virtual int vf2();
    virtual int vf3();
    virtual int Tell();
    virtual int vf5();
    virtual int vf6();
    virtual int vf7();
    virtual int vf8();
    virtual int vf9();
    virtual int vf10();
    virtual int vf11();
    virtual int vf12();
    virtual int vf13();
    virtual int vf14();
    virtual int Seek(int offset, int origin);
    int unk04, unk08, unk0C, unk10, unk14;
    void* fp;
};

// FUNCTION: 0x0041C830
int GFILEFile::Seek(int offset, int origin)
{
    int whence = 0;
    switch (origin) {
    case 1: whence = 1; break;
    case 2: whence = 2; break;
    case 0:
        whence = 0;
    default:
        if (offset == Tell())
            return Tell();
        break;
    }
    if (fseek(fp, offset, whence) != 0)
        return -1;
    return Tell();
}
