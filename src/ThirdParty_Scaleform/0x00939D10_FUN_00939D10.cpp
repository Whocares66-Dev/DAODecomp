class GASObject {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual int vf34(int a);
};
class GASSuperObject {
    char pad0[0x20];
    GASObject* unk20;
public:
    int vfunction14(int a);
};
// Forwards an argument through the object at +0x20 and its interface at +0x10.
// FUNCTION: 0x00939D10
int GASSuperObject::vfunction14(int a) {
    return ((GASObject*)((char*)unk20 + 0x10))->vf34(a);
}


