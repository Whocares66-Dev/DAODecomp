// Computes a reciprocal after adjusting two components when the denominator is zero.
// FUNCTION: 0x009CE380
void __fastcall FUN_009CE380(float* p)
{
    float square = p[0] * p[0];
    p[3] = square;
    float denom = square - ((float)(p[1] * p[1]) + (float)(p[2] * p[2]));
    if (denom == 0.0f) {
        if (p[1] != 0.0f) {
            if (p[1] < 0.0f) p[1] += 1.0f;
            else p[1] -= 1.0f;
        }
        if (p[2] != 0.0f) {
            if (p[2] < 0.0f) p[2] += 1.0f;
            else p[2] -= 1.0f;
        }
        denom = square - ((float)(p[1] * p[1]) + (float)(p[2] * p[2]));
    }
    p[4] = p[0] / denom;
}

