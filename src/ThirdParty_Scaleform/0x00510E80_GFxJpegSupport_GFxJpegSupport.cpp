class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); int unk04,unk08,unk0C; GRefCountBaseImpl(); void SetRefCountMode(int); };
class GFxState : public GRefCountBaseImpl { public: int unk10; virtual ~GFxState() throw(); GFxState(int); };
class GFxJpegSupport : public GFxState { public: virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14(); GFxJpegSupport(); };
void FUN_0041B810(void* value);
// FUNCTION: 0x00510E80
GFxJpegSupport::GFxJpegSupport() : GFxState(0x1c) { FUN_0041B810((void*)0x00C3FAD8); }
