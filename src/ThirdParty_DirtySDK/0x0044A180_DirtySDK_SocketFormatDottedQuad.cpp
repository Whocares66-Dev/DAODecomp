#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
namespace DirtySDK {
template<bool last> __forceinline void format(char*& p, int n) {
 if (n > 99) {
  *p++ = (char)(n / 100 + '0');
  n %= 100;
  *p++ = (char)(n / 10 + '0');
  n %= 10;
 }
 if (n > 9) {
  *p++ = (char)(n / 10 + '0');
  n %= 10;
 }
 *p = (char)(n + '0');
 if(last) _ReadWriteBarrier();
 ++p;

}
// FUNCTION: 0x0044A180
char* SocketFormatDottedQuad(const unsigned char* addr, char* buf, int len) {
 char* p = buf;
 if (len <= 0) return 0;
 if (len < 16) { *buf = 0; return 0; }
 format<false>(p, addr[4]); *p++ = '.';
 format<false>(p, addr[5]); *p++ = '.';
 format<false>(p, addr[6]); *p++ = '.';
 format<true>(p, addr[7]); __assume(p != 0); *p = 0;
 return buf;
}
}

