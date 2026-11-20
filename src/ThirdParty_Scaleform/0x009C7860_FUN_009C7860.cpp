class GASObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual int FUN_009C7860(char* p, int value);
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual int vf34(char* p, int value);
};
// FUNCTION: 0x009C7860
int GASObject::FUN_009C7860(char* p, int value)
{
    return vf34(p + 0x78, value);
}

