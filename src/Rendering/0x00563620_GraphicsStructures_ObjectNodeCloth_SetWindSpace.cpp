// Candidate for 0x00563620 GraphicsStructures::ObjectNodeCloth::SetWindSpace. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {

class ObjectNodeCloth {
public:
    void SetWindSpace(int space);
private:
    int pad0[0x494 / 4];
    unsigned int windSpace;
};

}

// FUNCTION: 0x00563620
void GraphicsStructures::ObjectNodeCloth::SetWindSpace(int space)
{
    windSpace = space;
}
