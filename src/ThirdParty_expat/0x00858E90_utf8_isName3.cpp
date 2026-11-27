extern unsigned char namePages[];
extern unsigned int DAT_00B2BE70[];

// FUNCTION: 0x00858E90
int __cdecl utf8_isName3(void *enc, const char *p) {
  return DAT_00B2BE70[(
             ((unsigned char)p[2] >> 5 & 1) +
             (((unsigned char)p[1] & 3) +
              (unsigned int)namePages[((unsigned char)p[1] >> 2 & 0xf) +
                                      ((unsigned char)*p & 0xf) * 0x10] *
                  4) *
                 2)] &
         (1 << ((unsigned char)p[2] & 0x1f));
}
