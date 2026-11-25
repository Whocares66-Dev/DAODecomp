#include <vector>
struct ThreatEntry { int id; float a; float b; };
extern "C" void __cdecl _invalid_parameter_noinfo();

class ThreatTable {
public:
    std::vector<ThreatEntry> entries;
    float ForScript_GetThreatValueByIndex(unsigned int);
};
// FUNCTION: 0x00740D10
float ThreatTable::ForScript_GetThreatValueByIndex(unsigned int index) {
    float result = 0.0f;
    if (index < entries.size()) {
        ThreatEntry* e = &entries[index]; result = e->b + e->a;
    }
    return result;
}

