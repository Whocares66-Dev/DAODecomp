// Candidate for 0x007D7B80 Elem16::Elem16. Check: python tools/daocheck.py <this file>
// Copy constructor: copies the list at +0 (via std::list's copy constructor), then copies the int at +0xc.

#include <list>

struct Elem16 {
    Elem16(const Elem16& src);
    std::list<int> list0;   // +0x0 (list object, 0xc bytes)
    int d;                  // +0xc
};

// FUNCTION: 0x007D7B80
Elem16::Elem16(const Elem16& src) : list0(src.list0) {
    d = src.d;
}
