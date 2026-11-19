// Candidate for 0x005BE200 FMODMemoryFreeCallback. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace ECMemory {
    void operator_delete(void* p);
}

// FUNCTION: 0x005BE200
void __stdcall FMODMemoryFreeCallback(void* ptr, int type) {
    ECMemory::operator_delete(ptr);
}
