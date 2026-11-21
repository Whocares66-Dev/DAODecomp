// Bilinearly interpolates one RGBA pixel using eight fractional bits per coordinate.
// FUNCTION: 0x009E1020
void FUN_009E1020(unsigned char* out,
                  const unsigned char* topLeft, const unsigned char* topRight,
                  const unsigned char* bottomLeft, const unsigned char* bottomRight,
                  int x, int y)
{
    const int roundingBias = 1 << 15;
    int rgb[4] = {roundingBias, roundingBias, roundingBias, roundingBias};

    int weight = (256 - x) * (256 - y);
    rgb[0] += weight * topLeft[0];
    rgb[1] += weight * topLeft[1];
    rgb[2] += weight * topLeft[2];
    rgb[3] += weight * topLeft[3];

    weight = x * (256 - y);
    rgb[0] += weight * topRight[0];
    rgb[1] += weight * topRight[1];
    rgb[2] += weight * topRight[2];
    rgb[3] += weight * topRight[3];

    weight = (256 - x) * y;
    rgb[0] += weight * bottomLeft[0];
    rgb[1] += weight * bottomLeft[1];
    rgb[2] += weight * bottomLeft[2];
    rgb[3] += weight * bottomLeft[3];

    weight = x * y;
    rgb[0] += weight * bottomRight[0];
    rgb[1] += weight * bottomRight[1];
    rgb[2] += weight * bottomRight[2];
    rgb[3] += weight * bottomRight[3];

    out[0] = static_cast<unsigned char>(rgb[0] >> 16);
    out[1] = static_cast<unsigned char>(rgb[1] >> 16);
    out[2] = static_cast<unsigned char>(rgb[2] >> 16);
    out[3] = static_cast<unsigned char>(rgb[3] >> 16);
}
