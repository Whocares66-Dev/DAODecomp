// Candidate for 0x00A0AD00 FUN_00A0AD00. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace OC3Ent {
namespace Face {

class FxArchive {
public:
    int unk00;
    int mode;
    unsigned short FUN_00A0F520(const char* name, unsigned int update, unsigned short value);
    void FUN_00A0E350(unsigned int* arg);
};

class FxName {
public:
    int* pEntry;
    static int* NullName;
    FxName();
    ~FxName();
    int* GetAsCstr() const {
        if (pEntry) {
            return (int*)*pEntry;
        }
        const_cast<FxName*>(this)->pEntry = NullName;
        return (int*)*pEntry;
    }
    bool operator==(const FxName& other) const {
        bool res = (GetAsCstr() == (int*)*other.pEntry);
        return res;
    }
};

struct FxAnimGroup {
    int unk00;
    FxName name;
    int unk08;
    int unk0C;
    int unk10;

    bool HasName(const FxName& other) const {
        return name == other;
    }
};

class FxAnimGroupArray {
public:
    FxAnimGroup* data;
    unsigned int capacity;
    unsigned int count;

    void FUN_00A0A120(unsigned int index);
    FxArchive* FUN_00A0A390(FxArchive* archive);
};

class ObjWithVtbl {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C(FxArchive* archive);
};

class ObjAt1C : public ObjWithVtbl {
public:
    void FUN_00A163A0();
};

class ObjAt6058 : public ObjWithVtbl {
public:
    FxAnimGroup* FUN_00A0D980(FxAnimGroup* other);
};

class FxNamedObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vfunction4(FxArchive* archive);
};

class FxActor : public FxNamedObject {
public:
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    ObjAt1C unk1C;
    char pad20[0x1C];
    int unk3C;
    char pad40[0x6018];
    ObjAt6058 unk6058;
    char pad605C[0x10];
    FxAnimGroupArray unk606C;
    char pad6078[0x10];
    ObjWithVtbl unk6088;

    void FUN_00A0A600();
    virtual void vfunction4(FxArchive* archive);
};

} // namespace Face
} // namespace OC3Ent

extern OC3Ent::Face::FxName DAT_00C4BD5C;
void FUN_00A19920(OC3Ent::Face::FxArchive* archive, int* master);
void FUN_00A1C2E0(OC3Ent::Face::FxArchive* archive, int* param_2);
void FUN_00A09630(OC3Ent::Face::FxArchive* archive, OC3Ent::Face::FxName* name);

// FUNCTION: 0x00A0AD00
void OC3Ent::Face::FxActor::vfunction4(FxArchive* archive) {
    unsigned short version = 0;
    FxNamedObject::vfunction4(archive);
    version = archive->FUN_00A0F520("FxActor", 0, 0);
    FUN_00A19920(archive, &unk0C);
    if (version < 3) {
        if (archive->mode == 0 || archive->mode == 1) {
            unk1C.vf0C(archive);
            FUN_00A0A600();
            unk1C.FUN_00A163A0();
        }
    } else {
        FUN_00A1C2E0(archive, &unk3C);
    }

    if (version >= 2) {
        unk6058.vf0C(archive);
        unk606C.FUN_00A0A390(archive);
    } else {
        unk606C.FUN_00A0A390(archive);
        unsigned int count = unk606C.count;
        for (unsigned int i = 0; i < count; ++i) {
            if (unk606C.data[i].HasName(DAT_00C4BD5C)) {
                unk6058.FUN_00A0D980(&unk606C.data[i]);
                unk606C.FUN_00A0A120(i);
                break;
            }
        }
    }

    if ((archive->mode == 0 || archive->mode == 1) && version < 3) {
        unsigned int count = 0;
        archive->FUN_00A0E350(&count);
        for (unsigned int i = 0; i < count; ++i) {
            FxName tmp;
            FUN_00A09630(archive, &tmp);
        }
    }

    int mode = archive->mode;
    if (((mode == 0 || mode == 1) && version >= 1) || mode == 4 || mode == 2 || mode == 3) {
        unk6088.vf0C(archive);
    }
}
