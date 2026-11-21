#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace Math {  }
struct Elem14 { int data[5]; };
namespace std {
template<class T> struct vector { int pad[4]; void _Tidy() throw(); ~vector() { _Tidy(); } };
template<> struct vector<Elem14> { int pad[4]; ~vector() throw(); };
template<class K, class V> struct map {
    struct node { node* next; };
    struct iterator { map* owner; node* ptr; };
    int unk0; node* head; int count; int unkC;
    iterator erase(iterator first, iterator last);
    ~map() throw() { iterator first = {this, head->next}; iterator last = {this, head}; erase(first, last); operator delete(head); head = 0; count = 0; }
};
}
struct Group { std::map<unsigned int, Math::VectorUA4f> values; std::vector<Elem14> others; __forceinline ~Group() {} };
class ScriptVariableNames {
    std::vector<void*> entries;
    int pad[0x1001];
    Group group;
public: ~ScriptVariableNames();
};
// FUNCTION: 0x004E95B0
ScriptVariableNames::~ScriptVariableNames() {}





