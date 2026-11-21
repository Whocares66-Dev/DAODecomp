namespace DirtySDK {
__forceinline unsigned char* Content(unsigned char* p) {
 if (p && *p == '<') {
  unsigned char c = *p;
  do {
   if (c == '>') {
    if (*p) {
     if (p[-1] == '/') p = 0;
     else ++p;
    }
    break;
   }
   c = *++p;
  } while (c);
 } else p = 0;
 return p;
}
// FUNCTION: 0x004500A0
int XmlContentGetInteger(unsigned char* p, int fallback) {
 int sign = 1;
 p = Content(p);
 if (!p) return fallback;
 while (*p && *p <= ' ') ++p;
 if (*p == '+') ++p;
 if (*p == '-') { sign = -1; ++p; }
 int value = 0;
 while (*p >= '0' && *p <= '9') { value = value * 10 + (*p & 15); ++p; }
 return value * sign;
}
}
