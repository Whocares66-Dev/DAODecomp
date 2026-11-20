class GTexture { public: class ChangeHandler { public: virtual void vf00(); virtual void vf04(); }; };
class GImageInfoBase { public: virtual ~GImageInfoBase(); virtual void vf04()=0; virtual void vf08()=0; virtual void vf0C(); virtual void vf10(); int pad[3]; };
class GImageInfoBaseImpl : public GImageInfoBase, public GTexture::ChangeHandler { public: int unk14; GImageInfoBaseImpl(void*); virtual ~GImageInfoBaseImpl(); };
class GImageInfo : public GImageInfoBaseImpl { public: volatile int unk18; int width, height; volatile char unk24; GImageInfo(void*,int,int); virtual ~GImageInfo(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf00(); };
// FUNCTION: 0x0090D340
GImageInfo::GImageInfo(void* texture, int width, int height) : GImageInfoBaseImpl(texture) { unk18=0; unk24=0; this->width=width; this->height=height; }

