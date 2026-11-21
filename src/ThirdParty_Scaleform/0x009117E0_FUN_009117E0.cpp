#include <intrin.h>
#include <stddef.h>
#include <new>
namespace GMemory { void* __stdcall Alloc(unsigned); }
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); };
class GFxState : public GRefCountBaseImpl { public: int pad[4]; virtual ~GFxState() throw() {} };
class GRenderer { public: int pad[2]; struct VTable { void* add; void (__fastcall *release)(GRenderer*, int); } *vt; };
class GFxRenderConfig : public GFxState { public: GRenderer* renderer; int pad[5]; GFxRenderConfig(void*,int,int) throw(); ~GFxRenderConfig() throw() { if(renderer) renderer->vt->release(renderer,0); } };
class GFxResource { public: virtual ~GFxResource() throw(); virtual void vfunction2(void*); virtual int vf08(); int refs, unk8, unkc; GFxResource() throw():refs(1),unk8(0),unkc(0x40000) { _ReadWriteBarrier(); } void Release(); };
class GFxConstShapeWithStyles { public: int unk0; float rect[4]; char pad[0x48]; GFxConstShapeWithStyles() throw(); void FUN_0094CC10(void*,int,int,int); };
class GFxConstShapeCharacterDef : public GFxResource { public:
 virtual ~GFxConstShapeCharacterDef() throw(); virtual int vf08();
 virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void vfunction11(float, GFxRenderConfig*);
 GFxConstShapeWithStyles shape;
};
struct ResourceKey { unsigned value; ResourceKey(unsigned v):value(v) {} ResourceKey(const ResourceKey& k):value(k.value) {} };
class ResourceTableOwner { public: void FUN_0091BB70(ResourceKey,GFxResource*); };
void __cdecl FUN_009105E0(char*,const char*,...);
class Stream { public: char pad[0x15]; char flag; char pad16[0x12]; int pos,end,base; unsigned char* data; void FUN_00915C40(int); void FUN_00916750(const float*); };
struct Config { char pad[0x14]; float value; bool flag; };
struct ConfigHolder { char pad[0x28]; Config* config; };
struct LoaderState { char pad[0x10]; ConfigHolder* holder; };
struct Loader { char pad[0x18]; LoaderState* state; char log[0xc]; ResourceTableOwner* owner; int unk2c; Stream stream; char pad68[0x2e4-0x68]; int unk2e4; char pad2e8[0x28]; Stream* current; };
struct Tag { int type, unk4, start, length; };
// Loads a shape resource from the stream and registers it.
// FUNCTION: 0x009117E0
void __stdcall FUN_009117E0(Loader* loader, Tag* tag) {
 Stream* stream = loader->current ? loader->current : &loader->stream;
 stream->flag = 0;
 if (stream->end - stream->pos < 2) stream->FUN_00915C40(2);
 int pos = stream->pos;
 unsigned short raw = (stream->data[pos+1] << 8) | stream->data[pos];
 stream->pos = pos + 2;
 ResourceKey id(raw);
 char* log = loader->log;
 FUN_009105E0(log,"  ShapeLoader: id = %d\n",id.value);
 void* mem = GMemory::Alloc(0x6c);
 GFxConstShapeCharacterDef* shape = mem ? new(mem) GFxConstShapeCharacterDef : 0;
 stream = loader->current ? loader->current : &loader->stream;
 int position = stream->base - stream->end + stream->pos;
 int remaining = tag->start + tag->length - position;
 int type = tag->type;
 shape->shape.FUN_0094CC10(loader,type,remaining,1);
 LoaderState* state = loader->state;
 ConfigHolder* holder = state->holder;
 Config* config = holder->config;
 if (config) {
  int storage[11];
  GFxRenderConfig* rc = (GFxRenderConfig*)storage;
  int flags = config->flag ? 16 : 0;
  rc->GFxRenderConfig::GFxRenderConfig((void*)flags,-1,-1);
  float value = config->value;
  shape->vfunction11(value,rc);
  if (rc->renderer) rc->renderer->vt->release(rc->renderer,0);
  rc->GFxState::~GFxState();
 }
 FUN_009105E0(log,"  bound rect:");
 stream = loader->current ? loader->current : &loader->stream;
 stream->FUN_00916750(shape->shape.rect);
 if (!loader->unk2e4) loader->owner->FUN_0091BB70(id,shape);
 if (shape) shape->Release();
}






