extern unsigned char namePages[];
extern unsigned int DAT_00B2BE70[];

// FUNCTION: 0x00858E50
int __cdecl utf8_isName2(void *enc, const char *p) {
  return DAT_00B2BE70[(((unsigned char)p[1] >> 5 & 1) +
                       (((unsigned char)p[0] & 3) +
                        namePages[((unsigned char)p[0] >> 2) & 7] * 4) *
                           2)] &
         (1 << ((unsigned char)p[1] & 0x1f));
}
