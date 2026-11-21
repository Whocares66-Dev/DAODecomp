class InputBinding {
public:
    int unk0, unk4;
    unsigned char unk8, unk9;
    InputBinding(int key);
};
class Stub { public: int* CopyDword(int value); };
void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    __forceinline T& operator[](unsigned i) { if (i >= size()) _invalid_parameter_noinfo(); return first[i]; }
};
}
class Input {
public:
    class Binding { public: int key, a, b; };
    std::vector<Binding> bindings;
    void Bind(int* key, int input);
};
// FUNCTION: 0x00891170
void Input::Bind(int* key, int input)
{
    unsigned idx = (unsigned)*key;
    Binding* p;
    if (idx < bindings.size()) p = &bindings[idx];
    else p = &std::vector<Binding>::s_default;
    int* value = ((Stub*)&key)->CopyDword(input);
    *p = *(Binding*)&InputBinding(*value);
}
