extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
class wstring {
    int pad[7];
public:
    ~wstring();
};

template<class T>
class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;

    __forceinline unsigned int size() const {
        return first == 0 ? 0U : static_cast<unsigned int>(last - first);
    }

    __forceinline T& operator[](unsigned int index) {
        if (!(index < size())) {
            _invalid_parameter_noinfo();
        }
        return first[index];
    }
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    bool operator==(const ECString& other);
};

template<class T>
class ECDynArray {
public:
    std::vector<T> values;
    static T s_default;
    unsigned int GetCount();

    __forceinline T& At(unsigned int index) {
        if (index < values.size()) {
            return values[index];
        }
        return s_default;
    }
};
}

class String : public ECBase::ECString {
public:
    ECBase::ECString ToLowerAscii() const;
};

struct PrereqItem {
    std::wstring name;
    int unk1C;
    int unk20;
    std::wstring value;
};

class AddInRecord {
public:
    char pad0[0x1c];
    String name;
    char pad38[0x294 - 0x38];
    std::vector<PrereqItem> prerequisites;
};

class AddInsManager {
public:
    ECBase::ECDynArray<AddInRecord> records0;
    bool HasPrerequisites(const String& uid);
};

// FUNCTION: 0x005F0950
bool AddInsManager::HasPrerequisites(const String& uid)
{
    for (unsigned int index = 0; index < records0.GetCount(); ++index) {
        const AddInRecord& record = records0.At(index);
        if (record.name.ToLowerAscii() == uid.ToLowerAscii()) {
            return record.prerequisites.size() > 0;
        }
    }
    return false;
}
