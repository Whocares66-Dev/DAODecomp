#include <stddef.h>
namespace DirtySDK {
struct TelemState { char pad0[0x98]; char locale[0x404]; int country; char pad4a0[0x2c]; int filter; char pad4d0[0x19c]; int maxEvents; int head; int tail; unsigned flags; int unk67c; int time; };
int __fastcall TelemApiEventCount(void*);
int __fastcall TelemApiIsEnabled(void*);
char* ds_strnzcpy(char*, const char*, size_t);
// FUNCTION: 0x00445330
int TelemApiStatus(TelemState* s, int selector, char* out, int size) {
 if (!s) return -1;
 switch(selector) {
 case 'ctry': return s->country == 0;
 case 'evth': return s->head;
 case 'evtt': return s->tail;
 case 'full': return (s->flags >> 1) & 1;
 case 'halt': return (s->flags >> 2) & 1;
 case 'locl': if (out && s->locale[0]) { ds_strnzcpy(out,s->locale,size); return 0; } return -1;
 case 'maxe': return s->maxEvents;
 case 'mflt': return 32;
 case 'mpty': return s->flags & 1;
 case 'nabl': return TelemApiIsEnabled(s);
 case 'nflt': return s->filter;
 case 'nume': return TelemApiEventCount(s);
 case 'ssiz': return s->maxEvents * 28 + 12;
 case 'time': return s->time;
 default: return -1;
 }
}
}
