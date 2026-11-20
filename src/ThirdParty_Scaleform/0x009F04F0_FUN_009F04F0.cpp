// Candidate for 0x009F04F0 FUN_009F04F0.
struct FUN_009F04F0_Class {
    int type;
    void FUN_009ed010(float* a, float* b, float* c, float* d, float* e);
    void FUN_009ee710(float* a, float* d, float* e);
    void FUN_009ef150(float* a, float* d, float* e, int t);
    void FUN_009f0020(float* a, float* d, float* e, int t);
    void FUN_009F04F0(float* p1, float* p2, float* p3, float* p4, float* p5);
};

// Runs the common pass, then dispatches on the type at +0.
// FUNCTION: 0x009F04F0
void FUN_009F04F0_Class::FUN_009F04F0(float* p1, float* p2, float* p3, float* p4, float* p5)
{
    FUN_009ed010(p1, p2, p3, p4, p5);
    switch (type) {
    case 0:
    case 1:
    case 2:
        FUN_009f0020(p1, p4, p5, type);
        return;
    case 3:
        FUN_009ee710(p1, p4, p5);
        return;
    case 4:
        FUN_009ef150(p1, p4, p5, 4);
    }
}
