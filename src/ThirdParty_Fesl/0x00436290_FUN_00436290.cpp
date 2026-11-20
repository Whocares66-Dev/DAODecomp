// Candidate for 0x00436290 FUN_00436290. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

// Stand-in: the object's +8 sub-object, whose method FUN_00440390 takes one stack argument.
class FeslSubObject {
public:
    void FUN_00440390(int p);
};

// Stand-in object: its first 8 bytes are unknown; the sub-object sits at +8.
class FeslObject {
public:
    int pad0[2];
    FeslSubObject sub;
    void FUN_00436290(int p);
};

// FUNCTION: 0x00436290
void FeslObject::FUN_00436290(int p)
{
    if (p != 0)
        sub.FUN_00440390(p);
}
