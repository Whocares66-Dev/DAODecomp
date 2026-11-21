struct TreeNode { TreeNode* left; TreeNode* parent; TreeNode* right; int unkC, unk10, unk14; unsigned char color, isNil; };
#include "Gff4/TemplateView.h"
namespace std {
template<class A, class B> struct pair { A first; B second; };
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    wstring(const wstring& s) throw();
    ~wstring();
};
template<class T> struct _Tree {
    TreeNode* _Buynode();
    int unk0;
    TreeNode* head;
    unsigned size;
    __forceinline _Tree() { head = _Buynode(); head->isNil = 1; head->parent = head; head->left = head; head->right = head; size = 0; }
};
template<class K, class V> struct map : _Tree<K> {
    K defaultKey; V defaultBlendCurve;
    __forceinline map() : defaultBlendCurve(0) {}
    ~map();
    void FUN_00A69330(void* a, void* b);
};
}

class Resources {
public:
    void* resource;
    Resources();
    ~Resources() { Release(); }
    static Resources Find(void* name, unsigned int type);
    Resources& operator=(const Resources& other);
    void Release();
    int Size();
    void* Data();
};

namespace Gff4 {
class ImageView;
class StructReader {
public:
    ImageView* image;
    unsigned imageSize, typeIndex;
    char* dataPtr;
    TemplateView* GetTemplateView(void* out);
    void* ReadList(void* field, void* valueRef);
    void* ReadStringPtr(void* field, void* defaultValue);
    void* MakeListReader(void* valueRef, void* result);
};
class ListReader {
public:
    void* dataPtr;
    unsigned image, imageSize, typeIndex;
    StructReader GetStructElement(unsigned int index);
};
class ImageView {
public:
    void* data;
    int size;
    void* GetRootStructReader(void* out);
};
}

extern int DAT_00AF046C;

class AnimTbi {
public:
    int refCount;
    std::wstring name;
    std::map<std::pair<const wchar_t*, const wchar_t*>, void*> blendCurves;
    Resources file;
    AnimTbi(const std::wstring& n);
};

// FUNCTION: 0x00A69460
AnimTbi::AnimTbi(const std::wstring& n)
    : refCount(0), name(n)
{
    file = Resources::Find((void*)&n, DAT_00AF046C);
    if (file.resource != 0) {
        Gff4::ImageView iv;
        int sz = file.Size();
        void* d = file.Data();
        iv.data = d;
        iv.size = sz;
        Gff4::ListReader list;
        // The template-view buffer is reused for the insertion result.
        Gff4::TemplateView tv;
        {
            Gff4::StructReader sr;
            Gff4::StructReader* rd = (Gff4::StructReader*)iv.GetRootStructReader(&sr);
            void* fld = rd->GetTemplateView(&tv)->FindFieldById(0xfc2);
            rd->ReadList(&list, fld);
        }
        unsigned count = list.dataPtr ? *(unsigned*)list.dataPtr : 0;
        unsigned i = 0;
        if (i < count) {
            void* s1 = 0;
            void* s2 = 0;
            do {
                Gff4::StructReader el = list.GetStructElement(i);
                Gff4::TemplateView tv1, tv2, tv3;
                void* f1 = el.GetTemplateView(&tv1)->FindFieldById(0xfbf);
                void* n1 = el.ReadStringPtr(f1, &s1);
                void* f2 = el.GetTemplateView(&tv2)->FindFieldById(0xfc0);
                void* n2 = el.ReadStringPtr(f2, &s2);
                void* f3 = el.GetTemplateView(&tv3)->FindFieldById(0xfc1);
                int lr[2];
                el.MakeListReader(lr, f3);
                if (lr[0] != 0 && lr[1] != -1 && *(int*)(lr[1] + lr[0]) == 8) {
                    std::pair<std::pair<const wchar_t*, const wchar_t*>, void*> entry;
                    entry.second = (void*)(lr[1] + lr[0] + 4);
                    entry.first.first = (const wchar_t*)n1;
                    entry.first.second = (const wchar_t*)n2;
                    blendCurves.FUN_00A69330(&tv, &entry);
                }
            } while (++i < count);
        }
    }
}
