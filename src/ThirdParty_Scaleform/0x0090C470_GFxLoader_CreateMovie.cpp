class GFxFileConstants {
public:
    int FUN_00915070(char* name, unsigned int flags);
};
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
    int CreateMovie(char* name, unsigned int flags);
};
// FUNCTION: 0x0090C470
int GFxLoader::CreateMovie(char* name, unsigned int flags) {
    if (name != 0 && *name != 0 && unk4 != 0)
        return ((GFxFileConstants*)unk4)->FUN_00915070(name, flags);
    return 0;
}
