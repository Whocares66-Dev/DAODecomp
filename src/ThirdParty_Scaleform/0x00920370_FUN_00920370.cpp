#include <intrin.h>
#include <string.h>
struct Node { int pad[3]; int refs; void FUN_009802B0(); };
__forceinline void Release(Node* node) { --node->refs; _ReadWriteBarrier(); int* refs = &node->refs; if (*refs == 0) node->FUN_009802B0(); }
struct Manager { Node* FUN_00980310(const char*, unsigned, int); };
struct ContextInner { char pad[0x22c]; Manager manager; };
struct Context { char pad[0x10]; ContextInner inner; };
struct Argument { Context* context; };
struct ScaleformObject {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
 virtual bool invoke(Argument*, Node**, int);
 bool FUN_00920370(Argument*, const char*, int);
};
// Interns a string, forwards it to a virtual method, and releases it.
// FUNCTION: 0x00920370
bool ScaleformObject::FUN_00920370(Argument* arg, const char* text, int value) {
 ContextInner* inner = &arg->context->inner;
 unsigned length = strlen(text);
 Node* node = inner->manager.FUN_00980310(text, length, 0);
 ++node->refs;
 bool result = invoke(arg, &node, value);
 Release(node);
 return result;
}




