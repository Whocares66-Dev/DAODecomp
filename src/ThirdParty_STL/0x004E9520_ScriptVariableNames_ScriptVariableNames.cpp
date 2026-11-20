#include <string.h>
namespace std {
template<class T> struct vector {
    int data[4];
    vector(unsigned);
    vector(const vector&);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}
struct Elem20 { int data[5]; };
struct Map {
    int data[8];
    Map(std::vector<Elem20>);
};
class ScriptVariableNames {
public:
    std::vector<void*> entries;
    char names[0x4000];
    int unk4010;
    Map group;
    ScriptVariableNames();
};
// FUNCTION: 0x004E9520
ScriptVariableNames::ScriptVariableNames() : entries(0), unk4010(0), group(std::vector<Elem20>(0))
{
    memset(names, 0, sizeof(names));
}
