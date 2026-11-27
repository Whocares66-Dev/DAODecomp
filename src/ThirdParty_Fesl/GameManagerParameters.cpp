#include "Fesl/Debug.h"

#include "Fesl/GameManagerParameters.h"

extern Fesl::Debug *DAT_00C1D9E8;
extern unsigned short DAT_00BF1480;

// FUNCTION: 0x0041F070
void Fesl::GameManagerParameters::FUN_0041F070() {
  GameManagerParameters *__restrict self = this;
  self->flags = 0;
  self->lanBroadcastPort = DAT_00BF1480;
  self->dedicatedServerType = 0;
  self->demanglerType = 1;
  self->gameNetworkTimeoutMs = 10000;
  self->maxGamePlayers = 32;
  self->gameReservationTimeoutSecs = 60;
  SetGameBaseAttributes(16, 32, 128);
  SetGameDetailedAttributes(8, 32, 128);
  SetPlayerAttributes(8, 32, 128);
  SetNetworkQueueLengths(32, 32);
  self->gameListenPort = 10000;
}

// FUNCTION: 0x0041F0F0
void Fesl::GameManagerParameters::SetTunnelingDisabled(bool enabled) {
  if (enabled) {
    flags |= 2;
    return;
  }
  flags &= ~2u;
}

// FUNCTION: 0x0041F110
void Fesl::GameManagerParameters::SetUnsafeGamePacketDeliveryEnabled(
    bool enabled) {
  if (enabled) {
    flags |= 1;
    return;
  }
  flags &= ~1u;
}

// FUNCTION: 0x0041F130
void Fesl::GameManagerParameters::SetUnsecureChannelEnabled(bool enabled) {
  if (enabled) {
    flags |= 4;
    return;
  }
  flags &= ~4u;
}

// FUNCTION: 0x0041F150
void Fesl::GameManagerParameters::SetNetworkQueueLengths(int incoming,
                                                         int outgoing) {
  networkQueueIncomingLength = incoming;
  networkQueueOutgoingLength = outgoing;
}

// FUNCTION: 0x0041F170
void Fesl::GameManagerParameters::GetNetworkQueueLengths(int *incoming,
                                                         int *outgoing) {
  *incoming = networkQueueIncomingLength;
  *outgoing = networkQueueOutgoingLength;
}

// FUNCTION: 0x0041F190
void Fesl::GameManagerParameters::SetGameBaseAttributes(int count,
                                                        int keyLength,
                                                        int valueLength) {
  gameBaseKeyLength = keyLength;
  gameBaseValueLength = valueLength;
  gameBaseAttributeCount = count;
}

// FUNCTION: 0x0041F1B0
void Fesl::GameManagerParameters::GetGameBaseAttributes(int *count,
                                                        int *keyLength,
                                                        int *valueLength) {
  *count = gameBaseAttributeCount;
  *keyLength = gameBaseKeyLength;
  *valueLength = gameBaseValueLength;
}

// FUNCTION: 0x0041F1D0
void Fesl::GameManagerParameters::SetGameDetailedAttributes(int count,
                                                            int keyLength,
                                                            int valueLength) {
  gameDetailedKeyLength = keyLength;
  gameDetailedValueLength = valueLength;
  gameDetailedAttributeCount = count;
}

// FUNCTION: 0x0041F1F0
void Fesl::GameManagerParameters::GetGameDetailedAttributes(int *count,
                                                            int *keyLength,
                                                            int *valueLength) {
  *count = gameDetailedAttributeCount;
  *keyLength = gameDetailedKeyLength;
  *valueLength = gameDetailedValueLength;
}

// FUNCTION: 0x0041F210
void Fesl::GameManagerParameters::SetPlayerAttributes(int count, int keyLength,
                                                      int valueLength) {
  playerKeyLength = keyLength;
  playerValueLength = valueLength;
  playerAttributeCount = count;
}

// FUNCTION: 0x0041F230
void Fesl::GameManagerParameters::GetPlayerAttributes(int *count,
                                                      int *keyLength,
                                                      int *valueLength) {
  *count = playerAttributeCount;
  *keyLength = playerKeyLength;
  *valueLength = playerValueLength;
}

