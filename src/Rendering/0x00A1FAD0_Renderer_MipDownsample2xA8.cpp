namespace Renderer {
// FUNCTION: 0x00A1FAD0
void __cdecl MipDownsample2xA8(int* width, int* height, unsigned char* pixels)
{
    int w = *width >> 1;
    int h = *height >> 1;
    if (w < 1) w = 1;
    if (h < 1) h = 1;
    if (w * 2 == *width && h * 2 == *height) {
        int y = 0;
        if (y < h) {
            unsigned char* row = pixels;
            unsigned char* dst = pixels;
            do {
                unsigned char* src = pixels + (y << 1) * *width;
                for (int x = 0; x < w; x++) {
                    *dst++ = (unsigned char)((src[*width + 1] + src[1] + src[*width] + src[0]) >> 2);
                    src += 2;
                }
                y++;
                row += w;
                dst = row;
            } while (y < h);
        }
    }
    *width = w;
    *height = h;
}
}
