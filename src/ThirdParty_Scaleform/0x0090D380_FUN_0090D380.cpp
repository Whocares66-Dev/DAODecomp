#include <intrin.h>
struct Handler;
struct HandlerMethods { void* unk0; void (__fastcall *release)(Handler*, int); };
struct Handler { int pad[2]; HandlerMethods* methods; };
class GImageInfoBase { public: virtual ~GImageInfoBase() throw(); int pad[3]; };
class GTexture { public: class ChangeHandler { public: virtual void unused(); }; };
class GImageInfoBaseImpl : public GImageInfoBase, public GTexture::ChangeHandler { public: int unk14; virtual ~GImageInfoBaseImpl() throw(); };
class GImageInfo : public GImageInfoBaseImpl { public: Handler* handler; virtual ~GImageInfo() throw(); };
// Releases the associated handler and destroys the image information base.
// FUNCTION: 0x0090D380
GImageInfo::~GImageInfo() throw() { _ReadWriteBarrier(); if (handler) handler->methods->release(handler, 0); }
