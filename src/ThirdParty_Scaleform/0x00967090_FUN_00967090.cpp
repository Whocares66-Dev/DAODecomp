namespace GMemory { void __stdcall Free(void*); }
struct FUN_0097B320_t { int refs; void ReleasePair(); };
struct Action;
struct GFxMovieRoot { Action* InsertEmptyAction(int); };
struct Handler;
struct HandlerOps { void (__fastcall *addRef)(Handler*); void (__fastcall *release)(Handler*, int); };
struct Handler { int unk0, unk4; HandlerOps* ops; };
struct Action { int unk0, type; FUN_0097B320_t* pair; Handler* handler; int unk10; };
struct Movie { char pad0[0xa18]; GFxMovieRoot root; };
struct FUN_00967090_t { char pad0[0x9c]; Movie* movie; FUN_0097B320_t* FUN_0097DC20(); void FUN_00967090(Handler*, int); };
// Inserts an action and assigns its reference-counted pair and handler.
// FUNCTION: 0x00967090
void FUN_00967090_t::FUN_00967090(Handler* handler, int priority) {
 Movie* m = movie;
 Action* action = m->root.InsertEmptyAction(priority);
 if (action) {
  action->type = 1;
  FUN_0097B320_t* pair = FUN_0097DC20();
  if (pair) ++pair->refs;
  FUN_0097B320_t* old = action->pair;
  if (old && --old->refs <= 0) { old->ReleasePair(); GMemory::Free(old); }
  action->pair = pair;
  if (handler) handler->ops->addRef(handler);
  if (action->handler) action->handler->ops->release(action->handler, 0);
  action->handler = handler;
  action->unk10 = 0;
 }
}

