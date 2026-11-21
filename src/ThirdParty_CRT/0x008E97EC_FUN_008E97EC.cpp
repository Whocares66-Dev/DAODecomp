#pragma optimize("s", on)
#include <stdio.h>
#include <errno.h>
extern "C" void __cdecl _invalid_parameter(const wchar_t*, const wchar_t*, const wchar_t*, unsigned, unsigned);
extern "C" void __cdecl _lock_file(FILE*);
extern "C" void __cdecl _unlock_file(FILE*);
struct IOInfo { char pad[0x24]; unsigned char flags; char rest[0x1b]; };
extern IOInfo DAT_00C161A8;
extern IOInfo* DAT_00C4C980[];
// Reads a byte from a locked stream after checking its descriptor flags.
// FUNCTION: 0x008E97EC
int __cdecl fgetc(FILE* stream) {
 int result = 0;
 int valid = !!(stream != 0); if (!valid) { * _errno() = 22; _invalid_parameter(0,0,0,0,0); return -1; }
 _lock_file(stream);
 __try {
  if (!(stream->_flag & 0x40)) {
   if (((_fileno(stream) == -1 || _fileno(stream) == -2) ? &DAT_00C161A8 : &DAT_00C4C980[_fileno(stream) >> 5][_fileno(stream) & 31])->flags & 0x7f ||
       (((_fileno(stream) == -1 || _fileno(stream) == -2) ? &DAT_00C161A8 : &DAT_00C4C980[_fileno(stream) >> 5][_fileno(stream) & 31])->flags & 0x80)) {
    *_errno() = 22; _invalid_parameter(0,0,0,0,0); result = -1;
   }
  }
  if (result == 0) result = --stream->_cnt >= 0 ? (unsigned char)*stream->_ptr++ : _filbuf(stream);
 } __finally { _unlock_file(stream); }
 return result;
}

