extern void _lock(int);
extern void _unlock(int);
extern int __sbh_alloc_block(unsigned int);
extern unsigned int DAT_00C4DAAC;
#pragma optimize("s", on)
// FUNCTION: 0x008E475B
int V6_HeapAlloc(unsigned int size)
{
    int result = 0;
    if (size <= DAT_00C4DAAC) {
        _lock(4);
        __try { result = __sbh_alloc_block(size); }
        __finally { _unlock(4); }
    }
    return result;
}

