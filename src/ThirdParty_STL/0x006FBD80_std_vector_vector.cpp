class ResRef { public: int data[9]; ResRef(); };
class CSAreaList { public: struct Entry { int unk0; ResRef resRef; char unk28[32]; Entry() : unk0(-1) {} }; };
namespace std {
struct Alloc { int unk0; ~Alloc(); };
template<class T> struct vector {
    int unk0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    Alloc _Alval;
    vector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void resize(unsigned int n, T v);
};
}
// FUNCTION: 0x006FBD80 std::vector<CSAreaList::Entry>::vector
template<> std::vector<CSAreaList::Entry>::vector(unsigned int n) : _Myfirst(0), _Mylast(0), _Myend(0) { if (0 < n) resize(n, CSAreaList::Entry()); }
