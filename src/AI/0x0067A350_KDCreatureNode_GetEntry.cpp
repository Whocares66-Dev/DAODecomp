// Candidate for 0x0067A350 KDCreatureNode::GetEntry. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class KDCreatureNode {
public:
    int unk0;
    unsigned int unk4;
    unsigned int unk8;
    void GetEntry(unsigned int* out);
};

// FUNCTION: 0x0067A350
void KDCreatureNode::GetEntry(unsigned int* out)
{
    *out = unk4;
    out[1] = unk8;
}
