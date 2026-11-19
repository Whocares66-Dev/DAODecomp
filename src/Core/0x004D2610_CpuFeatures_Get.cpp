class CpuFeatures {
public:
    CpuFeatures() throw();
    ~CpuFeatures() throw() {}
    void Detect();
    bool DetectSSE();
    bool DetectSSE2();
    bool hasSSE;
    bool hasSSE2;
    static void* Get();
};

// FUNCTION: 0x004D2610
void* CpuFeatures::Get()
{
    static CpuFeatures s_instance;
    return &s_instance;
}
