#pragma once
namespace Fesl
{
// 0x0042E390 cancels transactions belonging to an object, via 0x00429F00.
class TxnPacket;
class TransactionCanceller
{
  public:
    void CancelByOwner(const void *owner); // 0x0042E390
};
} // namespace Fesl
