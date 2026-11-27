extern unsigned char nmstrtPages[];
extern unsigned int DAT_00B2BE70[];

// FUNCTION: 0x00858F20
int __cdecl utf8_isNmstrt3(void *enc, const char *p) {
  const unsigned char *bytes = (const unsigned char *)p;
  return DAT_00B2BE70[(
             ((bytes[2] >> 5 & 1) +
              (((bytes[1] & 3) +
                nmstrtPages[((bytes[1] >> 2) & 0xf) + (bytes[0] & 0xf) * 0x10] *
                    4) *
               2)))] &
         (1 << (bytes[2] & 0x1f));
}
