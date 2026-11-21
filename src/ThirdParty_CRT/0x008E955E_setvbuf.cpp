#include <stdio.h>
#include <stdlib.h>
extern "C" int *_errno();
extern "C" void _invalid_parameter(const wchar_t*,const wchar_t*,const wchar_t*,unsigned int, unsigned int);
extern "C" void _lock_file(FILE*);
extern "C" void _unlock_file(FILE*);
extern "C" int _flush(FILE*);
extern "C" void _freebuf(FILE*);
extern "C" void* _malloc_crt(size_t);
extern int DAT_00C3F72C;
#pragma optimize("s", on)
#define VALIDATE(x) { int valid = (x); if (valid == 0) { *_errno() = 22; _invalid_parameter(0,0,0,0,0); return -1; } }
// FUNCTION: 0x008E955E
extern "C" int __cdecl setvbuf(FILE* file, char* buf, int mode, size_t size) {
 int result = 0;
 FILE* stream;
 char* buffer;

 VALIDATE(file != 0);
 VALIDATE(mode == 4 || mode == 0 || mode == 0x40);
 if (mode == 0 || mode == 0x40) { VALIDATE(size >= 2 && size <= 0x7fffffff); }
 size &= ~1;
 stream = file;
 _lock_file(stream);
 __try {
  _flush(stream); _freebuf(stream);
  stream->_flag &= ~0x3d0c;
  if (mode & 4) { stream->_flag |= 4; buffer = (char*)&stream->_charbuf; size = 2; }
  else if (!buf) { buffer = (char*)_malloc_crt(size); if (buffer == 0) { ++DAT_00C3F72C; result = -1; __leave; } stream->_flag |= 0x408; } else { buffer = buf; stream->_flag |= 0x500; }
  stream->_bufsiz = size; stream->_base = buffer; stream->_ptr = buffer; stream->_cnt = 0;
 } __finally { _unlock_file(stream); }
 return result;
}
