namespace std {
template<class T> class vector {
public:
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

struct Gff4 {
struct Hdr { unsigned int id; int fieldCount, unk8, unkC; Hdr() : id(0), fieldCount(0), unk8(0), unkC(0) {} };
struct FieldType { unsigned int v; FieldType(unsigned int x) : v(x) {} FieldType(const FieldType& x) : v(x.v) {} };

class Template {
public:
    Template(unsigned int id) : fields(0) {
        h.id = id;
    }
    void AddField(unsigned int id, FieldType typeWord);
    Hdr h;
    std::vector<void*> fields;
};

static __forceinline void Add(Template& t, unsigned int id, unsigned int type) { t.AddField(id, FieldType(type)); }
class RootedFile {
public:
    int DefineRootTemplate(void* templateByValue);
    bool CommitRootBlock();
};


    int DefineSaveprofileProfileStruct(void* file);
    int DefineSaveprofileAddinStruct(void* file);
    int DefineSaveprofileOfferStruct(void* file); };

class OnlineFeatures {
public:
    bool DefineProfileFields(void* file);
private:
    char pad0[0x74];
};

// FUNCTION: 0x00489E20
bool OnlineFeatures::DefineProfileFields(void* file)
{
    Gff4* g = (Gff4*)this;
    unsigned int profile = (unsigned int)g->DefineSaveprofileProfileStruct(file);
    unsigned int addin = (unsigned int)g->DefineSaveprofileAddinStruct(file);
    unsigned int offer = (unsigned int)g->DefineSaveprofileOfferStruct(file);
    Gff4::Template t(0);
    Gff4::Add(t, 0x6592, 0xe);
    Gff4::Add(t, 0x6590, 5);
    Gff4::Add(t, 0x6591, 5);
    Gff4::Add(t, 0x6593, profile | 0xc0000000);
    Gff4::Add(t, 0x65f4, addin | 0xc0000000);
    Gff4::Add(t, 0x65f5, offer | 0xc0000000);
    Gff4::RootedFile* rf = (Gff4::RootedFile*)file;
    rf->DefineRootTemplate(&t);
    return rf->CommitRootBlock();
}









