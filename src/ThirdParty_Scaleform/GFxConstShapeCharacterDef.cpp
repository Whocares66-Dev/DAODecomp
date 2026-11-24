#include "gfx/GRefCount.h"
#include "../../include/GFxConstShapeCharacterDef.h"

// From src/ThirdParty_Scaleform/0x009117E0_FUN_009117E0.cpp
// Loads and registers a shape resource.
// FUNCTION: 0x009117E0
void __stdcall GFxConstShapeCharacterDef::FUN_009117E0(Loader* loader, Tag* tag) {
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
 GFxConstShapeCharacterDef* shape = mem ? ::new(mem) GFxConstShapeCharacterDef : 0;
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
  if (rc->renderer) ((GRendererRefOps*)rc->renderer->pRefCountImpl)->Release(rc->renderer,0);
  rc->GFxState::~GFxState();
 }
 FUN_009105E0(log,"  bound rect:");
 stream = loader->current ? loader->current : &loader->stream;
 stream->FUN_00916750(shape->shape.rect);
 if (!loader->unk2e4) loader->owner->FUN_0091BB70(id,shape);
 if (shape) shape->Release();
}

// From src/ThirdParty_Scaleform/0x00948D20_FUN_00948D20.cpp
// Passes the argument's virtual result to the embedded shape at +0x10.
// FUNCTION: 0x00948D20
void GFxConstShapeCharacterDef::FUN_00948D20(Input* object)
{
    void* result = object->f15();
    shape.FUN_00947B00(result);
}

// From src/ThirdParty_Scaleform/0x0094C4F0_FUN_0094C4F0.cpp
// FUNCTION: 0x0094C4F0
void GFxConstShapeCharacterDef::vfunction13(int param, float value) {
    shape.FUN_0094A5E0(param, value);
}

// From src/ThirdParty_Scaleform/0x0094C510_FUN_0094C510.cpp
// FUNCTION: 0x0094C510
void GFxConstShapeCharacterDef::vfunction11(float param_1, GFxRenderConfig* param_2) {
    shape.FUN_0094AA90(param_1, param_2, DAT_00AE752C);
}


