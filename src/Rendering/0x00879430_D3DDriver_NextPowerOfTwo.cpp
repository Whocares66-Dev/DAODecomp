// Candidate for 0x00879430 D3DDriver::NextPowerOfTwo.

#include <math.h>

class D3DDriver {
public:
    static int NextPowerOfTwo(int n);
};

// FUNCTION: 0x00879430
int D3DDriver::NextPowerOfTwo(int n)
{
    float a = (float)log((double)n);
    a = a / (float)log(2.0);
    float c = (float)ceil((double)a);
    float r = (float)pow(2.0, (double)c);
    return (int)r;
}
