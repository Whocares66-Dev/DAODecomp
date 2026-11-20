class PartyTacticEntry;
extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace ECBase {
template <class T>
class ECDynArray {
public:
    int unk0;
    T* m_first;
    T* m_last;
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

namespace SmartData {
template<class T> class Attribute {
public:
    int pad[7];
    T* GetAddress_0xC();
};
}

typedef ECBase::ECDynArray<PartyTacticEntry*> TacticArray;

class PartyTactics {
public:
    char pad0[0x6c];
    SmartData::Attribute<TacticArray> tacticsList;
    void* GetEntryAt(unsigned int index);
};

// FUNCTION: 0x007ADA40
void* PartyTactics::GetEntryAt(unsigned int index)
{
    PartyTacticEntry* result = 0;
    if (index < tacticsList.GetAddress_0xC()->size())
        result = (*tacticsList.GetAddress_0xC())[index];
    return result;
}
