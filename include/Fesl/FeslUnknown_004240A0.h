#pragma once

namespace Fesl {

// Abstract interface at 0x00AE18C0, restored by the scalar deleting destructor.
class FeslUnknown_004240A0 {
public:
  virtual void SetTunnelingDisabled(bool enabled) = 0;
  virtual bool IsTunnelingDisabled() const = 0;
  virtual void SetUnsafeGamePacketDeliveryEnabled(bool enabled) = 0;
  virtual bool IsUnsafeGamePacketDeliveryEnabled() const = 0;
  virtual void SetUnk08(int value) = 0;
  virtual int GetUnk08() const = 0;
  virtual void SetUnsecureChannelEnabled(bool enabled) = 0;
  virtual bool IsUnsecureChannelEnabled() const = 0;
  virtual void SetGameListenPort(unsigned short port) = 0;
  virtual unsigned short GetGameListenPort() const = 0;
  virtual void SetLanBroadcastPort(unsigned short port) = 0;
  virtual unsigned short GetLanBroadcastPort() const = 0;
  virtual void SetGameReservationTimeoutSecs(int seconds) = 0;
  virtual int GetGameReservationTimeoutSecs() const = 0;
  virtual void SetMaxGamePlayers(int count) = 0;
  virtual int GetMaxGamePlayers() const = 0;
  virtual void SetDedicatedServerType(int type) = 0;
  virtual int GetDedicatedServerType() const = 0;
  virtual void SetNetworkQueueLengths(int incoming, int outgoing) = 0;
  virtual void GetNetworkQueueLengths(int *incoming, int *outgoing) = 0;
  virtual void SetGameBaseAttributes(int count, int keyLength,
                                     int valueLength) = 0;
  virtual void GetGameBaseAttributes(int *count, int *keyLength,
                                     int *valueLength) = 0;
  virtual void SetGameDetailedAttributes(int count, int keyLength,
                                         int valueLength) = 0;
  virtual void GetGameDetailedAttributes(int *count, int *keyLength,
                                         int *valueLength) = 0;
  virtual void SetPlayerAttributes(int count, int keyLength,
                                   int valueLength) = 0;
  virtual void GetPlayerAttributes(int *count, int *keyLength,
                                   int *valueLength) = 0;
  virtual void SetUnk4C(int value) = 0;
  virtual int GetUnk4C() const = 0;
  virtual void SetUnk50(float value) = 0;
  virtual float GetUnk50() const = 0;
  virtual void SetUnk54(int value) = 0;
  virtual int GetUnk54() const = 0;
  virtual ~FeslUnknown_004240A0(); // 0x004240A0 (scalar deleting)
};

} // namespace Fesl
