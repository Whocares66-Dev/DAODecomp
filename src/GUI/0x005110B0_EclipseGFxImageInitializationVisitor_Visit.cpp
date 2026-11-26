struct Obj {
    virtual void S0();
    virtual void S1();
    virtual unsigned GetFlags();
    virtual void Apply(unsigned v);
    int pad[2];
    Obj* child;
};

struct GraphicsManager {
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3();
    virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7();
    virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11();
    virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15();
    virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19();
    virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23();
    virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27();
    virtual void S28(); virtual void S29(); virtual void S30(); virtual void S31();
    virtual void S32(); virtual void S33(); virtual void S34(); virtual void S35();
    virtual void S36(); virtual void S37(); virtual void S38(); virtual void S39();
    virtual void S40(); virtual void S41(); virtual void S42(); virtual void S43();
    virtual void S44(); virtual void S45(); virtual void S46(); virtual void S47();
    virtual void S48(); virtual void S49();
    virtual unsigned Slot50();
};

extern GraphicsManager* g_graphics;

class EclipseGFxImageInitializationVisitor {
public:
    void Visit(int unused, Obj* node, int c, int d);
};

// FUNCTION: 0x005110B0
void EclipseGFxImageInitializationVisitor::Visit(int unused, Obj* node, int c, int d)
{
    unsigned r = node->GetFlags();
    if ((r & 0xff00) == 0x100) {
        node = node->child;
        node->Apply(g_graphics->Slot50());
    }
}
