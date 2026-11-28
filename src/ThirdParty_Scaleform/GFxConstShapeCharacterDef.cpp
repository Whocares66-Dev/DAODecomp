#include "gfx/GRefCount.h"
#include "GFxConstShapeCharacterDef.h"
#include "GFxConstShapeCharacterDef.h" // verified class header (tools/adopt.py)
#include <windows.h>
#include "GFxResource.h"

#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#undef _interlockedbittestandreset
#undef _interlockedbittestandset

// The standalone resource header describes a different resource layout.
namespace StandaloneResource {}

// Forwards to the embedded shape's virtual slot 16.

// From src/ThirdParty_Scaleform/0x009117E0_FUN_009117E0.cpp
// Loads and registers a shape resource.

// FUNCTION: 0x009117E0
void __stdcall GFxConstShapeCharacterDef::FUN_009117E0(Loader *loader,
                                                       Tag *tag) {
  Stream *stream = loader->current ? loader->current : &loader->stream;
  stream->flag = 0;
  if (stream->end - stream->pos < 2)
    stream->FUN_00915C40(2);
  int pos = stream->pos;
  unsigned short raw = (stream->data[pos + 1] << 8) | stream->data[pos];
  stream->pos = pos + 2;
  ResourceKey id(raw);
  char *log = loader->log;
  FUN_009105E0(log, "  ShapeLoader: id = %d\n", id.value);
  void *mem = GMemory::Alloc(0x6c);
  GFxConstShapeCharacterDef *shape =
      mem ? ::new (mem) GFxConstShapeCharacterDef : 0;
  stream = loader->current ? loader->current : &loader->stream;
  int position = stream->base - stream->end + stream->pos;
  int remaining = tag->start + tag->length - position;
  int type = tag->type;
  shape->shape.FUN_0094CC10(loader, type, remaining, 1);
  LoaderState *state = loader->state;
  ConfigHolder *holder = state->holder;
  Config *config = holder->config;
  if (config) {
    int flags = config->flag ? 16 : 0;
    int storage[11];
    GFxRenderConfig *rc = (GFxRenderConfig *)storage;
    rc->GFxRenderConfig::GFxRenderConfig(flags, -1, -1);
    float value = config->value;
    shape->vfunction11(value, rc);
    if (rc->GetRenderer())
      rc->GetRenderer()->Release();
    rc->GFxState::~GFxState();
  }
  FUN_009105E0(log, "  bound rect:");
  stream = loader->current ? loader->current : &loader->stream;
  stream->FUN_00916750(&shape->shape.Bound.Left);
  if (!loader->unk2e4)
    loader->owner->FUN_0091BB70(id, shape);
  if (shape)
    shape->Release();
}

// From src/ThirdParty_Scaleform/0x00948D20_FUN_00948D20.cpp
// Passes the argument's virtual result to the embedded shape at +0x10.
// FUNCTION: 0x00948D20
void GFxConstShapeCharacterDef::FUN_00948D20(Input *object) {
  void *result = object->f15();
  shape.FUN_00947B00(result);
}

// From src/ThirdParty_Scaleform/0x0094C4F0_FUN_0094C4F0.cpp
// FUNCTION: 0x0094C4F0
void GFxConstShapeCharacterDef::vfunction13(int param, float value) {
  shape.FUN_0094A5E0(param, value);
}

// From src/ThirdParty_Scaleform/0x0094C510_FUN_0094C510.cpp
// FUNCTION: 0x0094C510
void GFxConstShapeCharacterDef::vfunction11(float param_1,
                                            GFxRenderConfig *param_2) {
  shape.FUN_0094AA90(param_1, param_2, DAT_00AE752C);
}

// From src/ThirdParty_Scaleform/0x00918370_FUN_00918370.cpp
// FUNCTION: 0x00918370
GRectF GFxConstShapeCharacterDef::GetBoundsLocal() const { return shape.Bound; }

// From src/ThirdParty_Scaleform/0x00945EB0_FUN_00945EB0.cpp
// FUNCTION: 0x00945EB0
void GFxConstShapeCharacterDef::f17() { shape.GetPathsIterator(); }

// From src/ThirdParty_Scaleform/0x00910940_FUN_00910940.cpp
// FUNCTION: 0x00910940
void GFxConstShapeCharacterDef::f18() {
  typedef void(__thiscall * ShapeMethod)(GFxConstShapeWithStyles *);
  ShapeMethod *methods = *reinterpret_cast<ShapeMethod **>(&shape);
  methods[16](&shape);
}

// Inlined into the deleting destructor 0x00910970: the shape member.
GFxConstShapeCharacterDef::~GFxConstShapeCharacterDef() throw() {}
