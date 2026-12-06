#pragma once

#include "Fesl/GameManagerParameters.h"

namespace Fesl
{

// TitleParametersImpl+0x21C has a 0x58-byte game configuration object with vftable
// 0x00AE3428. Setting names come from the dump at 0x0041F250.
class GameManagerParametersImpl : public GameManagerParameters
{
  public:
    GameManagerParametersImpl();
    virtual void SetTunnelingDisabled(bool enabled);               // 0x0041F0F0
    virtual bool IsTunnelingDisabled() const;                      // 0x00423FE0
    virtual void SetUnsafeGamePacketDeliveryEnabled(bool enabled); // 0x0041F110
    virtual bool IsUnsafeGamePacketDeliveryEnabled() const;        // 0x00423FD0
    virtual void SetUnk08(int value)                               // 0x0041CD70
    {
        gameNetworkTimeoutMs = value;
    }
    virtual int GetUnk08() const // 0x007B51E0
    {
        return gameNetworkTimeoutMs;
    }
    virtual void SetUnsecureChannelEnabled(bool enabled); // 0x0041F130
    virtual bool IsUnsecureChannelEnabled() const;        // 0x00423FF0
    virtual void SetGameListenPort(unsigned short port);  // 0x00424000
    virtual unsigned short GetGameListenPort() const      // 0x00424010
    {
        return gameListenPort;
    }
    virtual void SetLanBroadcastPort(unsigned short port); // 0x00424020
    virtual unsigned short GetLanBroadcastPort() const     // 0x00409830
    {
        return lanBroadcastPort;
    }
    virtual void SetGameReservationTimeoutSecs(int seconds) // 0x00423EE0
    {
        gameReservationTimeoutSecs = seconds;
    }
    virtual int GetGameReservationTimeoutSecs() const // 0x0041F050
    {
        return gameReservationTimeoutSecs;
    }
    virtual void SetMaxGamePlayers(int count) // 0x00423EF0
    {
        maxGamePlayers = count;
    }
    virtual int GetMaxGamePlayers() const // 0x0041F060
    {
        return maxGamePlayers;
    }
    // Slot 16 folds with CGameEffect::SetInvalidWord at 0x00424030.
    virtual void SetDedicatedServerType(int type)
    {
        dedicatedServerType = type;
    }
    virtual int GetDedicatedServerType() const // 0x0081F0F0
    {
        return dedicatedServerType;
    }
    virtual void SetNetworkQueueLengths(int incoming, int outgoing); // 0x0041F150
    virtual void GetNetworkQueueLengths(int *incoming,
                                        int *outgoing); // 0x0041F170
    virtual void SetGameBaseAttributes(int count, int keyLength,
                                       int valueLength); // 0x0041F190
    virtual void GetGameBaseAttributes(int *count, int *keyLength,
                                       int *valueLength); // 0x0041F1B0
    virtual void SetGameDetailedAttributes(int count, int keyLength,
                                           int valueLength); // 0x0041F1D0
    virtual void GetGameDetailedAttributes(int *count, int *keyLength,
                                           int *valueLength); // 0x0041F1F0
    virtual void SetPlayerAttributes(int count, int keyLength,
                                     int valueLength); // 0x0041F210
    virtual void GetPlayerAttributes(int *count, int *keyLength,
                                     int *valueLength); // 0x0041F230
    virtual void SetUnk4C(int value);                   // 0x00424050
    virtual int GetUnk4C() const                        // 0x00424060
    {
        return param4C;
    }
    virtual void SetUnk50(float value); // 0x00424070
    virtual float GetUnk50() const;     // 0x00424080
    virtual void SetUnk54(int value)    // 0x00424090
    {
        param54 = value;
    }
    // Slot 31 folds with GraphicsStructures::StreamDataXMLBuilder::GetFrequency
    // at 0x00587390.
    virtual int GetUnk54() const
    {
        return param54;
    }
    virtual void SetDemanglerType(int type) // 0x00899FF0
    {
        demanglerType = type;
    }
    virtual int GetDemanglerType() const; // 0x00424040

    void Reset(); // 0x0041F070
    void Dump();  // 0x0041F250

    unsigned flags;
    int gameNetworkTimeoutMs;
    unsigned short gameListenPort;
    unsigned short lanBroadcastPort;
    int gameReservationTimeoutSecs;
    int maxGamePlayers;
    int networkQueueIncomingLength;
    int networkQueueOutgoingLength;
    int gameBaseKeyLength;
    int gameBaseValueLength;
    int gameBaseAttributeCount;
    int gameDetailedKeyLength;
    int gameDetailedValueLength;
    int gameDetailedAttributeCount;
    int playerKeyLength;
    int playerValueLength;
    int playerAttributeCount;
    int demanglerType;
    int dedicatedServerType;
    int param4C;
    float param50;
    int param54;
};

typedef char GameManagerParameters_size[sizeof(GameManagerParametersImpl) == 0x58 ? 1 : -1];

} // namespace Fesl
