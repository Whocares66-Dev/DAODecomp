struct GMatrix2D { float m[8]; void SetIdentity(); };
struct Value { int v; Value() {} Value(int x) : v(x) {} Value(const Value& x) : v(x.v) {} };
struct Renderer {
 virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54(); virtual void v58(Value); virtual void v5c(Value*);
};
struct ContextData { int pad[5]; Renderer* renderer; };
struct Context { ContextData* data; };
struct State {
 char active; int value;
 void FUN_009D0350(Value*, Context*, float, int);
 void FUN_009D06B0(Context*, float, int);
};
// Dispatches a stored value or constructs one before dispatch.
// FUNCTION: 0x009D06B0
void State::FUN_009D06B0(Context* context, float f, int n) {
 Renderer* r = context->data->renderer;
 if (!active) { Value v(value); r->v58(v); return; }
 struct { Value v; GMatrix2D matrix; } local; local.matrix.SetIdentity();
 local.v.v = 0;
 FUN_009D0350(&local.v, context, f, n);
 if (local.v.v) r->v5c(&local.v);
}


