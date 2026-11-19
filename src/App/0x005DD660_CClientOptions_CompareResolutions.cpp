class CClientOptions {
public:
    static bool __cdecl CompareResolutions(void* a, void* b);
};

// FUNCTION: 0x005DD660
bool __cdecl CClientOptions::CompareResolutions(void* a, void* b)
{
    int* ra = (int*)a;
    int* rb = (int*)b;
    int countA = ra[0];
    bool result = false;
    if (countA != 0) {
        int countB = rb[0];
        if (countB != 0) {
            int ratioA = (ra[1] << 4) / countA;
            int ratioB = (rb[1] << 4) / countB;
            if (ratioB < ratioA) {
                result = false;
            } else if (ratioB > ratioA) {
                result = true;
            } else {
                result = countA >= countB;
            }
        }
    }
    return !result;
}
