#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)

struct Receiver {
  void Forward(unsigned char, GRefCountBaseImpl *, unsigned *);
};
Receiver *FUN_009DBA80();

// FUNCTION: 0x009DBBB0
void __stdcall FUN_009DBBB0(unsigned char p1, GRefCountBaseImpl *p2,
                            unsigned *p3) {
  Receiver *p = FUN_009DBA80();
  if (p)
    p->Forward(p1, p2, p3);
}
