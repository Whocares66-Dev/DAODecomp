struct FxStream {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Read(void* buf, int bytes);
    virtual void Write(void* buf, int bytes);
};

struct FxArchive {
    FxStream* stream;
    int mode;
    int swapMode;
    char active;

    void FUN_00A0C790(void* buf, int count);
    void FUN_00A0C900(void* buf, int count);
};

// Reads or writes count 4-byte values, byte-swapping them when required.
// FUNCTION: 0x00A0C900
void FxArchive::FUN_00A0C900(void* buf, int count)
{
    if (active) {
        bool writing = (mode == 4 || mode == 2 || mode == 3);
        if (writing) {
            if (swapMode == 1) {
                FUN_00A0C790(buf, count);
            }
            stream->Write(buf, count * 4);
        } else {
            stream->Read(buf, count * 4);
        }
        if (swapMode == 1) {
            FUN_00A0C790(buf, count);
        }
    }
}
