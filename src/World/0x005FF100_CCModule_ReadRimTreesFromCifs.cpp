void __cdecl _invalid_parameter_noinfo();

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    wstring substr(unsigned pos, unsigned count) const;
    wstring& operator=(const wstring& other);
    int alloc;
    union {
        wchar_t sbuf[8];
        wchar_t* ptr;
    } bx;
    unsigned int size;
    unsigned int res;
};
}

namespace ECBase {
class ECString {
public:
    bool EqualsNoCase(ECString* other);
    unsigned int Find(const wchar_t* s, unsigned int pos);
    int pad[7];
};
template<class T> class ECDynArray {
public:
    static T s_default;
    unsigned int size() const { return first == 0 ? 0 : last - first; }
    T& vec_at(unsigned int index) {
        if (!(index < size())) {
            _invalid_parameter_noinfo();
        }
        return first[index];
    }
    T& operator[](unsigned int index) {
        if (index < size()) {
            return vec_at(index);
        }
        return s_default;
    }
    int alval;
    T* first;
    T* last;
    T* end;
};
}

class Resources {
public:
    int Size();
    void* Data();
    std::wstring GetSourceName();
    int unk0;
};

namespace Gff4 {
struct ImageView {
    unsigned char* data;
    unsigned int size;
    ImageView(void* d, unsigned int s) : data((unsigned char*)d), size(s) {}
    void* GetRootStructReader(void* out);
};
class StructReader {
public:
    std::wstring ReadWStringById(unsigned int fieldId, const std::wstring& defaultText);
    int pad[4];
};
}

class RIMTreeManager {
public:
    bool ReadTree(void* structReader, void* parent);
};

class ModuleResourceManager : public RIMTreeManager {
public:
    char pad0[8];
    void* rootTree;
    char pad1[0x60 - 12];
    ECBase::ECString loadedModuleName;
};

class CClientExoApp {
public:
    char pad0[0xc0];
    ModuleResourceManager* moduleResourceManager;
};

extern CClientExoApp* g_clientExoApp;
extern const wchar_t DAT_00ade368[];

class CCModule {
public:
    char pad0[0x30c];
    Gff4::StructReader structReader;
    char pad1[0x470 - 0x30c - 0x10];
    ECBase::ECDynArray<Resources> cifs;
    void ReadRimTreesFromCifs(void* reader);
};

// FUNCTION: 0x005FF100
void CCModule::ReadRimTreesFromCifs(void* reader)
{
    bool notSame = true;
    ModuleResourceManager* mrm = g_clientExoApp->moduleResourceManager;
    void* root = mrm->rootTree;
    if (root != 0) {
        std::wstring text = structReader.ReadWStringById(0xcdd, std::wstring());
        if (((ECBase::ECString*)&text)->EqualsNoCase(&mrm->loadedModuleName) == notSame)
            notSame = false;
    }
    if (notSame)
        mrm->ReadTree(reader, 0);
    for (unsigned int i = 0; i < cifs.size(); ++i) {
        Gff4::ImageView v(cifs[i].Data(), cifs[i].Size());
        if (v.data != 0 && v.size > 0x1c && *(unsigned int*)v.data == 0x20464647 &&
            ((unsigned int*)v.data)[1] == 0x302e3456) {
            Gff4::StructReader buf;
            v.GetRootStructReader(&buf);
            std::wstring name = cifs[i].GetSourceName();
            name = name.substr(0, ((ECBase::ECString*)&name)->Find(DAT_00ade368, 0));
            mrm->ReadTree(&buf, &name);
        }
    }
}
