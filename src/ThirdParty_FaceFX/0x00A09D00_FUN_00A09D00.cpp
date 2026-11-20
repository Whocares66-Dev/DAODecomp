struct Elem { int a, b, c; ~Elem(); };
class FxArrOwner {
public:
    int pad0[4];
    Elem elements[4096];
    ~FxArrOwner();
};
void FUN_00A09850();
// Destroys the 4096-element array after calling FUN_00A09850.
// FUNCTION: 0x00A09D00
FxArrOwner::~FxArrOwner() { FUN_00A09850(); }


