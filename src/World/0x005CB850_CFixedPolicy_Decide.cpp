// Candidate for 0x005CB850 CFixedPolicy::Decide. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CFixedPolicy {
public:
    void Decide(void* layout, void* viewer, void* chunk, int* outState);
private:
    int pad0[2];
    int unk8;
};

// FUNCTION: 0x005CB850
void CFixedPolicy::Decide(void* layout, void* viewer, void* chunk, int* outState)
{
    *outState = unk8;
}
