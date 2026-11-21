#include "../../include/std/logic_error.h"
void __cdecl operator_delete(void* p);
// FUNCTION: 0x004019D0 std::logic_error::logic_error
void use(void* p, const std::string& s) { new (p) std::logic_error(s); }
// FUNCTION: 0x00401AA0 std::logic_error::logic_error
void construct(void* p, const std::logic_error& e) { new (p) std::logic_error(e); }
// FUNCTION: 0x00406D10 std::logic_error::~logic_error
std::logic_error::~logic_error() throw() {
    _ReadWriteBarrier();
}

