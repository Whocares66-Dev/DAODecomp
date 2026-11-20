void __cdecl _invalid_parameter_noinfo();

class Resources {
public:
    int Size();
    void* Data();
    int unk0;
};

namespace ECBase {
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

namespace Gff4 {
struct ImageView {
    unsigned char* data;
    unsigned int size;
    ImageView(void* d, unsigned int s) : data((unsigned char*)d), size(s) {}
    void* GetRootStructReader(void* out);
};
}

struct StructReader {
    int f[4];
};

class ScriptVariableTable {
public:
    int pad0[0xD4 / 4];
    void ReadFromListField17000(StructReader* r, int a, bool b);
};

class CCModule {
public:
    char pad0[0x394];
    ScriptVariableTable variableTable;
    char pad1[0x470 - 0x394 - 0xD4];
    ECBase::ECDynArray<Resources> cifs;
    void ReadScriptVariablesFromCifs();
};

// FUNCTION: 0x005FF010
void CCModule::ReadScriptVariablesFromCifs()
{
    int count = cifs.size();
    if (count > 0) {
        for (int i = count - 1; i >= 0; --i) {
            Gff4::ImageView v(cifs[i].Data(), cifs[i].Size());
            if (v.data != 0 && v.size > 0x1c && *(unsigned int*)v.data == 0x20464647 &&
                ((unsigned int*)v.data)[1] == 0x302e3456) {
                StructReader reader;
                v.GetRootStructReader(&reader);
                variableTable.ReadFromListField17000(&reader, 1, false);
            }
        }
    }
}
