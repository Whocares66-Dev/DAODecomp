class GFxJpegSupport { public: virtual void vf00(); virtual void* vf04(void*); virtual void vf08(); virtual void vf0C(); virtual int vf10(void*); int FUN_0090CBE0(void*); };
// Creates an intermediate object, processes it if valid, and releases it.
// FUNCTION: 0x0090CBE0
int GFxJpegSupport::FUN_0090CBE0(void* arg) {
void* object = vf04(arg);
int result; if (!object) return 0; if (((bool (__thiscall *)(void*))(*(void***)object)[10])(object)) { result=0; } else { result=vf10(object); } ((void (__thiscall *)(void*, int))(*(void***)object)[0])(object, 1); return result;
}
