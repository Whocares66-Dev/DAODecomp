#include "../../include/std/runtime_error.h"
// FUNCTION: 0x00406D50 std::runtime_error::runtime_error
void build(void* p, const std::string& s) { new (p) std::runtime_error(s); }
// FUNCTION: 0x00406DC0 std::runtime_error::~runtime_error
std::runtime_error::~runtime_error() throw() { _ReadWriteBarrier(); }
// FUNCTION: 0x00407550 std::runtime_error::runtime_error
std::runtime_error* copy_runtime_error(void* p, const std::runtime_error& e) {
    return new (p) std::runtime_error(e);
}
