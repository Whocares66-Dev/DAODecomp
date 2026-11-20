extern "C" void __cdecl _invalid_parameter_noinfo(void);

class HostilityRow {
public:
    void Save(void* saveStruct);
};

namespace std {
template<class T> class vector {
public:
    static T s_default;
    int unk0;
    T* first;
    T* last;
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& at(unsigned int i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return *(first + i);
    }
    T& operator[](unsigned int index) {
        if (index < size())
            return at(index);
        return s_default;
    }
};
}

namespace Gff4 {
class BlockRef {
public:
    void GetStructListField(void* out, unsigned int id);
    void* GetStructListElement(void* out, unsigned int index);
    void ResizeList(unsigned int count);
    int a;
    int b;
    int c;
};
}

class GroupHostility {
public:
    void SaveHostility(void* saveStruct);
    std::vector<HostilityRow*>* hostility;
};

template<class T> T std::vector<T>::s_default;

// FUNCTION: 0x0064BA50
void GroupHostility::SaveHostility(void* saveStruct)
{
    std::vector<HostilityRow*>* v;
    Gff4::BlockRef local;
    int elem[3];
    if (*(int*)saveStruct != 0) {
        ((Gff4::BlockRef*)saveStruct)->GetStructListField(&local, 0x4042);
        if (local.a != 0) {
            v = hostility;
            if (v == 0) {
                local.ResizeList(0);
                return;
            }
            unsigned int n = v->size();
            local.ResizeList(n);
            for (unsigned int index = 0; index < n; ++index) {
                HostilityRow* row = (*v)[index];
                local.GetStructListElement(elem, index);
                row->Save(elem);
            }
        }
    }
}
