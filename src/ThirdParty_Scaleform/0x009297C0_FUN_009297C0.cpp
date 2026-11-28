#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
template <class T> class GRefCountBase
{
  public:
    virtual ~GRefCountBase() throw();
    int pad[3];
};
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface
{
  public:
    int pad2[6];
    GASObject(int) throw();
    void vfunction16(int, int);
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual bool vf13(GASEnvironment *, char *, GASValue *);
    virtual void vf15();
};
class GASTextFieldObject : public GASObject
{
  public:
    volatile int unk30;
    int unk34;
    volatile int unk38;
    GASTextFieldObject(int, int) throw();
    virtual ~GASTextFieldObject();
};
// Initializes a text field object and its associated object state.
// FUNCTION: 0x009297C0
GASTextFieldObject::GASTextFieldObject(int a, int b) throw() : GASObject(0)
{
    unk30 = 0;
    unk34 = 0;
    unk38 = 0;
    ((GASObject *)((char *)this + 16))->GASObject::vfunction16(a, b);
}
