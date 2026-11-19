// Candidate for 0x004D2600 CpuFeatures::CpuFeatures. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CpuFeatures {
public:
    CpuFeatures();
    void Detect();
    bool hasSSE;
    bool hasSSE2;
};

// FUNCTION: 0x004D2600
CpuFeatures::CpuFeatures()
{
    Detect();
}
