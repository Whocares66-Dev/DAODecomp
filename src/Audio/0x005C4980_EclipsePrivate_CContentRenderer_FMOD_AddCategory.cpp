#include <windows.h>

namespace std {
struct wstring {
    int unk0[7];
    wstring();
    wstring(const char*);
    ~wstring();
    wstring& operator=(const wstring&);
};

template<class K, class V> struct map {
    V& operator[](const K&);
    unsigned char insert(const K&, const V&);
};
}

template<class T> class WStringMap {
public:
    std::map<std::wstring, T> entries;
    int pad[10];
    WStringMap(T defaultValue);
};

namespace FMOD {
class EventCategory {
public:
    virtual int __stdcall getInfo(int* index, char** name);
    virtual void __stdcall unk04();
    virtual int __stdcall getCategory(int index, EventCategory** child);
    virtual int __stdcall getNumCategories(int* count);
    virtual void __stdcall unk10();
    virtual void __stdcall unk14();
    virtual void __stdcall unk18();
    virtual void __stdcall unk1C();
    virtual int __stdcall getVolume(float* volume);
};
}

extern std::map<std::wstring, int> g_audioCategoryTable;

namespace EclipsePrivate {
struct CategoryData {
    std::wstring name;
    float volume;
    float duckVolume;
    float unk24;
    float duckPitch;
    WStringMap<void*>* children;
};

class CContentRenderer_FMOD {
public:
    CategoryData* AddCategory(FMOD::EventCategory* node);
};
}

// FUNCTION: 0x005C4980
EclipsePrivate::CategoryData* EclipsePrivate::CContentRenderer_FMOD::AddCategory(FMOD::EventCategory* node)
{
    int status = 0;
    char* name;
    if (node && (status = node->getInfo(0, &name)) == 0) {
        float volume = 1.0f;
        node->getVolume(&volume);
        CategoryData* cat = new CategoryData;
        cat->duckVolume = 1.0f;
        cat->volume = volume;
        cat->unk24 = 1.0f;
        cat->duckPitch = 0.0f;
        {
            std::wstring text(name);
            cat->name = text;
        }
        cat->children = 0;
        g_audioCategoryTable[cat->name] = reinterpret_cast<int>(cat);
        int count = status;
        node->getNumCategories(&count);
        int i = 0;
        if (count > status) do {
            FMOD::EventCategory* child;
            if ((status = node->getCategory(i, &child)) != 0) {
                if (++i < count) continue;
                break;
            } else {
                CategoryData* r = AddCategory(child);
                void* value = r;
                if (r) {
                    if (!cat->children)
                        cat->children = new WStringMap<void*>(0);
                    cat->children->entries.insert(r->name, value);
                }
            }
            if (++i >= count) break;
        } while (true);
        return cat;
    }
    return 0;
}
