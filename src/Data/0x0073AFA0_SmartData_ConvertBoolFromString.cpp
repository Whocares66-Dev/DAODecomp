#include <sstream>

namespace std {
    wistream& __cdecl operator>>(wistream& is, unsigned char& val);
}

struct StringArg {
    void FUN_004C4BC0(std::wostream& os);
};

namespace SmartData {

// FUNCTION: 0x0073AFA0
void ConvertBoolFromString(void* string, unsigned char* out)
{
    std::wstringstream ss;
    ((StringArg*)string)->FUN_004C4BC0(ss);
    ss >> *out;
}

}
