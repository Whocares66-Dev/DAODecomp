#include "GAcquireInterface.h" // verified class header (tools/adopt.py)

// FUNCTION: 0x00417290
GDefaultAcquireInterface *GDefaultAcquireInterface::GetDefaultAcquireInterface()
{
    static GDefaultAcquireInterface s_instance;
    return &s_instance;
}

// The atexit destructor thunk of the function-local static is its own COMDAT,
// selected by demangled name.
// FUNCTION: 0x00AD52C0 `GDefaultAcquireInterface::GetDefaultAcquireInterface'::`2'::`dynamic atexit destructor for 's_instance''
