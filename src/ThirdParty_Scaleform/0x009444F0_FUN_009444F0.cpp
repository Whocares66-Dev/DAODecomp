// Interpolates between three pairs of coordinates.
// FUNCTION: 0x009444F0
void FUN_009444F0(float x0, float y0, float x1, float y1, float x2, float y2, float t, float* x, float* y)
{
    float a = t * (x1 - x0) + x0;
    float b = y0 + t * (y1 - y0);
    float c = (x2 - x1) * t + x1;
    *x = a + t * (c - a);
    float d = (y2 - y1) * t + y1;
    *y = b + (d - b) * t;
}
