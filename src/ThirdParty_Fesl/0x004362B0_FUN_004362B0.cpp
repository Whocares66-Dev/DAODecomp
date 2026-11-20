// Stand-in for the object's +0x48 sub-object; its method accepts one stack argument.
class FeslSubObject {
public:
    void FUN_00440390(int p);
};

class FeslObject {
public:
    int pad0[18];
    FeslSubObject sub;
    void FUN_004362B0(int p);
};

// FUNCTION: 0x004362B0
void FeslObject::FUN_004362B0(int p)
{
    if (p != 0)
        sub.FUN_00440390(p);
}
