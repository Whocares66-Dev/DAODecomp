#pragma once
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
struct wstring { wstring(); wstring(const wstring&); ~wstring(); wstring& operator=(const wstring&); int pad[7]; };
template<class T> class vector {
public:
 vector(unsigned int); ~vector() { _Tidy(); }
 void _Tidy() throw(); void _Tidy(bool); void DeleteAllVirtual(unsigned char);
 unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
 bool empty() const { return _Myfirst == 0 || size() == 0; }
 T& _At(unsigned int n) { if (!(n < size())) _invalid_parameter_noinfo(); return *(_Myfirst + n); }
 T& operator[](unsigned int n) { if (n < size()) return _At(n); return s_default2; }
 T& at(unsigned int); void push_back(const T&); static T s_default2;
 int _Alval; T* _Myfirst; T* _Mylast; T* _Myend;
};
}
#include "Gff4/TemplateView.h"
namespace Gff4 {
class StructReader { public:
 StructReader() : f0(0), f1(0), f3(0) {}
 TemplateView* GetTemplateView(void*); TemplateView GetTemplateView();
 unsigned int ReadDword(void*, unsigned int*); std::wstring ReadWStringById(unsigned int, const std::wstring&);
 float ReadFloatById(unsigned int, float*); int ReadDwordById(unsigned int, unsigned int*); unsigned char ReadByteById(unsigned int, unsigned char*);
 int f0, f1, f2, f3;
}; }
class C2DASource {
public:
    virtual ~C2DASource() {}
    virtual bool IsLoaded() = 0;
    virtual bool Load() = 0;
    virtual bool Reset() = 0;
    virtual unsigned int GetColumnCount() = 0;
    virtual int vf14() = 0;
    virtual int FindColumn(unsigned int columnHash) = 0;
    virtual int FindRow(int rowId) = 0;
    virtual bool GetStringByRowId(int rowId, unsigned int columnHash, void* out) = 0;
    virtual bool GetFloatByRowId(int rowId, unsigned int columnHash, float* out) = 0;
    virtual bool GetIntByRowId(int rowId, unsigned int columnHash, int* out) = 0;
    virtual bool GetBoolByRowId(int rowId, unsigned int columnHash, unsigned char* out) = 0;
    virtual bool GetStringByIndices(int rowIndex, int columnIndex, void* out) = 0;
    virtual bool GetFloatByIndices(int rowIndex, int columnIndex, float* out) = 0;
    virtual bool GetIntByIndices(int rowIndex, int columnIndex, int* out) = 0;
    virtual bool GetBoolByIndices(int rowIndex, int columnIndex, unsigned char* out) = 0;
    virtual bool GetStringByRowIndex(unsigned int rowIndex, unsigned int columnHash, void* out) = 0;
    virtual bool GetFloatByRowIndex(unsigned int rowIndex, unsigned int columnHash, void* out) = 0;
    virtual bool GetIntByRowIndex(int rowIndex, unsigned int columnHash, int* out) = 0;
    virtual bool GetBoolByRowIndex(int rowIndex, unsigned int columnHash, unsigned char* out) = 0;
    virtual bool GetCellTypeByRowId(unsigned int rowId, unsigned int columnHash, void* out) = 0;
    virtual bool GetCellTypeByIndices(int rowIndex, int columnIndex, int* out) = 0;
    bool FindRowAndColumn(unsigned int rowId, unsigned int columnHash, int* rowIndex, int* columnIndex);
};

class G2DA : public C2DASource { public:
 G2DA(const std::wstring&); virtual ~G2DA();
    virtual bool IsLoaded();
    virtual bool Load();
    virtual bool Reset();
    virtual unsigned int GetColumnCount();
    virtual int vf14();
    virtual int FindColumn(unsigned int columnHash);
    virtual int FindRow(int rowId);
    virtual bool GetStringByRowId(int rowId, unsigned int columnHash, void* out);
    virtual bool GetFloatByRowId(int rowId, unsigned int columnHash, float* out);
    virtual bool GetIntByRowId(int rowId, unsigned int columnHash, int* out);
    virtual bool GetBoolByRowId(int rowId, unsigned int columnHash, unsigned char* out);
    virtual bool GetStringByIndices(int rowIndex, int columnIndex, void* out);
    virtual bool GetFloatByIndices(int rowIndex, int columnIndex, float* out);
    virtual bool GetIntByIndices(int rowIndex, int columnIndex, int* out);
    virtual bool GetBoolByIndices(int rowIndex, int columnIndex, unsigned char* out);
    virtual bool GetStringByRowIndex(unsigned int rowIndex, unsigned int columnHash, void* out);
    virtual bool GetFloatByRowIndex(unsigned int rowIndex, unsigned int columnHash, void* out);
    virtual bool GetIntByRowIndex(int rowIndex, unsigned int columnHash, int* out);
    virtual bool GetBoolByRowIndex(int rowIndex, unsigned int columnHash, unsigned char* out);
    virtual bool GetCellTypeByRowId(unsigned int rowId, unsigned int columnHash, void* out);
    virtual bool GetCellTypeByIndices(int rowIndex, int columnIndex, int* out);

 __forceinline int GetRowCount() { return vf14(); }
 bool GetRowStruct(int, Gff4::StructReader*); bool NumberRows(unsigned int);
 char pad4[0x30];
};
namespace std {
// VC8 <list>: error C2011: 'Gff4::TemplateView' : 'struct' type redefinition. Keep the matched layout.
template<class T> struct list {
    struct Node {
        Node* next;
        Node* prev;
        T value;
    };
    int unk0;
    Node* _Myhead;
    unsigned _Mysize;
};
}

namespace std {
template<class T> struct _List_iterator {
    const list<T>* _Mycont;
    typename list<T>::Node* _Ptr;
};
}

