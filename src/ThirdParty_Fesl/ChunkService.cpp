// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "Fesl/ChunkService.h"
#include "ServiceHubImpl.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/LegacyCommand.h"
#include "DirtySDK/TagField.h"
#include <string.h>
#include "Fesl/FeslUnknown_00420960.h"

namespace Fesl
{
const char *g_chunkDomain = "chunk";
HandlerKey g_chunkCmdGetNextChunk = {g_chunkDomain, "GetNextChunk", 0};
LegacyCommand g_chunkCmdExpireAllChunks = {g_chunkDomain, "ExpireAllChunks", 0};
unsigned char g_chunkCommandsInitialized;
LegacyCommand *g_chunkCommandTable[] = {
    reinterpret_cast<LegacyCommand *>(&g_chunkCmdGetNextChunk),
    &g_chunkCmdExpireAllChunks,
    0,
};

// FUNCTION: 0x00421660 Fesl::HubService::`scalar deleting destructor'

// FUNCTION: 0x00426DE0
ChunkService::ChunkService(ServiceHubImpl *hub) throw() : HubService(hub)
{
    if (!g_chunkCommandsInitialized)
    {
        g_chunkCmdGetNextChunk.name = g_chunkDomain;
        g_chunkCmdGetNextChunk.qualifier = "GetNextChunk";
        g_chunkCmdGetNextChunk.id = 0;
        g_chunkCmdExpireAllChunks.context = g_chunkDomain;
        g_chunkCmdExpireAllChunks.name = "ExpireAllChunks";
        g_chunkCmdExpireAllChunks.code = 0;
        g_chunkCommandsInitialized = 1;
    }
}

static __forceinline bool ReadTxn(TxnPacket *fields, char *buffer)
{
    const char *field = fields->Find("TXN");
    if (field)
    {
        DirtySDK::TagFieldGetString(field, buffer, 32, "");
        return true;
    }
    return false;
}

// FUNCTION: 0x00426E50
LegacyCommand *ChunkService::vf04(TxnPacket *fields)
{
    char buffer[32];
    if (!ReadTxn(fields, buffer))
        return 0;
    LegacyCommand **entry = g_chunkCommandTable;
    while (*entry)
    {
        if (strcmp((*entry)->name, buffer) == 0)
            return *entry;
        ++entry;
    }
    return 0;
}

// FUNCTION: 0x00426F00
void ChunkService::FUN_00426F00(TxnPacket *fields)
{
    const char *txn = g_chunkCmdGetNextChunk.qualifier;
    fields->Clear();
    fields->SetMessageType(0x63686e6b);
    fields->SetString("TXN", txn);
}

// FUNCTION: 0x00426F30
void ChunkService::FUN_00426F30(TxnPacket *fields)
{
    const char *txn = g_chunkCmdExpireAllChunks.name;
    fields->Clear();
    fields->SetMessageType(0x63686e6b);
    fields->SetString("TXN", txn);
}

::TransactorImpl *ChunkService::vf00()
{
    return GetHub()->feslTransactor;
}

} // namespace Fesl
