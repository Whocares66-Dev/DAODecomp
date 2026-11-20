extern "C" void __cdecl _invalid_parameter_noinfo(void);

struct PartyTacticEntry {
    void RefreshItem(bool flag);
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    unsigned int size();
    unsigned int count() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int pos) {
        if (!(pos < count())) _invalid_parameter_noinfo();
        return *(first + pos);
    }
    T* AtOrDefault(unsigned int index) {
        if (index < count())
            return &(*this)[index];
        return &ECBase::ECDynArray<T>::s_default;
    }
};
}

struct TacticsList {
    void* GetAddress_0xC();
};

class PartyTactics {
public:
    int pad0[0x6c / 4];
    TacticsList tacticsList;
    void RefreshAllItems(bool flag);
};

// FUNCTION: 0x007AD070
void PartyTactics::RefreshAllItems(bool flag)
{
    std::vector<PartyTacticEntry*>* list = (std::vector<PartyTacticEntry*>*)tacticsList.GetAddress_0xC();
    unsigned int i = 0;
    if (list->size() > 0) {
        do {
            PartyTacticEntry** pp = list->AtOrDefault(i);
            (*pp)->RefreshItem(flag);
            ++i;
        } while (i < list->size());
    }
}
