// Candidate for 0x0068AF30 CCArea::Update.

// The room-vector specializations expose operations absent from the shared
// minimal container declarations and retain the VC8 container layout.
namespace std
{
template <class T> struct allocator;
template <class T, class A> class vector;
template <> class vector<unsigned int, allocator<unsigned int> >
{
  public:
    int unk0;
    union {
        unsigned int *first;
        unsigned int *_Myfirst;
    };
    union {
        unsigned int *last;
        unsigned int *_Mylast;
    };
    union {
        unsigned int *capacity;
        unsigned int *_Myend;
    };
    void VectorClear(int flag);
    bool operator!=(void *other);
};
} // namespace std
#include "Graphics/ISceneInstance.h" // verified class header (tools/adopt.py)
class GameModeController
{
  public:
    char pad0[0xd0];
    float roofFadeValueCopy;
    bool roofFadeFlag;
};

#include "CCParty.h"

#include "CClientExoApp.h"

class IEffectSource
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual float vf08();
};

class EclipseGame
{
  public:
    char pad0[0xb4];
    IEffectSource *source;
    static EclipseGame *Get();
};

// the 0x10-byte room-id array at +0x60C (CCArea::lastPartyRooms), with the
// out-of-line assignment this body calls
struct LastPartyRooms
{
    int unk0;
    unsigned int *first;
    unsigned int *last;
    unsigned int *capacity;
    void *operator=(void *other);
};

class ChunkManager
{
  public:
    char pad0[0x7c];
    int field7C;
};

class Room
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C(float f);
};

class CCArea
{
  public:
    char pad0[0x3fc];
    unsigned char updateActive;
    char pad1[0x608 - 0x3fd];
    unsigned char roomsSeenDirty;
    char pad2[3];
    LastPartyRooms lastPartyRooms;
    std::vector<unsigned int> partyRooms;
    Graphics::ISceneInstance *scene;
    char pad3[0x658 - 0x630];
    ChunkManager *chunkManager;

    int GetRoomCount();
    Room *GetRoomByIndex(int index);
    void UpdateLayout();
    void RoomsSeen(void *rooms);
    int Update(int unused);
};

// FUNCTION: 0x0068AF30
int CCArea::Update(int unused)
{
    GameModeController *gm = g_clientExoApp->gameModeController;
    if (gm != 0)
    {
        scene->SetCutoff(gm->roofFadeValueCopy, gm->roofFadeFlag);
        gm->roofFadeFlag = 0;
    }
    if (updateActive != 0)
    {
        CCParty *party = g_clientExoApp->GetParty();
        if (party != 0)
        {
            partyRooms.VectorClear(0);
            party->GatherMemberRooms(&partyRooms, 0);
            if (partyRooms.operator!=(&lastPartyRooms))
            {
                roomsSeenDirty = 1;
                lastPartyRooms.operator=(&partyRooms);
            }
        }
        if (roomsSeenDirty == 1)
        {
            RoomsSeen(&lastPartyRooms);
        }
    }
    EclipseGame *eg = EclipseGame::Get();
    IEffectSource *src = eg->source;
    float f = src->vf08();
    if (chunkManager != 0 && chunkManager->field7C == 2)
    {
        int index = 0;
        int count = GetRoomCount();
        if (count > 0)
        {
            do
            {
                Room *room = GetRoomByIndex(index);
                if (room != 0)
                {
                    room->vf5C(f);
                }
                index = index + 1;
            } while (index < GetRoomCount());
        }
    }
    UpdateLayout();
    return 1;
}
