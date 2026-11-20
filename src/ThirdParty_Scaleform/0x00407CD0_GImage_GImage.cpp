class GRefCountBaseImpl { public: GRefCountBaseImpl(); virtual ~GRefCountBaseImpl() throw(); };
template<class T> class GRefCountBase : public GRefCountBaseImpl { public: int pad[3]; };
class GImageBase { public: int pad[3]; GImageBase(const GImageBase&); };
class GImage : public GRefCountBase<GImage>, public GImageBase {
public:
    GImage(const GImageBase&);
    virtual ~GImage();
    int unk10, unk14, unk18, unk1C, unk20, unk24, unk28, unk2C, unk30, unk34;
};
// FUNCTION: 0x00407CD0
GImage::GImage(const GImageBase& other) : GImageBase(other) {}
