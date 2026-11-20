class GRefCountBaseImpl {
public:
    int unk4, unk8, unkC;
    virtual ~GRefCountBaseImpl() throw();
};
struct Table;
void __fastcall FUN_0090B3D0(Table** self);
void __fastcall FUN_0090C070(void* self);
struct GFxResourceWeakLib;
typedef void (__fastcall *WeakRelease)(GFxResourceWeakLib*, int);
struct GFxResourceWeakLib { int unk0, unk4; WeakRelease* unk8; };
struct ResourceTable {
    Table* table;
    ~ResourceTable() throw() { FUN_0090B3D0(&table); }
};
class GFxResourceLib : public GRefCountBaseImpl {
public:
    GFxResourceWeakLib* unk10;
    ResourceTable unk14;
    virtual ~GFxResourceLib() throw();
};
// Releases the weak library and resource table.
// FUNCTION: 0x0090C220
GFxResourceLib::~GFxResourceLib() throw() {
    if (unk10) {
        FUN_0090C070(unk10);
        unk10->unk8[1](unk10, 0);
    }
}


