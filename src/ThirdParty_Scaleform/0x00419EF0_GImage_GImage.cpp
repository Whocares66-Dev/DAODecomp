class GRefCountBaseImpl { public: GRefCountBaseImpl(); virtual ~GRefCountBaseImpl() throw(); };
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GImageBase { public: int pad[3]; };
class GArrayDataBase { public: int a,b,c; void Clear() throw(); };
class GImage : public GRefCountBase<GImage>, public GImageBase {
public:
 GImage(); virtual ~GImage();
 int unk10, unk14, unk18, unk1C;
 void* unk20; int unk24, unk28;
 GArrayDataBase unk2C;
};
namespace GMemory { void __stdcall Free(void* ptr) throw(); }
// FUNCTION: 0x00419EF0
GImage::~GImage() { if (unk20) GMemory::Free(unk20); unk2C.Clear(); }
