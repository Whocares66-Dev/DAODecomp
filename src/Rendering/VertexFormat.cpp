namespace GraphicsStructures {

// FUNCTION: 0x00A284E0
float *__cdecl ConvertFloat16ToFloat32(float *destination,
                                       unsigned short *source,
                                       unsigned int count) {
  unsigned int *d = reinterpret_cast<unsigned int *>(destination);
  unsigned int i;
  for (i = 0; i < count; ++i) {
    d[i] = 0;
    unsigned int sign = (source[i] & 0xffff8000u) << 16;
    d[i] = sign;
    unsigned int exponent = (((source[i] >> 10) & 0x1fu) + 112u) << 23;
    unsigned int mantissa = (source[i] & 0x3ffu) << 13;
    d[i] |= exponent;
    d[i] |= mantissa;
  }
  return destination;
}

} // namespace GraphicsStructures
