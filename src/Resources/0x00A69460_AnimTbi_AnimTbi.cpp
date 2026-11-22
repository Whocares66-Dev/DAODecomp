// Keep the Windows SDK and VC8 intrinsic declarations separate.
#define _interlockedbittestandset windows_interlockedbittestandset
#define _interlockedbittestandreset windows_interlockedbittestandreset
#include "Resources.h"  // verified class header (tools/adopt.py)
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "Gff4/ImageView.h"  // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h"
// Isolate the legacy companion declarations in the verified headers.
#define wstring StructReaderWString
#define ImageView StructReaderImageView
#define TemplateView StructReaderTemplateView
#define ListReader StructReaderListReader
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef ListReader
#undef TemplateView
#undef ImageView
#undef wstring
#define StructReader ListElementStructReader
#define ImageView ListReaderImageView
#include "Gff4/ListReader.h"  // verified class header (tools/adopt.py)
#undef ImageView
#undef StructReader
struct TreeNode { TreeNode* left; TreeNode* parent; TreeNode* right; int unkC, unk10, unk14; unsigned char color, isNil; };
namespace std {
template<class A, class B> struct pair { A first; B second; };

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
        // Only the image pointer and size are consumed by this reader.
        unsigned int ivStorage[2];
        Gff4::ImageView& iv = reinterpret_cast<Gff4::ImageView&>(ivStorage);
        int sz = file.Size();
        void* d = file.Data();
        iv.unk0 = (unsigned int)d;
        iv.unk4 = sz;
        Gff4::ListReader list;
        // The template-view buffer is reused for the insertion result.
        Gff4::TemplateView tv;
        {
            Gff4::StructReader sr;
            Gff4::StructReader* rd = (Gff4::StructReader*)iv.GetRootStructReader(&sr);
            void* fld = reinterpret_cast<Gff4::TemplateView*>(rd->GetTemplateView(&tv))->FindFieldById(0xfc2);
            rd->ReadList(&list, fld);
        }
        unsigned count = list.base ? *(unsigned*)list.base : 0;
        unsigned i = 0;
        if (i < count) {
            void* s1 = 0;
            void* s2 = 0;
            do {
                Gff4::StructReader el;
                (list.*reinterpret_cast<void (Gff4::ListReader::*)(void*, unsigned int)>(&Gff4::ListReader::GetStructElement))(&el, i);
                Gff4::TemplateView tv1, tv2, tv3;
                void* f1 = reinterpret_cast<Gff4::TemplateView*>(el.GetTemplateView(&tv1))->FindFieldById(0xfbf);
                void* n1 = el.ReadStringPtr(f1, &s1);
                void* f2 = reinterpret_cast<Gff4::TemplateView*>(el.GetTemplateView(&tv2))->FindFieldById(0xfc0);
                void* n2 = el.ReadStringPtr(f2, &s2);
                void* f3 = reinterpret_cast<Gff4::TemplateView*>(el.GetTemplateView(&tv3))->FindFieldById(0xfc1);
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
