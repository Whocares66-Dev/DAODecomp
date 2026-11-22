#include <string.h>
struct Event { int text[256]; int name[16]; };
struct Listener { void FUN_00442700(Event*); };
struct List { int unk0; Listener** first; Listener** last; char padC[0x2c]; Listener* single; int depth; };
struct Data { char pad0[0x46c]; char text[1024]; char name[64]; };
struct Manager { virtual void v0(); virtual void v1(int,int); char pad4[0x2c]; List list; List* alternate; int state; int unk78; Data* data; void FUN_00433B10(int,int,int,char*); };
struct Item { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(int); virtual int v9(); virtual void v10(); virtual int v11(); };
struct Collection { int unk0; Item** items; unsigned FUN_00433250(); };
struct Global { char pad[0x48]; Collection collection; };
extern Global* DAT_00C1DA20;
struct Service { virtual void v0(); virtual void v1(); virtual int v2(); };
Service* FUN_0041E850();
struct FUN_00434B90_Class { int unk0; Manager* manager; void FUN_00434B90(); };
// Processes connection states and notifies listeners.
// FUNCTION: 0x00434B90
void FUN_00434B90_Class::FUN_00434B90() {
 bool ok = true; Collection* c = &DAT_00C1DA20->collection; unsigned i=0;
 while (ok && i < c->FUN_00433250()) { Item* item=c->items[i]; int state=item->v9(); if(state==5) { Manager* m=manager; int x=item->v11(); m->FUN_00433B10(x,2,5,""); return; } ok=state==3 || state==4; if(!ok) item->v8(FUN_0041E850()->v2()); ++i; }
 if (!ok) return;
 manager->state=5; manager->v1(17,0);
 char* src=manager->data->text;
 if(*src) { Event e; char* name=manager->data->name; strncpy((char*)e.text,src,1024); if(name) strncpy((char*)e.name,name,64); else ((char*)e.name)[0]=0; Manager* m=manager; List* l; if(m->alternate) l=m->alternate; else l=&m->list; Listener** p=l->first; Listener** end=l->last; ++l->depth; for(;p!=end;++p) if(*p) (*p)->FUN_00442700(&e); if(l->single) l->single->FUN_00442700(&e); --l->depth; }
 else { List* l=manager->alternate; if(!l) l=&manager->list; Listener** p=l->first; Listener** end=l->last; ++l->depth; for(;p!=end;++p) if(*p) (*p)->FUN_00442700(0); if(l->single) l->single->FUN_00442700(0); --l->depth; }
}




