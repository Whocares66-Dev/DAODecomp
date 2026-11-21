struct Context { char pad[0x78]; int unk78; };
struct Value { unsigned char type; int pad[3]; double FUN_00983A20(Context*); void FUN_00983360(); };
struct ScaleformObject { bool FUN_00920370(int*, const char*, Value*); };
struct GMatrix2D { float v[6]; void SetIdentity(); };
struct Outer { char pad[16]; ScaleformObject obj; GMatrix2D* FUN_009C4CB0(GMatrix2D*, Context*); };
// Reads matrix components from an object, using identity defaults.
// FUNCTION: 0x009C4CB0
GMatrix2D* Outer::FUN_009C4CB0(GMatrix2D* m, Context* ctx) {
 m->SetIdentity();
 Value v; v.type=0;
 if(obj.FUN_00920370(&ctx->unk78,"a",&v)) m->v[0]=(float)v.FUN_00983A20(ctx); else m->v[0]=1.0f;
 if(obj.FUN_00920370(&ctx->unk78,"b",&v)) m->v[3]=(float)v.FUN_00983A20(ctx); else m->v[3]=0.0f;
 if(obj.FUN_00920370(&ctx->unk78,"c",&v)) m->v[1]=(float)v.FUN_00983A20(ctx); else m->v[1]=0.0f;
 if(obj.FUN_00920370(&ctx->unk78,"d",&v)) m->v[4]=(float)v.FUN_00983A20(ctx); else m->v[4]=1.0f;
 if(obj.FUN_00920370(&ctx->unk78,"tx",&v)) m->v[2]=(float)v.FUN_00983A20(ctx); else m->v[2]=0.0f;
 if(obj.FUN_00920370(&ctx->unk78,"ty",&v)) m->v[5]=(float)v.FUN_00983A20(ctx); else m->v[5]=0.0f;
 if(v.type>=5) v.FUN_00983360();
 return m;
}

