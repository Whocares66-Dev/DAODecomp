extern "C" void __cdecl _invalid_parameter_noinfo(void);
namespace DADM { class HostilityRow; }
namespace std {
template<class T> class vector {
public:
    void* _Myproxy;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    static T s_default;
    unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
    T& at(unsigned int pos) {
        if (!(pos < size())) _invalid_parameter_noinfo();
        return *(_Myfirst + pos);
    }
    T* operator[](unsigned int index);
};
template<> DADM::HostilityRow* vector<DADM::HostilityRow*>::s_default;
}
// FUNCTION: 0x0064B580 std::vector<HostilityRow*>::operator[]
DADM::HostilityRow** std::vector<DADM::HostilityRow*>::operator[](unsigned int index)
{
    if (index < size())
        return &at(index);
    return &s_default;
}
