#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    wstring(int) {}
    ~wstring();
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    std::wstring Trim(const wchar_t* chars);
};
}

class String {
public:
    std::wstring ToLowerAscii();
};

class C2DASource {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual int vf14();
    virtual int vf18(unsigned int name);
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual bool vf30(unsigned int row, int col, void* out);
    virtual void vf34();
    virtual bool vf38(unsigned int row, int col, int* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int unk0;
    GdaStore* gdaStore;
};

extern CRules* g_rules;
extern unsigned char g_animNamesLoaded;
extern const wchar_t DAT_00adee0c[];

template<class T>
class IdMap {
public:
    unsigned char Insert(unsigned int* key, const T& name);
};

class StringMap {
public:
    unsigned char Insert(const std::wstring& key, const unsigned int& value);
};


class GdaTables {
public:
    static unsigned char LoadAnimNames();
    static IdMap<std::wstring> s_animNameById;
    static StringMap s_animIdByName;
};

// FUNCTION: 0x005CB4F0
unsigned char GdaTables::LoadAnimNames()
{
    if (g_animNamesLoaded == 0) {
        C2DASource* t = g_rules->gdaStore->FindTable(0);
        if (t != 0) {
            int count = t->vf14();
            int col = t->vf18(0x7a398af9);
            std::wstring name;
            for (int row = 0; row < count; ++row) {
                int id;
                if (t->vf38(row, 0, &id)) {
                    if (t->vf30(row, col, &name)) {
                        s_animNameById.Insert((unsigned int*)&id, ((ECBase::ECString*)&name)->Trim(DAT_00adee0c));
                        s_animIdByName.Insert(((String*)&((ECBase::ECString*)&name)->Trim(DAT_00adee0c))->ToLowerAscii(), *(unsigned int*)&id);
                    }
                }
            }
            g_animNamesLoaded = 1;
            return 1;
        }
    }
    return 0;
}
