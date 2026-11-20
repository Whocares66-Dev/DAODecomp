class GJPEGInput { public:
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10();
 virtual unsigned vf14(); virtual unsigned vf18(); virtual int vf1C(unsigned char*); virtual void vf20(); virtual void vf24(); virtual char vf28();
};
class GImage { public:
 int unk0, unk4; void** unk8; int unkC, unk10, unk14, unk18; unsigned unk1C; unsigned char* unk20;
 static GImage* __stdcall Create(int, unsigned, unsigned);
};
class GFxJpegSupport { public: GImage* FUN_0090CB20(GJPEGInput*); };
__forceinline int ReadRow(GJPEGInput* p, unsigned char* row) { return p->vf1C(row); }
typedef void (__fastcall *Release)(GImage*, int);
// Reads image scanlines from the supplied decoder into a new image.
// FUNCTION: 0x0090CB20
GImage* GFxJpegSupport::FUN_0090CB20(GJPEGInput* p) {
 if (!p || p->vf28()) return 0;
 p->vf08();
 GImage* image = GImage::Create(2, p->vf18(), p->vf14());
 if (image) {
  for (unsigned i = 0; i < p->vf14(); ++i) {
   if (!ReadRow(p, image->unk20 + image->unk1C * i)) {
    ((Release)image->unk8[1])(image, 0);
    image = 0;
    break;
   }
  }
 }
 p->vf10();
 return image;
}
