#include <list>
#include <string>
#include <vector>
#include "ClientAIMaster.h"
#include <windows.h>





#include "Stub.h"



// FUNCTION: 0x00649A40
ClientAIMaster::~ClientAIMaster()
{
    Stub* t = (Stub *)(timer);
    if (t) {
        t->NoOp();
        ::operator delete(t);
        timer = 0;
    }
}
