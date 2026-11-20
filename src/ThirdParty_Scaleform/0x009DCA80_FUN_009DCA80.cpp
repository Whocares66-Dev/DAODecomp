
// Adjusts image bytes around a midpoint using a scale.
// FUNCTION: 0x009DCA80
void __stdcall FUN_009DCA80(int* image, int x, int y, unsigned width, unsigned height, float scale, int midpoint)
{
    if (scale != 1.0f) {
        for (unsigned row = 0; row < height; ++row) {
            unsigned char* p = (unsigned char*)((row + y) * image[7] + x);
            __assume((unsigned)p <= 0xffffffffU);
            p += image[8];
            for (unsigned col = 0; col < width; ++col) {
                int value = (int)((*p - midpoint) * scale + 0.5) + midpoint;
                if (value < 0) value = 0;
                else if (value > 255) value = 255;
                *p++ = (unsigned char)value;
            }
        }
    }
}



