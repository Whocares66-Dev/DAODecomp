namespace GameModePartyPicker { struct StageEntry { int pad[13]; }; }
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
    virtual void unk0();
    T* first;
    T* last;
    static T s_default;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& ElementAt(unsigned int n) { if (!(n < size())) _invalid_parameter_noinfo(); return *(first + n); }
    void* operator[](unsigned int index);
};
}
// FUNCTION: 0x00765BF0
void* ECBase::ECDynArray<GameModePartyPicker::StageEntry>::operator[](unsigned int index) {
    if (index < size()) return &ElementAt(index);
    return &s_default;
}
