extern "C" void __cdecl _invalid_parameter_noinfo();
// Candidate for 0x004A5980 DADM::UpdateContentProgress.

namespace ECBase {
template<class T>
class ECDynArray {
public:
    __forceinline unsigned size() const { return unk0 == 0 ? 0 : (unsigned)(unk4-unk0); }
    __forceinline T& element(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return unk0[i]; }
    __forceinline T* Slot(unsigned index) { if (index < size()) return &element(index); return &s_default; }
    static T s_default;
    T* unk0;
    T* unk4;
};
}

class ContentManager {
public:
    int UpdateDownloadProgress(void* contentId, int status, int percent, int requestId, bool update, bool refresh);
};

class OnlineFeatures {
public:
    char pad0[0x6d20];
    ContentManager* contentManager;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class DADM {
public:
    struct ContentEntry {
        unsigned char unk0;
        int requestId;
        int pad8[(0x60 - 8) / 4];
        int unk60;
        int unk64;
        int unk68;
    };

    void UpdateContentProgress(bool isNew, int index);

    int pad0[0x190 / 4];
    ECBase::ECDynArray<ContentEntry*> entries;  // +0x190
};

// FUNCTION: 0x004A5980
void DADM::UpdateContentProgress(bool isNew, int index)
{
    if (*entries.Slot(index) != 0) {
        if ((*entries.Slot(index))->unk0 != 0)
            return;
    }
    if (EclipseGame::Get() != 0) {
        ContentManager* cm = EclipseGame::Get()->GetOnlineFeatures()->contentManager;
        if (cm != 0) {
            int status = 3;
            float ratio = (float)(*entries.Slot(index))->unk60 / (float)(*entries.Slot(index))->unk68;
            int percent = (int)(ratio * 100.0);
            if (percent >= 100)
                status = 2;
            cm->UpdateDownloadProgress((char*)(*entries.Slot(index)) + 0x24, status, percent,
                                       (*entries.Slot(index))->requestId, true, true);
        }
    }
}