// FUNCTION: 0x0041F250
void Fesl::GameManagerParameters::Dump() {
  Fesl::Debug *log = DAT_00C1D9E8;
  log->Write("  GameManagerParameters:\n");
  log->Printf(0, "\tgameListenPort %d\n", gameListenPort);
  log->Printf(0, "\tLanBroadcastPort %d\n", lanBroadcastPort);
  log->Printf(0, "\tGameNetworkTimeoutMS %d\n", gameNetworkTimeoutMs);
  log->Printf(0, "\tGameReservationTimeoutSecs %d\n",
              gameReservationTimeoutSecs);
  log->Printf(0, "\tMaxGamePlayers %d\n", maxGamePlayers);
  log->Printf(0, "\tTunneling Disabled: %s\n",
              IsTunnelingDisabled() ? "YES" : "NO");
  log->Printf(0, "\tUnsafe GamePacket Delivery Enabled: %s\n",
              IsUnsafeGamePacketDeliveryEnabled() ? "YES" : "NO");
  log->Printf(0, "\tUnsecure Channel Enabled: %s\n",
              IsUnsecureChannelEnabled() ? "YES" : "NO");
  const char *description;
  switch (demanglerType) {
  case 0:
    description = "GAMEMANAGER_DEMANGLER_TYPE_NONE";
    break;
  case 1:
    description = "GAMEMANAGER_DEMANGLER_TYPE_SIMPLE";
    break;
  default:
    description = "SDK ERROR: unknown type";
    break;
  }
  log->Printf(0, "\tDemanglerType: %s\n", description);
  switch (dedicatedServerType) {
  case 0:
    description = "XBOX_360_DEDICATED_SERVER_TYPE_NONE";
    break;
  case 2:
    description = "XBOX_360_DEDICATED_SERVER_TYPE_SG";
    break;
  case 1:
    description = "XBOX_360_DEDICATED_SERVER_TYPE_UNSECURE";
    break;
  case 3:
    description = "XBOX_360_DEDICATED_SERVER_TYPE_XLSP";
    break;
  default:
    description = "SDK ERROR: unknown type";
    break;
  }
  log->Printf(0, "\t360DedicatedServerType: %s\n", description);
  log->Printf(0, "\tNetworkQueueIncomingLength %d\n",
              networkQueueIncomingLength);
  log->Printf(0, "\tNetworkQueueOutgoingLength %d\n",
              networkQueueOutgoingLength);
  log->Printf(0,
              "\tGameBaseAttribs: maxAttribCount: %d,  maxKeyLen: %d,  "
              "maxValueLen: %d\n",
              gameBaseAttributeCount, gameBaseKeyLength, gameBaseValueLength);
  log->Printf(0,
              "\tGameDetailedAttribs: maxAttribCount: %d,  maxKeyLen: %d,  "
              "maxValueLen: %d\n",
              gameDetailedAttributeCount, gameDetailedKeyLength,
              gameDetailedValueLength);
  log->Printf(
      0,
      "\tPlayerAttribs: maxAttribCount: %d,  maxKeyLen: %d,  maxValueLen: %d\n",
      playerAttributeCount, playerKeyLength, playerValueLength);
}

// FUNCTION: 0x00423FD0
bool Fesl::GameManagerParameters::IsUnsafeGamePacketDeliveryEnabled() const {
  return (flags & 1) != 0;
}

// FUNCTION: 0x00423FE0
bool Fesl::GameManagerParameters::IsTunnelingDisabled() const {
  return ((flags >> 1) & 1) != 0;
}

// FUNCTION: 0x00423FF0
bool Fesl::GameManagerParameters::IsUnsecureChannelEnabled() const {
  return ((flags >> 2) & 1) != 0;
}

// FUNCTION: 0x00424000
void Fesl::GameManagerParameters::SetGameListenPort(unsigned short value) {
  gameListenPort = value;
}

// FUNCTION: 0x00424020
void Fesl::GameManagerParameters::SetLanBroadcastPort(unsigned short value) {
  lanBroadcastPort = value;
}

// FUNCTION: 0x00424040
int Fesl::GameManagerParameters::GetDemanglerType() const {
  return demanglerType;
}

// FUNCTION: 0x00424050
void Fesl::GameManagerParameters::SetUnk4C(int value) { unk4C = value; }

// FUNCTION: 0x00424070
void Fesl::GameManagerParameters::SetUnk50(float value) { unk50 = value; }

// FUNCTION: 0x00424080
float Fesl::GameManagerParameters::GetUnk50() const { return unk50; }
