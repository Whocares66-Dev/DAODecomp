struct FeslStream {
    virtual int vfn0();
    virtual int Read(void* buf, int a, int b);
};

struct FeslHolder {
    int unk0;
    FeslStream* stream;
    int FUN_00436AC0(void* buf);
};

// FUNCTION: 0x00436AC0
int FeslHolder::FUN_00436AC0(void* buf)
{
    return stream->Read(buf, 0, 4);
}
