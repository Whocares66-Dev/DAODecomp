#include <windows.h>
#include <stdlib.h>
struct Stream { char *ptr; int cnt; char *base; int flag; int file; int charbuf; int bufsiz; char *tmpfname; CRITICAL_SECTION lock; };
extern Stream **DAT_00C4CA80;
extern int DAT_00C4DAA0;
void _lock(int); void _unlock(int); int _mtinitlocknum(int); void _lock_file2(int,Stream*); void _unlock_file2(int,Stream*); void *_malloc_crt(unsigned); int __crtInitCritSecAndSpinCount(CRITICAL_SECTION*,unsigned);
#pragma optimize("s", on)
// FUNCTION: 0x008F3AE9
Stream *_getstream() {
 Stream *stream = 0;
 _lock(1);
 __try {
  for (int i=0;i<DAT_00C4DAA0;i++) {
   if (DAT_00C4CA80[i]) {
    if (!(DAT_00C4CA80[i]->flag & 0x83) && !(DAT_00C4CA80[i]->flag & 0x8000)) {
     if ((unsigned)(i-3)<=16 && !_mtinitlocknum(i+16)) break;
     _lock_file2(i,DAT_00C4CA80[i]);
     if (DAT_00C4CA80[i]->flag & 0x83) _unlock_file2(i,DAT_00C4CA80[i]);
     else { stream=DAT_00C4CA80[i]; break; }
    }
   } else {
    DAT_00C4CA80[i]=(Stream*)_malloc_crt(0x38);
    if (DAT_00C4CA80[i]) {
     if (!__crtInitCritSecAndSpinCount(&DAT_00C4CA80[i]->lock,4000)) { free(DAT_00C4CA80[i]); DAT_00C4CA80[i]=0; }
     else { EnterCriticalSection(&DAT_00C4CA80[i]->lock); stream=DAT_00C4CA80[i]; stream->flag=0; }
    }
    break;
   }
  }
  if (stream) { stream->flag &= 0x8000; stream->cnt=0; stream->base=0; stream->ptr=0; stream->tmpfname=0; stream->file=-1; }
 } __finally { _unlock(1); }
 return stream;
}


