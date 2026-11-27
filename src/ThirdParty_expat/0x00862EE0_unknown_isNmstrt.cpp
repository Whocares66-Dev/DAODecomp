struct UnknownEncoding {
  char pad[0x170];
  int (*convert)(void *userData, const char *p);
  void *userData;
};

extern const unsigned char nmstrtPages[];
extern const unsigned int namingBitmap[];

// expat: isNmstrt for an unknown (user-converted) encoding.
// FUNCTION: 0x00862EE0
int unknown_isNmstrt(const UnknownEncoding *enc, const char *p) {
  int c = enc->convert(enc->userData, p);
  return (c & 0xffff0000)
             ? 0
             : (namingBitmap[(nmstrtPages[c >> 8] << 3) + ((c & 0xff) >> 5)] &
                (1u << (c & 0x1f)));
}
