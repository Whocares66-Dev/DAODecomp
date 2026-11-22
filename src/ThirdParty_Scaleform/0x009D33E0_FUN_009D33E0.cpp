struct Helper;

struct GMatrix2D {
    float m[6];
    GMatrix2D& Prepend(const GMatrix2D&);
};

struct Renderer {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void SetMatrix(const GMatrix2D&);
};

struct ContextData {
    int pad[5];
    Renderer* renderer;
    int pad18[2];
    float scale;
};

struct Context {
    ContextData* data;
    char pad04[28];
    float scale;
};

struct State {
    int pad[83];
    int helperIndex;
    void FUN_009D4E40(Context*, Helper*, GMatrix2D*);
};

struct Helper {
    char pad[0x28];
};

struct FUN_009D09B0_Object {
    char pad[0x28];
    void FUN_009D09B0(Context*,State*,int,int,int,float,int,bool);
};

struct Item {
    char pad[0x54];
    void FUN_009D1CD0(Context*,void*,GMatrix2D*,float,float,bool,bool,bool);
};

struct Batch {
    unsigned count, count2;
    int a,b,index;
};

struct Data {
    State* states;
};

struct Arg {
    Context* context;
    Helper* helpers;
    char* items;
    GMatrix2D matrix;
    char pad24[0x18];
    float alpha;
    float value;
    int mode;
    int enabled;
};

struct Object {
    char pad0[8];
    float f8,fc,scale;
    char pad14;
    bool multi;
    char pad16;
    bool flag;
    char pad18[4];
    FUN_009D09B0_Object* objects;
    unsigned objectCount;
    char pad24[4];
    Item* items;
    unsigned itemCount;
    char pad30[4];
    struct StateSet {
    int values[4];
    void FUN_009E3560(Renderer*,void*);
    } state;
    int current;
    char pad48[4];
    Batch* batches;
    unsigned batchCount;
    char pad54[12];
    Data* data;
    int* extra;
};

typedef void (__thiscall *Call1)(Renderer*,void*);
typedef void (__thiscall *Call4)(Renderer*,int,int,int,void*);

// Draws the batches    using their associated rendering state.
// FUNCTION: 0x009D33E0
void __fastcall FUN_009D33E0(Object* self, void*, Arg* arg, bool finalFlag) {
    Renderer* __restrict r=arg->context->data->renderer;
    GMatrix2D matrix;
    matrix.m[0]=arg->matrix.m[0];
    matrix.m[1]=arg->matrix.m[1];
    matrix.m[2]=arg->matrix.m[2];
    matrix.m[3]=arg->matrix.m[3];
    matrix.m[4]=arg->matrix.m[4];
    matrix.m[5]=arg->matrix.m[5];
    float scale=self->scale;
    GMatrix2D scaling={{scale,0,0,0,scale,0}};
    matrix.Prepend(scaling);
    ((Call1)(*(void***)r)[9])(r,(char*)arg+0x24);
    bool alpha = false;
    if (arg->mode > 2)
        alpha = true;
    if (!alpha && arg->alpha < 0.996999979019165)
        alpha = true;
    float offset=5.0/arg->context->scale;
    bool dirty=true;
    unsigned i=0;
    unsigned objectIndex=0,itemIndex=0;
    unsigned j;
    for (; i < self->batchCount; ++i) {

        if (self->batches[i].index!=-1) {
            State* state=&self->data->states[self->batches[i].index];
            state->FUN_009D4E40(arg->context,&arg->helpers[state->helperIndex],&matrix);
            dirty=true;
        } else {
            if (dirty) {
                struct { int* p; char flag; } local={&self->current,0};
                if (self->state.values[0]) self->state.FUN_009E3560(r,&local);
                else if (r==(Renderer*)self->current) ((Call4)(*(void***)r)[14])(r,0,0,0,&local);
                ((Call1)(*(void***)r)[7])(r,&matrix);
                dirty=false;
            }
            int extra = 0;
            if (self->extra)
                extra = *self->extra;
            for (j=0;j<self->batches[i].count && objectIndex<self->objectCount;++j,++objectIndex)
                self->objects[objectIndex].FUN_009D09B0(
                    arg->context, arg->enabled ? (State*)arg->helpers : 0, arg->enabled,
                    self->batches[i].a, self->batches[i].b, self->scale, extra, self->multi);
            if (self->batches[i].count2) {

                scaling.m[0]=matrix.m[0];
                scaling.m[1]=matrix.m[1];
                scaling.m[3]=matrix.m[3];
                scaling.m[4]=matrix.m[4];
                scaling.m[2]=(volatile float&)matrix.m[2]+offset;
                scaling.m[5]=matrix.m[5]+offset;
                r->SetMatrix(scaling);
                const bool flag = self->flag || arg->value>0.0f;
                for (j=0;j<self->batches[i].count2 && itemIndex<self->itemCount;++j,++itemIndex) {
                    self->items[itemIndex].FUN_009D1CD0(
                        arg->context, arg->items + *(int*)&self->items[itemIndex] * 0x18,
                        &arg->matrix, self->fc, self->f8, flag, alpha, finalFlag);
                }
                dirty=true;
            }
        }
    }
    ((Call4)(*(void***)r)[14])(r,0,0,0,0);
    ((Call4)(*(void***)r)[15])(r,0,0,0,0);
}
