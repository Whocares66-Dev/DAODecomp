#pragma once

#include "Fesl/HubService.h"
#include "Fesl/TxnService.h"
#include "Fesl/GameSummaryData.h"

class ServiceHubImpl;

namespace Fesl
{

class TxnPacket;
struct LegacyCommand;
struct StatOwner;
struct StatValue;

// The FESL game summary ("gsum") service: GetSessionId, StartReport, AddGameEvents and the other summary requests
// (command table 0x00422F20). The factory at 0x00427DB0 allocates 0xC bytes: primary vftable 0x00AE3BD8 (19 slots)
// and the HubService base at +4 (vftable 0x00AE3BC4, hub at +8).
class GameSummaryService : public TxnService, public HubService
{
  public:
    // A report's game (AddGameSummary).
    struct GameInfo
    {
        char ranked;
        char clan;
        int secondsPerRound;
        int gameDuration;
        char venueId[64];
        char gameMode[64];
    };

    // A team's result (AddTeamInfo).
    struct TeamInfo
    {
        char teamId[64];
        int numPlayers;
        int score;
        int teamPosition;
    };

    // A player's result (AddPlayerInfo).
    struct PlayerInfo
    {
        __int64 userId;
        __int64 clanId;
        char host;
        char invite;
        char playNow;
        unsigned playerPosition;
        unsigned finishTime;
        unsigned startTime;
        int score;
        char teamId[64];
        char outcome[32];
    };

    // A player and a team of a game history query.
    struct HistoryPlayer
    {
        __int64 userId;
        __int64 clubId;
    };
    struct HistoryTeam
    {
        const char *teamId;
        __int64 clubId;
    };

    // One AddGameEvents event (0x50 bytes).
    struct Event
    {
        __int64 userId; // +0x00
        char type[64];  // +0x08
        unsigned time;  // +0x48
        int unk4C;
    };

    // An event's attribute list.
    struct Attributes
    {
        unsigned count;
        const GameSummaryField *fields;
    };

    explicit __forceinline GameSummaryService(::ServiceHubImpl *hub) : HubService(hub)
    {
        FUN_00422F20();
    }
    void FUN_00422F20(); // 0x00422F20, fills the game summary command table

    virtual int vf00();                             // slot 0, 0x00428460 (folded)
    virtual LegacyCommand *vf04(TxnPacket *fields); // slot 1, 0x004278D0
    // slot 2, 0x0042B840 (folded implicit scalar deleting destructor)
    // The requests, one slot per command of the table (TXN names).
    virtual void GetSessionId(TxnPacket *fields, int numberOfReporters);          // slot 3, 0x00427980
    virtual void StartReport(TxnPacket *fields, const char *sessionId, int type); // slot 4, 0x004279C0
    virtual void AddGameSummary(TxnPacket *fields, const char *sessionId, const GameInfo *game,
                                const Attributes *attributes); // slot 5, 0x0042C4A0
    virtual void AddTeamInfo(TxnPacket *fields, const char *sessionId, const TeamInfo *team,
                             const Attributes *attributes); // slot 6, 0x0042C580
    virtual void AddPlayerInfo(TxnPacket *fields, const char *sessionId, const PlayerInfo *player,
                               const Attributes *attributes); // slot 7, 0x0042C620
    virtual void AddStats(TxnPacket *fields, const char *sessionId, const StatOwner *owner, StatValue *stats,
                          unsigned count); // slot 8, 0x0042C910
    virtual void AddGameEvents(TxnPacket *fields, const char *sessionId, const Event *events,
                               const Attributes *attributes, unsigned count); // slot 9, 0x0042C7B0
    virtual void AddGameData(TxnPacket *fields, const char *sessionId, const GameSummaryData *data,
                             unsigned count);                         // slot 10, 0x00427A10
    virtual void EndReport(TxnPacket *fields, const char *sessionId); // slot 11, 0x00427B00
    virtual void GetGameHistory(TxnPacket *fields, unsigned maxGames, int ranked, int clan, const char *venueId,
                                const char *gameMode, const HistoryPlayer *players, unsigned playerCount,
                                const HistoryTeam *teams, unsigned teamCount, const GameSummaryField *attributes,
                                unsigned attributeCount);               // slot 12, 0x0042CA80
    virtual void GetGameSummary(TxnPacket *fields, const char *gameId); // slot 13, 0x00427B40
    virtual void GetPlayerInfo(TxnPacket *fields, const char *gameId, __int64 userId,
                               bool includeStats);                                       // slot 14, 0x0042CCB0
    virtual void GetTeamInfo(TxnPacket *fields, const char *gameId, const char *teamId); // slot 15, 0x00427B80
    virtual void GetGameEvents(TxnPacket *fields, const char *gameId, int chunkSize);    // slot 16, 0x00427BD0
    virtual void GetGameData(TxnPacket *fields, const char *gameId, const char *key);    // slot 17, 0x00427C20
    virtual void AddAchievements(TxnPacket *fields, const char *sessionId, const StatOwner *owner,
                                 const char **achievements, unsigned count); // slot 18, 0x0042C9B0

    // 0x00427C70: writes "<name>.[]" and the indexed key/value pairs of both lists (the receiver is unused).
    void WriteAttributes(TxnPacket *fields, const char *name, const GameSummaryField *first, unsigned firstCount,
                         const GameSummaryField *second, unsigned secondCount);
};

typedef char FeslUnknown_004278D0_Event_size[sizeof(GameSummaryService::Event) == 0x50 ? 1 : -1];
typedef char FeslUnknown_004278D0_size[sizeof(GameSummaryService) == 0xC ? 1 : -1];

} // namespace Fesl
