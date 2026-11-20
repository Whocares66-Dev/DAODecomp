class GRefCountBaseImpl { public: GRefCountBaseImpl(); virtual ~GRefCountBaseImpl(); };
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GImageBase { public: int pad[3]; };
class GImage : public GRefCountBase<GImage>, public GImageBase {
public:
 GImage(); virtual ~GImage();
 int unk10, unk14, unk18, unk1C, unk20, unk24, unk28, unk2C, unk30, unk34;
};
// FUNCTION: 0x00419E20
GImage::GImage()
{
 unk2C=0; unk30=0; unk34=0; unk10=0; unk1C=0; unk18=0; unk14=0; unk20=0; unk24=0; unk28=1;
}
