namespace GMemory { void __stdcall Free(void*); }
struct RefThing { int* FUN_00419080(); };
template<class T> struct GArrayDataBase {
 T* data; unsigned size, capacity; void Resize(unsigned);
 __forceinline void PushBack(const T& v) { unsigned n = size + 1; Resize(n); data[n-1] = v; }
};
struct Entry { int* ref; RefThing* value; };
struct ArrayEntry {
 Entry* data; unsigned size, capacity; void FUN_00924580(unsigned);
 __forceinline void Append(int* ref, RefThing* value) {
 unsigned n = size + 1; FUN_00924580(n);
 Entry* e = &data[n-1];
 if(ref) ++*ref;
 int* old=e->ref; if(old && --*old == 0) GMemory::Free(old);
 e->ref=ref; e->value=value;
 }
};
struct ScaleformObject {
 int pad[12]; ArrayEntry entries; GArrayDataBase<int> keys;
 void FUN_00937A90(); void FUN_00937BC0(RefThing*,int);
};
// Adds a key and associated reference when the key is absent.
// FUNCTION: 0x00937BC0
void ScaleformObject::FUN_00937BC0(RefThing* value,int key) {
 FUN_00937A90();
 for(unsigned i=0;i<keys.size;++i) if(keys.data[i]==key) return;
 keys.PushBack(key);
 int* ref=value ? value->FUN_00419080() : 0;
 entries.Append(ref,value);
 if(ref && --*ref==0) GMemory::Free(ref);
}
