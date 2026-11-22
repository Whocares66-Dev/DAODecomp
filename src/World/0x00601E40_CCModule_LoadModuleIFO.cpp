#include "CGameObject.h"
#include "ResRef.h"
#include <xmmintrin.h>
extern "C" void _invalid_parameter_noinfo();
namespace std {
    class wstring {
    public:
        int a;
        wchar_t b[8];
        int len;
        unsigned cap;
        wstring();
        wstring(const wchar_t*);
        wstring(const char*);
        ~wstring();
        bool FUN_004C1240(const wstring&);
        wstring FUN_004C3BC0();
        wstring& operator=(const wstring&);
    };
    template <class T> class vector {
    public:
        struct iterator {
            vector* owner;
            T* node;
            iterator(T* p, vector* v) {
                if (!(v && v->first <= p && p <= v->last)) {
                    _invalid_parameter_noinfo();
                }
                owner = v;
                node = p;
            }
        };
        int a;
        T* first;
        T* last;
        T* limit;
        unsigned size() const {
            return first == 0 ? 0 : last - first;
        }
        unsigned capacity() const {
            return first == 0 ? 0 : limit - first;
        }
        iterator end() {
            return iterator(last, this);
        }
        iterator insert(iterator, const T&);
        T* _Ufill(T* p, unsigned count, const T& v) {
            for (unsigned n = 0; n < count; ++n) {
                p[n] = v;
            }
            return p+count;
        }
    };
    template <class T> struct _Tset_traits {
    };
    template <class Traits> class _Tree {
    public:
        struct const_iterator {
            _Tree* owner;
            void* node;
            const_iterator(void* n, _Tree* t):node(n) {
                owner = t;
            }
            void _Dec();
            const_iterator& operator--() {
                _Dec();
                return *this;
            }
        };
        int a;
        void* head;
        int count;
        const_iterator end() {
            return const_iterator(head, this);
        }
        const_iterator FUN_00600F00(const_iterator, const int&);
    };
    template <class T> class set : public _Tree<_Tset_traits<T> > {
    };
}
class CResRef {
public:
    char data[65];
    CResRef(const char* s) {
        FromCString(s);
    }
    CResRef() {
    }
    void* FromCString(const char*);
    CResRef CopyLowered(const ResRef&);
};
class CResGFF {
public:
    virtual ~CResGFF();
    int GetRootStruct(unsigned*);
    int GetList(void*, unsigned*, char*);
    int GetListCount(void*);
    int GetListElement(unsigned*, void*, unsigned);
    int GetStruct(int*, unsigned*, char*);
    unsigned char ReadFieldBYTE(unsigned*, char*, int*, unsigned char);
    unsigned ReadFieldDWORD(void*, char*, int*, unsigned);
    int ReadFieldINT(unsigned*, char*, int*, int);
    float ReadFieldFLOAT(unsigned*, char*, int*, float);
    ResRef ReadFieldCResRef(void*, char*, int*, const CResRef&);
    std::wstring ReadFieldCExoString(unsigned*, char*, int*, const std::wstring&);
    void ReadFieldVOID(unsigned*, void*, int, char*, int*, void*);
};
class CResIFO : public CResGFF {
};
class EventListener {
public:
    int eventId;
    std::vector<int> objects;
    EventListener();
    int ReadFromGff3(CResGFF*, unsigned*);
};
class ScriptVariableTable {
public:
    char data[0xd4];
    void ReadFromGff3(CResGFF*, unsigned*, int, bool);
};
class ScriptCache {
public:
    void Preload(std::wstring*);
};
class CVirtualMachine {
public:
    char pad[0x1974];
    ScriptCache* cache;
};
extern CVirtualMachine* g_pVirtualMachine;
class CCModule : public CGameObject, public CResIFO {
public:
    char pad1[0xd0-0x1c];
    CResRef areaListRef;
    char pad2[0x114-0xd0-65];
    std::wstring areaName;
    char pad3[0x150-0x130];
    __m128 pos150;
    __m128 pos160;
    int unk170;
    char unk174[4];
    std::set<int> disabledEvents;
    std::vector<EventListener*> listeners;
    char flag194[2];
    unsigned char xpScale;
    char pad197[0x1f8-0x197];
    std::wstring eventScriptName, clientScriptName;
    char pad230[0x24c-0x230];
    std::wstring tag;
    char pad268[0x288-0x268];
    CResRef startMovie;
    char pad2c9[0x394-0x2c9];
    ScriptVariableTable variableTable;
    struct ModuleInfo {
        char id[32];
        int creator;
        unsigned version;
    } *info;
    __forceinline void ReadListener(EventListener* listener, unsigned& element) {
        EventListener* entry = listener;
        listener->ReadFromGff3((CResGFF*)this, &element);
        std::vector<EventListener*>& entries = listeners;
        if (entries.size() < entries.capacity()) {
            entries.last = entries._Ufill(entries.last, 1, listener);
        } else {
            entries.insert(entries.end(), entry);
        }
    }
    int LoadModuleIFO();
};

