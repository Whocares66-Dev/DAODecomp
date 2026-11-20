#include <intrin.h>
class GRefCountBaseImpl { public: void AddRef() throw(); };
class GFxLoaderTask { public: GFxLoaderTask(int, int); virtual ~GFxLoaderTask() {} virtual void FUN_00914440(); char pad[0x18]; };
class GFxMovieImageLoadTask : public GFxLoaderTask {
public:
 GRefCountBaseImpl *unk1C, *unk20;
 void *unk24;
 volatile int unk28; int unk2C;
 GFxMovieImageLoadTask(GRefCountBaseImpl*, GRefCountBaseImpl*, void*, int, int) throw();
 virtual void FUN_00914440(); virtual ~GFxMovieImageLoadTask() throw();
};
// Initializes the image load task and retains its input references.
// FUNCTION: 0x009143D0
GFxMovieImageLoadTask::GFxMovieImageLoadTask(GRefCountBaseImpl* a, GRefCountBaseImpl* b, void* c, int d, int e) throw() : GFxLoaderTask(e, 0x20002) {
 if (a) a->AddRef();
 unk1C = a;
 if (b) b->AddRef();
 unk20 = b;
 if (c) (**(void (__thiscall ***)(void*))((char*)c + 8))(c);
 unk24 = c;
 unk28 = d;
 _ReadWriteBarrier();
 unk2C = 0;
}
