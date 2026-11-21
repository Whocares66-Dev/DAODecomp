extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECInput { class IRawInput; }
namespace std {
template<class T> class vector {
public:
 struct iterator { vector* c; T* p; iterator(T* x, vector* v): c(v), p(x) { if (x > v->last || x < v->first) _invalid_parameter_noinfo(); } iterator operator+(unsigned n) { iterator tmp = *this; tmp.p += n; if (tmp.p > c->last || tmp.p < c->first) _invalid_parameter_noinfo(); return tmp; } };
 int alloc; T* first; T* last; T* end;
 unsigned size() const { return first == 0 ? 0 : last - first; }
 void push_back(const T& value);
 iterator insert(iterator where, const T& value);
 void insert(const T& value, unsigned index);
};
template<class T> void vector<T>::insert(const T& value, unsigned index) {
 if (index < size()) { iterator it(first,this); it = it + index; it = insert(it, value); }
 else push_back(value);
}
}
// FUNCTION: 0x0087DBD0 std::vector<ECInput::IRawInput*>::insert
 template void std::vector<ECInput::IRawInput*>::insert(ECInput::IRawInput* const&, unsigned);



