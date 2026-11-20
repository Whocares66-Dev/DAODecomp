class GASObject {
public:
 virtual void vf0();
 virtual void vf4();
 virtual void vf8();
 virtual bool vfC(void*, GASObject*);
 int pad4[4];
 GASObject* next;
 bool FUN_0099B640(void*, GASObject*, bool);
};
// Walks the linked object chain, testing identity or a virtual predicate.
// FUNCTION: 0x0099B640
bool GASObject::FUN_0099B640(void* a, GASObject* b, bool test)
{
 GASObject* p = (GASObject*)((char*)this - 0x10);
 while (p) {
  if (test) {
   if (p->vfC(a, b)) return true;
  } else if (p == b) return true;
  p = p->next;
 }
 return false;
}
