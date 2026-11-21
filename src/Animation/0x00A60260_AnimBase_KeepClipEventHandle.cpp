#include <xtree>

namespace std {
template<> bool less<wstring>::operator()(const wstring&, const wstring&) const;
template<> basic_string<wchar_t>::basic_string(const basic_string<wchar_t>&);
template<> basic_string<wchar_t>::~basic_string();

template<class K, class V, class Pred, class Alloc, bool Multi>
class _Tmap_traits : public _Container_base {
public:
    typedef K key_type;
    typedef pair<const K, V> value_type;
    typedef Pred key_compare;
    typedef Alloc allocator_type;
    typedef value_type* _ITptr;
    typedef value_type& _IReft;
    class value_compare;
    enum { _Multi = Multi };
    Pred comp;

    static const K& _Kfn(const value_type& v) { return v.first; }
};

template<class K, class V>
class multimap : public _Tree<_Tmap_traits<K, V, less<K>, allocator<pair<const K, V> >, true> > {
public:
    typedef _Tree<_Tmap_traits<K, V, less<K>, allocator<pair<const K, V> >, true> > Tree;

    iterator insert(const value_type& entry) { return Tree::insert(entry).first; }
};
}

class AnimBase {
    char pad0[0x114];
    std::multimap<std::wstring, void*> clipSoundHandles;
public:
    void KeepClipEventHandle(const std::wstring& clipName, void* handle);
};

// FUNCTION: 0x00A60260
void AnimBase::KeepClipEventHandle(const std::wstring& clipName, void* handle)
{
    if (handle) {
        typedef std::multimap<std::wstring, void*> Handles;
        std::pair<Handles::iterator, Handles::iterator> range;
        range = clipSoundHandles.equal_range(clipName);
        if (range.first != clipSoundHandles.end()) {
            for (; range.first != range.second; ++range.first) {
                if (range.first->second == handle)
                    return;
            }
        }
        clipSoundHandles.insert(std::pair<std::wstring, void*>(clipName, handle));
    }
}
