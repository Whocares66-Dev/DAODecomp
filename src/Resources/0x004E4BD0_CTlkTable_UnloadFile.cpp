extern "C" void __cdecl _invalid_parameter_noinfo();

// Candidate for 0x004E4BD0 CTlkTable::UnloadFile.

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    bool operator==(const ECString& other);
};
}

void __cdecl operator delete(void* p) throw();

namespace std {
template<class T> struct vector {
    int proxy;
    T* first;
    T* last;
    T* end;
    __forceinline unsigned size() const {
        return first == 0 ? 0 : last - first;
    }
    __forceinline T& operator[](unsigned index) {
        if (!(index < size()))
            _invalid_parameter_noinfo();
        return first[index];
    }
};
}
namespace ECBase {
template<class T> struct ECDynArray {
        std::vector<T> storage;
        __forceinline unsigned int Size() const {
            return storage.size();
        }
        __forceinline T& At(unsigned index, T& fallback) {
            return index < Size() ? storage[index] : fallback;
        }
    };
}

class TlkFile {
public:
    int unk0, unk4;
    ECBase::ECString fileName;
};

class CTlkTable {
public:
    struct TlkEntry {
        TlkFile* file;
        int unk4;
        int unk8;
    };
    int pad0[9];
    typedef ECBase::ECDynArray<TlkEntry> EntryArray;
    EntryArray entries;
    static TlkEntry s_defaultEntry;

    template<class T>
    static void __thiscall EraseVectorElementAt(std::vector<T>& entries, unsigned index);

    bool UnloadFile(const ECBase::ECString& name);
};

// FUNCTION: 0x004E4BD0
bool CTlkTable::UnloadFile(const ECBase::ECString& name)
{
    for (unsigned index = 0; index < entries.Size(); ++index) {
        TlkFile* file = entries.At(index, s_defaultEntry).file;
        if (file && file->fileName == name) {
            delete file;
            EraseVectorElementAt(entries.storage, index);
            --index;
        }
    }
    return true;
}
