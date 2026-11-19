class CCItem;
extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace ECBase {
template <class T>
class ECDynArray {
public:
    T* m_first;
    T* m_last;
    T* m_end;
    static T s_default;
    __forceinline unsigned int size() const { return m_first == 0 ? 0 : (unsigned int)(m_last - m_first); }
    __forceinline T& at(unsigned int i)
    {
        if (!(i < size())) _invalid_parameter_noinfo();
        return *(m_first + i);
    }
    __forceinline T& operator[](unsigned int i)
    {
        if (i < size())
            return at(i);
        return s_default;
    }
};
}

class ListItemLocation {
public:
    int pad0[3];
    ECBase::ECDynArray<CCItem*> items;
    unsigned int GetItemByIndex(unsigned int index);
};

// FUNCTION: 0x007CA850
unsigned int ListItemLocation::GetItemByIndex(unsigned int index)
{
    return (unsigned int)items[index];
}
