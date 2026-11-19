// Candidate for 0x0053BA00 Physics::DebugLineBatch::FillVertexElements.

namespace Physics {
class DebugLineBatch {
public:
    static void __stdcall FillVertexElements(void* out);
};
}

// FUNCTION: 0x0053BA00
void __stdcall Physics::DebugLineBatch::FillVertexElements(void* out)
{
    int* p = (int*)out;
    p[0] = 0;
    p[1] = 0;
    p[2] = 2;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0xc;
    p[8] = 4;
    p[9] = 10;
    p[10] = 0;
    p[11] = 0;
    p[12] = -1;
}
