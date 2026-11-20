class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); char pad[12]; };
class GASObjectInterface { public: virtual ~GASObjectInterface(); char pad[4]; };
class GMemory { public: static void __stdcall Free(void*); };
class GFxTextFormat { public: ~GFxTextFormat() throw(); char pad[0x2c]; };
struct State { char pad[12]; };
void __fastcall FUN_00980BF0(State*);
struct Holder { int unk0; void FUN_00924F90(); };
void __fastcall FUN_00926390(void*);
class GFxTextParagraphFormat : public GRefCountBaseImpl { public: void Release(); virtual ~GFxTextParagraphFormat() throw() { Release(); } };
class GASObject : public GRefCountBaseImpl, public GASObjectInterface {
public:
 Holder unk18; State unk1C; void* unk28; char pad2C[4];
 virtual ~GASObject() throw() { void* p = unk28; if (p) { FUN_00926390(p); GMemory::Free(p); } FUN_00980BF0(&unk1C); unk18.FUN_00924F90(); }
 void FUN_009A2C50();
};
// Destroys the contained text formats and releases the object resources.
// FUNCTION: 0x009A2C50
void GASObject::FUN_009A2C50() { ((GFxTextParagraphFormat*)((char*)this + 0x5c))->GFxTextParagraphFormat::~GFxTextParagraphFormat(); ((GFxTextFormat*)((char*)this + 0x30))->GFxTextFormat::~GFxTextFormat(); this->GASObject::~GASObject(); }



