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
    void* GetItemAt(void* location);
};

// FUNCTION: 0x007CA940
void* ListItemLocation::GetItemAt(void* location)
{
    unsigned int idx = *(unsigned int*)location;
    if (idx < items.size())
        return (void*)items[idx];
    return 0;
}
