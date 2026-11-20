// Candidate for 0x008E6A81 srand. Check: python tools/daocheck.py <this file>

struct _tiddata {
    char pad0[0x14];
    unsigned int _holdrand;
};
typedef _tiddata* _ptiddata;

_ptiddata __cdecl _getptd();

// FUNCTION: 0x008E6A81
void __cdecl srand(unsigned int seed)
{
    _ptiddata p = _getptd();
    p->_holdrand = seed;
}
