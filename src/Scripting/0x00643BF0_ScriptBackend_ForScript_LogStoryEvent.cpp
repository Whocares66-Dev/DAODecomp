class SaveGame {
public:
    void GetStorySoFarStruct(void* outHandle);
};

namespace Gff4 {
class BlockRef {
public:
    void* data;
    int unk4;
    int unk8;
    void GetStructListField(void* out, unsigned int id);
    void* AppendStructListElement(void* outRef);
    unsigned int GetListCount();
    void* GetStructListElement(void* out, unsigned int index);
    void SetUInt32(unsigned int fieldId, void* value);
    void SetUInt64(unsigned int fieldId, unsigned long long* value);
    void SetStringById(unsigned int id, void* value);
};
}

class CCPlayer;

class ScriptBackend {
public:
    int ForScript_GetPlayTime();
    void ForScript_LogStoryEvent(unsigned int a, void* b);
};

class CClientExoApp {
public:
    int pad0[0xd0 / 4];
    CCPlayer* player;
};

extern CClientExoApp* g_clientExoApp;
extern "C" __int64 __cdecl _time64(__int64* timer);

// FUNCTION: 0x00643BF0
void ScriptBackend::ForScript_LogStoryEvent(unsigned int a, void* b)
{
    unsigned long long t;
    Gff4::BlockRef handle;
    reinterpret_cast<SaveGame*>(this)->GetStorySoFarStruct(&handle);
    if (handle.data != 0) {
        Gff4::BlockRef list;
        handle.GetStructListField(&list, 0x424a);
        if (list.data != 0) {
            Gff4::BlockRef stamp;
            list.AppendStructListElement(&stamp);
            Gff4::BlockRef entry;
            list.GetStructListElement(&entry, list.GetListCount() - 1);
            if (entry.data != 0) {
                stamp.data = 0;
                stamp.unk4 = 0;
                ((unsigned int*)&t)[0] = 0;
                _time64((__int64*)&stamp);
                CClientExoApp* app = g_clientExoApp;
                if (app != 0 && app->player != 0) {
                    *(unsigned int*)&t = reinterpret_cast<ScriptBackend*>(app->player)->ForScript_GetPlayTime();
                }
                entry.SetUInt32(0x424b, &a);
                entry.SetUInt32(0x424c, &t);
                t = *(unsigned long long*)&stamp;
                entry.SetUInt64(0x424d, &t);
                entry.SetStringById(0x424e, b);
            }
        }
    }
}
