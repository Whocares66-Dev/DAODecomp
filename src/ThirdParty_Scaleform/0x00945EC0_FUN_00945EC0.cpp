// Splits a quadratic curve at the given interpolation parameter.
// FUNCTION: 0x00945EC0
void FUN_00945EC0(float x0, float y0, float x1, float y1, float x2, float y2, float t, float* a, float* b)
{
    float y1copy = y1;
    float ax = x0 + t * (x1 - x0);
    float ay = y0 + t * (y1copy - y0);
    x1 = (x2 - x1) * t + x1;
    y1copy = (y2 - y1copy) * t + y1copy;
    float bx = ax + t * (x1 - ax);
    float by = ay + (y1copy - ay) * t;
    a[0] = x0; a[1] = y0; a[2] = ax; a[3] = ay; a[4] = bx; a[5] = by;
    b[0] = bx; b[1] = by; b[2] = x1; b[3] = y1copy; b[4] = x2; b[5] = y2;
}