// FUNCTION: 0x00601E40
int CCModule::LoadModuleIFO() {
    unsigned root;
    int success;
    int eventStruct;
    unsigned element;
    struct GffList {
        char data[20];
    } list;
    std::wstring unused;
    ResRef ref;
    std::wstring unused2;

    GetRootStruct(&root);
    ReadFieldVOID(&root, info->id, 32, "Mod_ID", &success, 0);
    info->creator = ReadFieldINT(&root, "Mod_Creator_ID", &success, 0);
    info->version = ReadFieldDWORD(&root, "Mod_Version", &success, 0);

    std::wstring minVersion = ReadFieldCExoString(&root, "Mod_MinGameVer", &success, L"");
    if (success == 1 && minVersion.FUN_004C1240("1.30")) {
        return 34;
    }

    startMovie.CopyLowered(ReadFieldCResRef(&root, "Mod_StartMovie", &success, CResRef("")));
    std::wstring modTag = ReadFieldCExoString(&root, "Mod_Tag", &success, L"");
    tag = modTag.FUN_004C3BC0();
    areaListRef.CopyLowered(ReadFieldCResRef(&root, "Mod_Entry_ArLst", &success, CResRef("")));
    ResRef entryArea = ReadFieldCResRef(&root, "Mod_Entry_Area", &success, CResRef(""));
    entryArea.ToString(&areaName);

    pos150.m128_f32[0] = ReadFieldFLOAT(&root, "Mod_Entry_X", &success, 0.0f);
    pos150.m128_f32[1] = ReadFieldFLOAT(&root, "Mod_Entry_Y", &success, 0.0f);
    pos150.m128_f32[2] = ReadFieldFLOAT(&root, "Mod_Entry_Z", &success, 0.0f);
    pos160.m128_f32[0] = ReadFieldFLOAT(&root, "Mod_Entry_Dir_X", &success, 0.0f);
    pos160.m128_f32[1] = ReadFieldFLOAT(&root, "Mod_Entry_Dir_Y", &success, 0.0f);
    if (!success) {
        pos160.m128_f32[0] = 1.0f;
        pos160.m128_f32[1] = 0.0f;
    }
    xpScale = ReadFieldBYTE(&root, "Mod_XPScale", &success, 10);

    GetStruct(&eventStruct, &root, "EventScripts");
    GetList(&list, (unsigned*)&eventStruct, "EnabledEvents");
    for (int i = 0; i < GetListCount(&list); ++i) {
        GetListElement(&element, &list, i);
        int id = ReadFieldINT(&element, "EventId", &success, 0);
        disabledEvents.FUN_00600F00(--disabledEvents.end(), id);
    }

    GetList(&list, (unsigned*)&eventStruct, "EventListeners");
    for (int j = 0; j < GetListCount(&list); ++j) {
        GetListElement(&element, &list, j);
        ReadListener(new EventListener, element);
    }

    variableTable.ReadFromGff3((CResGFF*)this, &root, 1, false);
    ResRef entryScript = ReadFieldCResRef(&root, "Mod_Entry_Script", &success, CResRef(""));
    entryScript.ToString(&eventScriptName);
    ResRef entryClientScript = ReadFieldCResRef(&root, "Mod_Entry_Client_Script", &success, CResRef(""));
    entryClientScript.ToString(&clientScriptName);

    GetList(&list, &root, "Mod_CacheNSSList");
    std::wstring script;
    for (int k = 0; k < GetListCount(&list); ++k) {
        GetListElement((unsigned*)&eventStruct, &list, k);
        ReadFieldCResRef((unsigned*)&eventStruct, "ResRef", &success, CResRef("")).ToString(&script);
        CVirtualMachine* vm = g_pVirtualMachine;
        ScriptCache* cache = vm->cache;
        cache->Preload(&script);
    }
    return 0;
}
