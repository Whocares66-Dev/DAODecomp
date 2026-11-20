class GFxLoader {
public:
    int unk4;
    virtual void vfunction0();
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3();
    virtual void vfunction4();
    virtual void vfunction5();
    virtual int vfunction6(unsigned int value);
};
unsigned char FUN_0090C340(unsigned int value, unsigned int* outValue);

// FUNCTION: 0x0090C440 GFxLoader::vfunction6
int GFxLoader::vfunction6(unsigned int value)
{
    if (unk4 != 0)
        return FUN_0090C340(value, &value);
    return 0;
}

