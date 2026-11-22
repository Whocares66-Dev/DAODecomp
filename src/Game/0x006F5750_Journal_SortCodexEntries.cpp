namespace std {
template<class T> class vector {
public:
    int size();
};
template<class It, class D, class P> void _Sort(It first, It last, D depth, P pred);
}

struct CodexEntryNameLess { char unused; CodexEntryNameLess() : unused(0) {} };

void __cdecl _invalid_parameter_noinfo();

class Stub {
public:
    __declspec(noinline) void* GetAddress_0xC() { return (char*)this + 12; }
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    int pad0;
    T* first;
    T* last;
    static T s_default;
    __forceinline unsigned count() const { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline T& operator[](unsigned i) {
        if (i < count()) {
            if (!(i < count())) _invalid_parameter_noinfo();
            return first[i];
        }
        return s_default;
    }
};
}

class Core {
public:
    template<class T> void VectorRemoveValue(T value);
};

namespace SmartData {
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;
template<class T, class L, class S, class O>
class Attribute {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0a(); virtual void vf0b();
    virtual void vf0c(); virtual void vf0d(); virtual void vf0e(); virtual void vf0f();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14();
    virtual void SetValue(T v);
};
}

class CodexEntry {
public:
    char pad0[0xb4];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> index;
};

class CodexGroup {
public:
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual ~CodexGroup();
    char pad0[0x9c - 4];
    Stub codexList;
};

class Journal {
public:
    char pad0[0xbc];
    Stub codexGroups;
    void SortCodexEntries();
};

// FUNCTION: 0x006F5750
void Journal::SortCodexEntries()
{
    int index = 1;
    ECBase::ECDynArray<CodexGroup*>* groups =
        (ECBase::ECDynArray<CodexGroup*>*)codexGroups.GetAddress_0xC();
    unsigned g = 0;
    if (((std::vector<unsigned int>*)groups)->size() > 0U) {
        do {
            CodexGroup** gp = &(*groups)[g];
            ECBase::ECDynArray<CodexEntry*>* ents =
                (ECBase::ECDynArray<CodexEntry*>*)(*gp)->codexList.GetAddress_0xC();
            if (ents->count() == 0) {
                delete (*groups)[g];
                ((Core*)groups)->VectorRemoveValue<void*>((void*)&(*groups)[g]);
                g--;
            } else {
                CodexEntry** last = ents->last;
                CodexEntryNameLess pred;
                if (ents->first > last) _invalid_parameter_noinfo();
                CodexEntry** first = ents->first;
                if (first > ents->last) _invalid_parameter_noinfo();
                std::_Sort(first, last, (int)(last - first), pred);
                unsigned i = 0;
                if (((std::vector<unsigned int>*)ents)->size() > 0U) {
                    do {
                        CodexEntry** ep = &(*ents)[i];
                        (*ep)->index.SetValue(index);
                        index = index + 1;
                        i = i + 1;
                    } while (i < (unsigned)((std::vector<unsigned int>*)ents)->size());
                }
            }
            g = g + 1;
        } while (g < (unsigned)((std::vector<unsigned int>*)groups)->size());
    }
}
