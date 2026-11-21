struct Object;
struct RefOps { void (__fastcall *add)(Object*); void (__fastcall *release)(Object*, int); };
struct Matrix { int v[8]; };
struct Color { float v[6]; };
struct Object {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual int v4(); virtual void v5(); virtual void v6(); virtual void v7(int); virtual void v8(int); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
 int unk4; RefOps* ops; int padC[3]; int key; int unk1C; float value; int unk24; Matrix matrix; Color color; int unk60[2]; short unk68;
};
struct Params { Matrix matrix; Color color; int unk38; float value; int key; int unk44; short unk48; char hasColor; char hasMatrix; int unk4C; };
struct Entry { unsigned flags; Object* object; };
class Container { public: Entry* entries; unsigned count; int FUN_009DABB0(int); void FUN_009DB470(Params*,Object*,int); void FUN_009DB570(Params*,Object*); };
// Replaces a matching entry and transfers its visual properties.
// FUNCTION: 0x009DB570
void Container::FUN_009DB570(Params* p, Object* obj) {
 int key=p->key;
 unsigned i=FUN_009DABB0(key);
 if(i>=count) { FUN_009DB470(p,obj,1); return; }
 if(entries[i].object->key!=key) { FUN_009DB470(p,obj,1); return; }
 Entry* e=&entries[i];
 if(e->object) e->object->ops->add(e->object);
 Object* old=e->object;
 obj->key=key;
 obj->v25();
 e->flags &= ~2;
 obj->ops->add(obj);
 if(e->object) e->object->ops->release(e->object,0);
 e->object=obj;
 obj->matrix=p->hasMatrix ? p->matrix : old->matrix;
 obj->v1();
 Color* c=p->hasColor ? &p->color : &old->color;
 for(int j=0;j<6;++j) obj->color.v[j]=c->v[j];
 int x=p->unk38; if(!x) x=old->v4(); obj->v7(x);
 obj->value=p->value; obj->unk68=p->unk48;
 if(p->unk4C) obj->v8(p->unk4C);
 if(old) old->ops->release(old,0);
}

