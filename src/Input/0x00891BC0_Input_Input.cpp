#include <vector>
#include "Core/ListQueue.h"


namespace stdext {
template<class K, class V> struct hash_map {
    hash_map(Core::ListQueue<int> c);
};
}
class Input {
public:
    class Binding { public: int unk0; };
    class BindingList;
    std::vector<Binding> bindings;
    stdext::hash_map<int, BindingList> map;
    Input();
};
// FUNCTION: 0x00891BC0
Input::Input() : bindings(0), map(Core::ListQueue<int>(0)) {}
