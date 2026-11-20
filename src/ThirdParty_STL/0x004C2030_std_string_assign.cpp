#include <string.h>
#pragma intrinsic(strlen)

namespace std {
class string {
public:
    void assign(const char* p, unsigned n);
    void assign(const char* p);
};
}

// FUNCTION: 0x004C2030 std::string::assign
void std::string::assign(const char* p)
{
    size_t n = strlen(p);
    assign(p, (unsigned)n);
}
