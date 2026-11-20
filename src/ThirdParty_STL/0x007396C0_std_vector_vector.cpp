// Stand-in STL (LocString is 0x1c bytes, as in the matched 0x00490AB0 shape).
namespace std {
struct LocString {
    int pad[7];
    LocString();
};

class allocator_base {
public:
    ~allocator_base();
};

template<class T> struct vector {
    int unk0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    allocator_base _Alval;
    vector(unsigned int count) : _Myfirst(0), _Mylast(0), _Myend(0), _Alval() {
        if (count > 0) resize(count, T());
    }
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void resize(unsigned int n, T v);
};
}

namespace GUI { namespace GUIPaperdoll {
struct SliderEntry {
    int unk0;
    std::LocString label;   // built at +4: the original's `lea ecx,[eax+4]`
    int rest[12];   // 0x50 bytes in all (resize's ret 0x54 = count + one 0x50 value)
    SliderEntry() {}
    SliderEntry(const SliderEntry& o) : label(o.label) {}
};
}}

// FUNCTION: 0x007396C0 std::vector<GUI::GUIPaperdoll::SliderEntry>::vector
template class std::vector<GUI::GUIPaperdoll::SliderEntry>;
