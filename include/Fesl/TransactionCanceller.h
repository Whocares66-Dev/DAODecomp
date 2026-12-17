#pragma once
#include "TransactorImpl.h"
namespace Fesl
{
// 0x0042E390 cancels transactions belonging to an object, via 0x00429F00.
typedef ::TransactorImpl TransactionCanceller;
} // namespace Fesl
