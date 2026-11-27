// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxMovieClipLoader.h"
#include "gfx/GFxAsBroadcaster.h"

// FUNCTION: 0x009AEBB0 GASMovieClipLoader::GetObjectType
#pragma inline_depth(0)
GASObjectInterface::ObjectType
EmitGASMovieClipLoaderGetObjectType(const GASMovieClipLoader *p) {
  return p->GASMovieClipLoader::GetObjectType();
}
#pragma inline_depth()

// FUNCTION: 0x009BB410
void GASMovieClipLoader::NotifyOnLoadStart(GASEnvironment *penv,
                                           GFxASCharacter *target) {
  penv->Push(target);
  GASAsBroadcaster::BroadcastMessage(penv, this,
                                     penv->CreateConstString("onLoadStart"), 1,
                                     penv->GetTopIndex());
  penv->Drop1();
}

// FUNCTION: 0x009BB890
void GASMovieClipLoader::NotifyOnLoadComplete(GASEnvironment *penv,
                                              GFxASCharacter *target,
                                              int status) {
  penv->Push(status);
  penv->Push(target);
  GASAsBroadcaster::BroadcastMessage(penv, this,
                                     penv->CreateConstString("onLoadComplete"),
                                     2, penv->GetTopIndex());
  penv->Drop2();
}

// FUNCTION: 0x009BB960
void GASMovieClipLoader::NotifyOnLoadError(GASEnvironment *penv,
                                           GFxASCharacter *target,
                                           const char *errorCode, int status) {
  penv->Push(status);
  penv->Push(penv->CreateConstString(errorCode));
  penv->Push(target);
  GASAsBroadcaster::BroadcastMessage(penv, this,
                                     penv->CreateConstString("onLoadError"), 3,
                                     penv->GetTopIndex());
  penv->Drop3();
}
