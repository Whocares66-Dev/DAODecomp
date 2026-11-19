// best attempt, score 4 (0 = match), Claude Haiku 5.5: score 4: 0 bytes differ, all 99 bytes identical. Written as the copy ctor TextSet(const TextSet&) : map0(other.map0), text(other.text) { flag = other.flag; } with std::wstring pad[7] and std::map deriving from a _Tree<K> stand-in (pad[3]). Remaining 1 ref problem: the EH handler's map destructor is compiler-emitted as std::map<>::~map (my file), while library names 0x00460330 as std::_Tree<std::wstring>::~_Tree. NAME: 0x00460330 library name std::map<>::~map / _Tree<wstring>::~_Tree is the inherited destructor; the emitted ~map is implicit in the original (no separate symbol); suspect the library name for 0x460330 is fine but the checker can't map an implicit dtor. Function returns void in source form; original is effectively copy-assign-like (returns this) but ctor shape matched bytes.
namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    void * wstring_copy(void*source);
    int pad[7];
};
template<class K>
class _Tree {
public:
    ~_Tree();
    int pad[3];
};
template<class K, class V>
class map : public _Tree<K> {
public:
    map();
    map(const map& other);
    void * map_copy(void*other);
};
}

namespace InputModeGroup {
class TextSet {
public:
    TextSet(const TextSet& other);
    ~TextSet();
    std::map<std::wstring,bool> map0;
    std::wstring text;
    unsigned char flag;
};
}

// FUNCTION: 0x0088F930
InputModeGroup::TextSet::TextSet(const TextSet& other)
    : map0(other.map0), text(other.text)
{
    flag = other.flag;
}