namespace std {
// VC8 <utility>: error C2011: 'Gff4::TemplateView' : 'struct' type redefinition. Keep the matched layout.
template<class A, class B> struct pair {
    pair();
    A first;
    B second;
};
}

namespace ECBase {
class ECString {
public:
    int unk0;
    int data4[4];
    unsigned unk14;
    unsigned capacity18;
    void Assign(void*);
    void Assign(const wchar_t*);
    bool PrefixEqualsNoCase(ECString* other, unsigned n);
};
}

namespace ECBase {
template<class T> class ECList {
public:
    typedef std::pair<std::_List_iterator<T>, bool> Position;

    std::list<T> entries;
    T defaultValue;

    __forceinline T& GetCurrent(const Position& pos) {
        if (pos.second) {
            const volatile std::_List_iterator<T>& iter = pos.first;
            const std::list<T>* container = iter._Mycont;
            if (!container)
                _invalid_parameter_noinfo();
            typename std::list<T>::Node* node = iter._Ptr;
            if (node == container->_Myhead)
                _invalid_parameter_noinfo();
            return node->value;
        }
        return defaultValue;
    }

    T& ListFrontOrDefault(Position& pos);
    T& GetNext_0xC(Position& pos);
};
}

class M2DA : public C2DASource {
public:
    virtual ~M2DA();  // slot 0, 0x004ECC70
    virtual bool IsLoaded();  /* override slot 1, not yet matched, named after G2DA::IsLoaded */
    virtual bool Load();  /* override slot 2, not yet matched, named after G2DA::Load */
    virtual bool Reset();  // override slot 3, matched, 0x004EC900
    virtual unsigned int GetColumnCount();
    virtual int vf14();
    virtual int FindColumn(unsigned int columnHash);  // override slot 6, matched, 0x004EC0E0
    virtual int FindRow(int rowId);  // override slot 7, matched, 0x004EC130
    virtual bool GetStringByRowId(int rowId, unsigned int columnHash, void* outWString);  // override slot 8, matched, 0x004EBD80
    virtual bool GetFloatByRowId(int rowId, unsigned int columnHash, float* out);  // override slot 9, matched, 0x004EBDD0
    virtual bool GetIntByRowId(int rowId, unsigned int columnHash, int* out);  // override slot 10, matched, 0x004EBE20
    virtual bool GetBoolByRowId(int rowId, unsigned int columnHash, unsigned char* out);  // override slot 11, matched, 0x004EBE70
    virtual bool GetStringByIndices(int rowIndex, int columnIndex, void* outWString);  // override slot 12, matched, 0x004EC250
    virtual bool GetFloatByIndices(int rowIndex, int columnIndex, float* out);  // override slot 13, matched, 0x004EC370
    virtual bool GetIntByIndices(int rowIndex, int columnIndex, int* out);  // override slot 14, matched, 0x004EC420
    virtual bool GetBoolByIndices(int rowIndex, int columnIndex, unsigned char* out);  // override slot 15, matched, 0x004EC4D0
    virtual bool GetStringByRowIndex(unsigned int rowIndex, unsigned int columnHash, void* out);  // override slot 16, matched, 0x004EBB70
    virtual bool GetFloatByRowIndex(unsigned int rowIndex, unsigned int columnHash, void* out);  // override slot 17, matched, 0x004EBBB0
    virtual bool GetIntByRowIndex(int rowIndex, unsigned int columnHash, int* out);  // override slot 18, matched, 0x004ECD50
    virtual bool GetBoolByRowIndex(int rowIndex, unsigned int columnHash, unsigned char* out);  // override slot 19, matched, 0x004ECD90
    virtual bool GetCellTypeByRowId(unsigned int rowId, unsigned int columnHash, void* out);  // override slot 20, matched, 0x004EBC50
    virtual bool GetCellTypeByIndices(int rowIndex, int columnIndex, int* out);  // override slot 21, matched, 0x004EC580
    void ClearCounts();
    M2DA(void* name);
    M2DA(const std::wstring& nameWString);
    void Clear();
    int InsertRowForId(int rowId);
    bool MergePart(G2DA* g2da);
    bool AddPart(void* g2da, bool reserveRows);
    bool AddPartFromResource(void* resource, bool reserveRows);
    __forceinline bool AddOwnedPart(G2DA* part, bool reserveRows) {
        G2DA* owned = part;
        if (owned) {
            if (AddPart(owned, reserveRows)) {
                unk30.push_back(part);
                return true;
            }
            delete owned;
        }
        return false;
    }
    bool AddPartFromResource(ECBase::ECString* resource, bool reserveRows);
    int AddMatchingParts(ECBase::ECList<ECBase::ECString>* resourceList, bool reserveRows);
    std::wstring unk4;  // +0x4 own, 6 files; also: ECBase::ECString unk4 (own, 2 files), ? unk4 (own, 1 files)
    std::vector<Gff4::StructReader> unk20;  // +0x20 own, 8 files; also: std::vector<void*> unk20 (own, 1 files), ? unk20 (own, 2 files); overlapped by weaker: int unk40 +0x2C
    std::vector<G2DA*> unk30;  // +0x30 own, 7 files; also: std::vector<C2DASource*> unk30 (own, 2 files), ECBase::ECDynArray<ECBase::unk_ptr> unk30 (own, 1 files), std::vector<G2DA*> unk30 (own, 1 files); overlapped by weaker: unsigned char unk48 +0x34
    int unk40;  // +0x40 own, 10 files
    int unk44;  // +0x44 own, 10 files; also: int unk40 (own, 1 files)
    unsigned char unk48;  // +0x48 own, 10 files; also: int unk44 (own, 1 files)
};
