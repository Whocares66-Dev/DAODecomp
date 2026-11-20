namespace std { struct wstring { int d[7]; ~wstring(); }; }
namespace GUI { namespace HeadPreset {
struct MaterialValue {
    std::wstring name;
    std::wstring value;
    int padding[2];
    ~MaterialValue() {}
};
}}
namespace std {
template<class T> void _Destroy_range(T* first, T* last) {
    for (; first != last; first = (T*)((char*)first + 0x40)) first->~T();
}
}
// FUNCTION: 0x007B4590 std::_Destroy_range<GUI::HeadPreset::MaterialValue *>
template void std::_Destroy_range<GUI::HeadPreset::MaterialValue>(GUI::HeadPreset::MaterialValue*, GUI::HeadPreset::MaterialValue*);
