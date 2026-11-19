// Candidate for 0x00870870 D3DDriver::D3DBatch::SetFirstVertex.

class D3DDriver {
public:
    class D3DBatch {
    public:
        char pad0[0x60];
        unsigned firstVertex;   // +0x60

        void SetFirstVertex(unsigned v);
    };
};

// FUNCTION: 0x00870870
void D3DDriver::D3DBatch::SetFirstVertex(unsigned v)
{
    firstVertex = v;
}
