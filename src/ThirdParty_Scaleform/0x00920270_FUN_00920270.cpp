#include <string.h>
struct Node { int pad[3]; int refs; void FUN_009802B0(); };
struct Pool { Node* FUN_00980310(const char*, unsigned, int); };
struct SubContext { int pad[0x22c/4]; Pool pool; };
struct Context { int pad[4]; SubContext sub; };
struct Arg { Context* context; };
struct Object {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
 virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
 virtual bool v12(Arg*, Node**, int, bool*);
 bool FUN_00920270(Arg*, const char*, int);
};
// Interns a string and forwards it to the virtual operation.
// FUNCTION: 0x00920270
bool Object::FUN_00920270(Arg* arg, const char* text, int value) {
 bool flag = false;
 SubContext* sub = &arg->context->sub;
 Node* node = sub->pool.FUN_00980310(text, strlen(text), 0);
 ++node->refs;
 bool result = v12(arg, &node, value, &flag);
 Node* saved = node;
 --saved->refs;
 if (*(&saved->refs) == 0) saved->FUN_009802B0();
 return result;
}


