// FLAGS: /O1 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
struct _iobuf;
extern "C" unsigned int __cdecl _ungetwc_nolock(unsigned int, _iobuf*);
// FUNCTION: 0x008F9568
void __cdecl _un_inc(volatile unsigned int c, _iobuf* stream)
{
    if (*(unsigned short*)&c != 0xffff)
        _ungetwc_nolock(c, stream);
}
