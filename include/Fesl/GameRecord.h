#pragma once

namespace Fesl
{

class TxnPacket;

// A game record read from a response's gameId, state and sessionId fields by 0x004230A0 (called from
// OnlineFeatures::OnGameRecordCallback, 0x00487730).
struct GameRecord
{
    GameRecord *FUN_004230A0(TxnPacket *fields); // 0x004230A0

    TxnPacket *owner; // +0x00
    char gameId[64];             // +0x04
    char sessionId[64];          // +0x44
    int state;                   // +0x84
};

} // namespace Fesl
