extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* capacityEnd;

    unsigned int size() const;
    void push_back(const T& value);
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    void Clear(bool freeMemory);

    __forceinline unsigned int count() const {
        return first == 0 ? 0 : static_cast<unsigned int>(last - first);
    }
    __forceinline const T& at(unsigned int i) const {
        if (!(i < count()))
            _invalid_parameter_noinfo();
        return *(first + i);
    }
    __forceinline const T& operator[](unsigned int i) const {
        if (i < count()) return at(i);
        return s_default;
    }
};
}

namespace SmartData {
template<class T> class Attribute {
public:
    T Get() const;
};

template<class T> class Attribute<ECBase::ECDynArray<T> > {
public:
    int pad0[3];
    ECBase::ECDynArray<T> value;

    __declspec(noinline) const ECBase::ECDynArray<T>& Get() const { return value; }
};
}

class CCCreature {
public:
    int unk0;
    SmartData::Attribute<unsigned int> id;
};

typedef ECBase::ECDynArray<unsigned int> SelectionIds;
typedef ECBase::ECDynArray<CCCreature*> CreatureList;
typedef SmartData::Attribute<CreatureList> SelectionObjects;

class CCParty {
public:
    static void __stdcall RebuildSelectionIds(SelectionIds& ids, const SelectionObjects& objects);
};

// FUNCTION: 0x00634260
void __stdcall CCParty::RebuildSelectionIds(SelectionIds& ids, const SelectionObjects& objects)
{
    ids.Clear(false);
    unsigned int i = 0;
    const CreatureList& src = objects.Get();
    if (objects.Get().size() > 0) {
        do {
            CCCreature* creature = src[i];
            if (creature) {
                unsigned int id = creature->id.Get();
                ids.push_back(id);
            }
            ++i;
        } while (i < src.size());
    }
}
