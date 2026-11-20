class GFxMovieRoot {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vfunction21(void*);
    char pad04[0x34];
    int unk38;
    char pad3C[0x44];
    int unk80;
    void FUN_0094D640(int value);
};
// Stores a value and passes the field at offset 0x38 to a virtual method.
// FUNCTION: 0x0094D640
void GFxMovieRoot::FUN_0094D640(int value) {
    unk80 = value;
    vfunction21(&unk38);
}
