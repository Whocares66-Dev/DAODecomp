struct Result { float a,b,c,d,e,f,g,h,i,j,k,l,m; bool n,o,p,q,r,s; };
struct ScaleformObject { char pad[12]; float scale; int x,y; float a,b,c,d; void FUN_009ECEA0(Result* out); };
// Computes dimensions, ratios, and flags for the supplied result.
// FUNCTION: 0x009ECEA0
void ScaleformObject::FUN_009ECEA0(Result* out) {
 out->a=a; out->b=b;
 if(out->a<0.0f) out->a=0.0f;
 if(out->b<0.0f) out->b=0.0f;
 out->d=c+out->a; out->e=d+out->b;
 out->h=out->d == 0.0f ? 1.0f : out->a/out->d;
 out->i=out->e == 0.0f ? 1.0f : out->b/out->e;
 out->j=scale*out->a; out->k=out->b*scale; out->l=scale*out->d; out->m=out->e*scale;
 out->f=(out->e+out->d)*0.5; out->c=(out->b+out->a)*0.5;
 out->n=out->a>0.0f; out->o=out->b>0.0f; out->p=c>0.0f; out->q=d>0.0f;
 out->r=out->n || out->o || x!=y;
 out->s=out->e>out->d;
 if(out->s) out->g=out->d/out->e; else out->g=out->e/out->d;
}

