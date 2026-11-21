namespace std {
template<class T> struct vector {
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int unk[4];
};
}
namespace Core {
template<class T> struct ListQueue {
    ListQueue(unsigned int a);
    ListQueue(const ListQueue& o);
    int unk[4];
};
}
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
