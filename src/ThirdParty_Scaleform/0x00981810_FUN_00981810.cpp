class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl() throw();
    int pad[3];
};
class GASObjectInterface {
public:
    virtual ~GASObjectInterface() throw();
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
};
class GASObject : public GRefCountBaseImpl, public GASObjectInterface {
public:
    virtual ~GASObject() throw();
    void* unk28;
};
void __fastcall FUN_00926390(void* p);
namespace GMemory { void __stdcall Free(void* p); }
void __fastcall FUN_00980BF0(void* p);
void __fastcall FUN_00924F90(void* p);
void __fastcall FUN_0099B5E0(void* p, void* edx);
void __fastcall FUN_00419020(void* p, void* edx);

// FUNCTION: 0x00981810
GASObject::~GASObject() {
    void* ptr = unk28;
    if (ptr) {
        FUN_00926390(ptr);
        GMemory::Free(ptr);
    }
    FUN_00980BF0((char*)this + 0x1c);
    FUN_00924F90((char*)this + 0x18);
}
