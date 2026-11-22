// Candidate for 0x007276E0 GUI::GUICrafting::OnShow.
#include <windows.h>

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad0;
    unsigned size;
    int pad1;
    wstring();
    ~wstring();
    void operator=(const wstring& s);
};
template<class T> class vector {
public:
    int pad0;
    T* first;
    T* last;
    T* end;
    __declspec(noinline) unsigned size() const { return first ? (unsigned)(last - first) : 0; }
    void _Insert_n(T* where, unsigned n, T const& v);
    __declspec(noinline) void push_back(T const& v) {
        T copy = v;
        if (last != end) { *last = copy; ++last; }
        else _Insert_n(last, 1, copy);
    }
    __forceinline void Append(T v) { push_back(v); }
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    void operator=(const std::wstring& s) { std::wstring::operator=(s); }
    ECString Left(int n);
};
}

namespace SmartData {
template<class T> struct NoMemberLookup {};
template<class T> struct InternalStorage {};
struct ObserverNotification {};
template<class T, template<class> class L, template<class> class S, class N> class Attribute {
public:
    int pad[3];
    int unkC;
    int Get();
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline unsigned count() const { return this->first == 0 ? 0 : (unsigned)(this->last - this->first); }
    __forceinline T& checked(unsigned i) { if (!(i < count())) _invalid_parameter_noinfo(); return this->first[i]; }
    __forceinline T& operator[](unsigned i) { if (i < count()) return checked(i); return s_default; }
};
}

typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> IntAttr;

class LocString {
public:
    int pad0[2];
    std::wstring text;
    int pad2;
    LocString(unsigned int stringId);
    std::wstring* GetText();
};

std::wstring FUN_004C35F0(const wchar_t* text, void* name);

class C2DASource {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void GetStringByRowId(int rowId, unsigned int columnHash, std::wstring* out);
    virtual void vslot9();
    virtual void GetIntByRowId(int rowId, unsigned int columnHash, int* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int pad0;
    GdaStore* gdaStore;
};
extern CRules* g_rules;

class Stub {
public:
    int unk0;
    void* GetAddress_0xC();
    bool VectorEmpty_Shift4();
};

class Inventory {
public:
    char pad0[0x38];
    Stub craftingRecipes;
};

class CCParty {
public:
    char pad0[0x20c];
    Inventory* inventory;
};

class CClientExoApp {
public:
    CCParty* GetParty();
};
extern CClientExoApp* g_clientExoApp;

#include <CountIngredientsMessage.h>

namespace GUI {
class Recipe {
public:
    int pad[0x18c/4];
    Recipe(int rowId, int a, int b, const std::wstring& name, const ECBase::ECString& desc);
    void AddIngredient(void* a, void* b);
};

class GUIScene {
public:
    virtual void GetClassInfo();
    virtual void Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIScene();
    virtual void OnShow();
    virtual void Close();
    int pad0[(0xD0 - 0x4) / 4];
};

class GUICrafting : public GUIScene {
public:
    virtual void OnShow();
    Stub stub0D0;
    void HandleMessage_CountIngredientsMessage(const CountIngredientsMessage& msg);
};
}

// FUNCTION: 0x007276E0
void GUI::GUICrafting::OnShow()
{
    GUICrafting* self = this;
    CCParty* party = g_clientExoApp->GetParty();
    if (party->inventory != 0) {
        ECBase::ECDynArray<IntAttr>* recipes = (ECBase::ECDynArray<IntAttr>*)party->inventory->craftingRecipes.GetAddress_0xC();
        C2DASource* table;
        if (!((Stub*)recipes)->VectorEmpty_Shift4() && (table = g_rules->gdaStore->FindTable(0x90)) != 0) {
            unsigned int i = 0;
            if (recipes->size() > 0) {
                do {
                  {
                    int rowId = (*recipes)[i].Get();
                    ECBase::ECString name;
                    int nameId = 0;
                    int count = 0;
                    int vfc = 0;
                    ECBase::ECString s64;
                    ECBase::ECString s48;
                    ECBase::ECString s80;
                    ECBase::ECString s2c;
                    ECBase::ECString s9c;
                    int c1 = 0;
                    int c2 = 0;
                    int c3 = 0;
                    int c4 = 0;
                    table->GetIntByRowId(rowId, 0x406341be, &nameId);
                    if (nameId != 0) {
                        name = *LocString(nameId).GetText();
                    } else {
                        table->GetStringByRowId(rowId, 0xb49ca166, &name);
                        name = FUN_004C35F0(L"?", &name);
                    }
                    table->GetIntByRowId(rowId, 0x12a02374, &count);
                    table->GetIntByRowId(rowId, 0xe436d882, &vfc);
                    table->GetStringByRowId(rowId, 0xaa61c415, &s64);
                    table->GetStringByRowId(rowId, 0x814c97d6, &s48);
                    table->GetStringByRowId(rowId, 0x9857a697, &s80);
                    table->GetStringByRowId(rowId, 0xd7163050, &s2c);
                    table->GetIntByRowId(rowId, 0xf0bbe6cd, &c1);
                    table->GetIntByRowId(rowId, 0xdb96b50e, &c2);
                    table->GetIntByRowId(rowId, 0xc28d844f, &c3);
                    table->GetIntByRowId(rowId, 0x8dcc1288, &c4);
                    table->GetStringByRowId(rowId, 0x781ea8e1, &s9c);
                    if (count != 0) {
                        Recipe* r = new Recipe(rowId, count, vfc, name, ((ECBase::ECString*)&s9c)->Left(s9c.size - 4));
                        if (c1 > 0)
                            r->AddIngredient(&s64, (void*)c1);
                        if (c2 > 0)
                            r->AddIngredient(&s48, (void*)c2);
                        if (c3 > 0)
                            r->AddIngredient(&s80, (void*)c3);
                        if (c4 > 0)
                            r->AddIngredient(&s2c, (void*)c4);
                        std::vector<Recipe*>* list = (std::vector<Recipe*>*)self->stub0D0.GetAddress_0xC();
                        list->push_back(r);
                    }
                  }
                    ++i;
                } while (i < recipes->size());
            }
        }
        self->HandleMessage_CountIngredientsMessage(CountIngredientsMessage());
        self->GUIScene::OnShow();
    }
}
