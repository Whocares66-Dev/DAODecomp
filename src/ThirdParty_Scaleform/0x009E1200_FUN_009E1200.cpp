// Bilinearly interpolates four RGB samples and writes an opaque RGBA pixel.
// FUNCTION: 0x009E1200
void FUN_009E1200(unsigned char* out, const unsigned char* a, const unsigned char* b,
                  const unsigned char* c, const unsigned char* d, int x, int y)
{
    int v[3] = {32768, 32768, 32768};
    int weight = (256 - x) * (256 - y);
    v[0] += a[0] * weight;
    v[1] += a[1] * weight;
    v[2] += a[2] * weight;
    weight = x * (256 - y);
    v[0] += b[0] * weight;
    v[1] += b[1] * weight;
    v[2] += b[2] * weight;
    weight = (256 - x) * y;
    v[0] += c[0] * weight;
    v[1] += c[1] * weight;
    v[2] += c[2] * weight;
    weight = x * y;
    v[0] += d[0] * weight;
    v[1] += d[1] * weight;
    v[2] += d[2] * weight;
    out[0] = static_cast<unsigned char>(v[0] >> 16);
    out[1] = static_cast<unsigned char>(v[1] >> 16);
    out[2] = static_cast<unsigned char>(v[2] >> 16);
    out[3] = 255;
}
