#include <windows.h>
namespace std {
struct wstring {
    int unk0;
    union { wchar_t* ptr; wchar_t buf[8]; } storage;
    unsigned int size, capacity;
    wstring(); ~wstring();
    const wchar_t* c_str() const { const wchar_t* p = storage.ptr; if (capacity < 8) p = storage.buf; return p; }
};
}
namespace Gff4 {
class StructReader {
public:
    unsigned int a,b,c,d;
    void* ReadListById(void*, unsigned int);
};
class ListReader {
public:
    unsigned int* dataPtr; unsigned int pad[3];
    StructReader GetStructElement(unsigned int);
};
class ImageView {
public:
    void* data; unsigned int size;
    void* GetRootStructReader(void*);
};
}
class Resources {
public:
    void* resource;
    void* Data(); int Size(); void Release();
    ~Resources() { Release(); }
    Resources& operator=(const Resources&);
    static Resources Find(void*, unsigned int);
};
class C2DASource {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual bool GetStringByRowId(unsigned int, unsigned int, std::wstring*);
};
__forceinline bool GetString(C2DASource* table, unsigned short row, std::wstring* name) { return table->GetStringByRowId(row, 0xfd8403d5, name); }
class GdaStore { public: C2DASource* FindTable(unsigned int); };
extern unsigned int DAT_00AF046C;
struct CRules { int pad0; GdaStore* gdaStore; };
extern CRules* g_rules;
class CResGFF { public: unsigned int ReadFieldDWORD(void*, const char*, int*, unsigned int); };
namespace ECBase { class ECString { public: static void __cdecl Format(void*, const unsigned short*, ...); }; }
template<class T> class FixedArray {
public:
    T* data; unsigned int count;
    void Resize(unsigned int);
    T& operator[](unsigned int i);
};
extern unsigned int DAT_00C36E90;
template<class T> __forceinline T& FixedArray<T>::operator[](unsigned int i) {
    if (i >= count) return (T&)DAT_00C36E90; return data[i];
}
namespace Pathfinding {
class AreaGridEntry { public:
    int unk0, unk4, unk8;
    AreaGridEntry(Gff4::StructReader, bool, const wchar_t*);
};
}
class CCPlaceable {
public:
    char pad0[0x4F0]; unsigned short appearance;
    char pad1[0x690-0x4F2]; FixedArray<unsigned int> walkPatches;
    char pad2[0x6B8-0x698]; Resources resources;
    bool LoadWalkPatches(CResGFF*, void*);
};
// FUNCTION: 0x007500E0
bool CCPlaceable::LoadWalkPatches(CResGFF* gff, void* ref)
{
    int success = 0;
    unsigned int appearanceId = gff->ReadFieldDWORD(ref, "Appearance", &success, 0);
    std::wstring name;
    C2DASource* table = g_rules->gdaStore->FindTable(0x5d);
    if (GetString(table, appearance, &name)) {
        std::wstring filename;
        ECBase::ECString::Format(&filename, (const unsigned short*)L"%ls_%ld.pwk", name.c_str(), appearanceId);
        resources = Resources::Find(&filename, DAT_00AF046C);
        if (resources.resource) {
            unsigned int sz = resources.Size();
            Gff4::ImageView view;
            view.data = resources.Data();
            view.size = sz;
            if (view.data && sz > 0x1c && ((unsigned int*)view.data)[0] == 0x20464647 && ((unsigned int*)view.data)[1] == 0x302e3456) {
                Gff4::StructReader sr;
                view.GetRootStructReader(&sr);
                Gff4::ListReader lr;
                sr.ReadListById(&lr, 0xbc8);
                unsigned int n = lr.dataPtr ? *lr.dataPtr : 0;
                walkPatches.Resize(n);
                for (unsigned int i = 0; i < n; ++i) {
                    Gff4::StructReader el = lr.GetStructElement(i);
                    walkPatches[i] = (unsigned int)new Pathfinding::AreaGridEntry(el, false, filename.c_str());
                }
            }
        }
    }
    return false;
}
