// Candidate for 0x007C9BF0 ExploredAreaMap::UpdateMapNoteVisible.

class CCObject {
public:
    char pad0[0x120];
    float position[3];
    void SetMapNoteVisible(unsigned char visible);
};

class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ExploredAreaMap {
public:
    char pad0[0x0];
    bool NoExploredCellNear(const float* pos);
    void UpdateMapNoteVisible(unsigned int objectId);
};

// FUNCTION: 0x007C9BF0
void ExploredAreaMap::UpdateMapNoteVisible(unsigned int objectId)
{
    CCObject* obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0) {
        unsigned char vis = !NoExploredCellNear(&obj->position[0]);
        obj->SetMapNoteVisible(vis);
    }
}
