#include "GFxResource.h"
#include "GRefCountBaseImpl.h"
#include <string.h>

template<class T> struct StackValue { T value; };
template<class T> __forceinline StackValue<T> Stack(T value) { StackValue<T> r = {value}; return r; }
class GLock { public: void Lock(); void Unlock(); };
namespace GMemory { void __stdcall Free(void*); }
struct Key { unsigned value; Key(const Key& k) : value(k.value) {} };
struct Entry { GFxResource* resource; unsigned value; };
struct ImportEntry { char* name; Key key; unsigned unk8; };
struct ImportList { ImportEntry* entries; unsigned count; unsigned unk8; char* name; };
struct ResourceArray { GFxResource** entries; unsigned count; void FUN_00918730(unsigned); };
struct BindingArray {
    volatile unsigned count; Entry* entries; int unk8[5]; volatile unsigned char unk1C;
    void FUN_0091D7F0(Entry*, unsigned);
    void FUN_0091D8C0(unsigned, const Entry*);
};
extern bool __fastcall FUN_0091AB00(GFxResource*, StackValue<Entry*>, StackValue<ImportEntry*>);
extern bool __fastcall FUN_0091B9A0(void*, Key, StackValue<Entry*>, StackValue<const char*>);
extern void __cdecl FUN_0090C4A0(void*, const char*, ...);
extern int __stdcall FUN_0090F000(const char*, const char*);
extern void* __fastcall FUN_0090FCC0(void*, StackValue<void*>);
extern void __fastcall FUN_0091D8C0(void*, unsigned, unsigned, const Entry*);

__forceinline void AddRef(GFxResource* p) { ((GRefCountBaseImpl*)p)->AddRef(); }
template<unsigned Offset> __forceinline void Append(void* owner, GFxResource* resource) {
    if (resource) AddRef(resource);
    ResourceArray* a = (ResourceArray*)((char*)owner + Offset);
    unsigned n = a->count + 1;
    a->FUN_00918730(n);
    GFxResource** slot = a->entries + n - 1;
    if (resource) AddRef(resource);
    if (*slot) (*slot)->Release();
    *slot = resource;
    if (resource) resource->Release();
}
__forceinline void ReadBinding(Entry& result, BindingArray* bindings, unsigned index) {
    result.resource = 0; result.value = 0;
                        if (bindings->unk1C && index < bindings->count) {
                            Entry* entry = bindings->entries + index;
                            if (entry->resource) {
                                AddRef(entry->resource);
                                if (result.resource) result.resource->Release();
                            }
                            result = *entry;
                        } else bindings->FUN_0091D7F0(&result,index);
}
__forceinline void* ReadPointer(void* p, unsigned offset) { return *(void**)((char*)p + offset); }
struct ListIterator { void* node; void* list; };
__forceinline StackValue<void**> FontList(void* movie) {
    void* list = (char*)ReadPointer(ReadPointer(movie,0x10),0x1c)+0xb0;
    return Stack((void**)list);
}
struct Font {
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual unsigned vf34(); virtual const char* vf38();
    int unk4[6]; unsigned flags;
};
struct FontNode { int unk0; Font* font; unsigned index; FontNode* next; };

// Resolves movie imports, retains referenced movies, and binds matching fonts.
// FUNCTION: 0x0091BC80
void __fastcall FUN_0091BC80(void* self, void*, ImportList* list, GFxResource* resource, void* context, char flag) {
    bool imported = false;
    struct { union { unsigned count; Entry binding; }; void* lowerName; Entry lookup; } local;
    local.count = 0;
    unsigned initialCount = ((volatile ImportList*)list)->count;
    if (initialCount > local.count) {
        unsigned offset = 0;
        do {
            ImportEntry* entry = (ImportEntry*)((char*)list->entries + offset);
            Entry& result = local.lookup;
            result.resource = 0;
            result.value = 0;
            if (!FUN_0091AB00(resource,Stack(&result),Stack(entry))) {
                void* log = ReadPointer(context,0x14);
                if (log) FUN_0090C4A0((char*)log+0x14,"Import error: GFxResource '%s' is not exported from movie '%s'\n",entry->name+0xc,list->name+0xc);
            } else {
                imported = FUN_0091B9A0(self,entry->key,Stack(&result),Stack((const char*)entry->name+0xc));
            }
            if (result.resource) result.resource->Release();
            offset += 12;
            ++local.count;
        } while (local.count < list->count);
        if (imported) {
            if (flag) return;
            ((GLock*)((char*)self+0x4c))->Lock();
            Append<0x40>(self, resource);
            ((GLock*)((char*)self+0x4c))->Unlock();
        }
    }
    if (flag) return;
    flag = 0;
    FUN_0090FCC0(&list->name,Stack((void*)&local.lowerName));
    if (strstr((char*)local.lowerName+0xc,"_glyphs")) {
        flag = 1;
        Append<0x48>(context,resource);
    }
    FontNode* current = (FontNode*)*FontList(self).value;
    FontNode* importedFonts = (FontNode*)*FontList(ReadPointer(resource,0x1c)).value;
    for (; current; current = current->next) {
        Font* font = current->font;
        if (!font->vf34() || flag) {
            for (FontNode* other = importedFonts; other; other = other->next) {
                Font* otherFont = other->font;
                if (otherFont->vf34() > 0) {
                    unsigned flags = otherFont->flags & 0x303;
                    const char* name = otherFont->vf38();
                    unsigned mask = (flags & 0x300) ? 0x300 : 0;
                    mask |= flags & 0x10;
                    mask |= 3;
                    if ((font->flags & mask) == (flags & 0x313) && !FUN_0090F000(font->vf38(),name)) {
                        BindingArray* bindings = (BindingArray*)((char*)ReadPointer(resource,0x1c)+0x1c);
                        unsigned index = other->index;
                        Entry& result = local.binding;
                        ReadBinding(result, bindings, index);
                        if (result.resource) {
                            ((BindingArray*)((char*)self+0x1c))->FUN_0091D8C0(current->index,&result);
                            if (result.resource) result.resource->Release();
                        }
                        break;
                    }
                }
            }
        }
    }
    void* stringData = local.lowerName;
    switch (InterlockedExchangeAdd((LONG*)((char*)stringData+8),-1)) {
    case 1: GMemory::Free(stringData); break;
    }
}
