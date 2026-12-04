#include "Command.h"
#include "CSCommandHandler.h"
#include "CCItem.h"
#include "CClientExoApp.h"
#include "CResGFF.h"
#undef GetObject // windows.h (through CResGFF.h's Resources.h) maps it to
                 // GetObjectA; the member is CDataArrays::GetObject
#include "ECBase/ECString.h"
#include "LocString.h"
#include "Gff4/Template.h"
#include "Gff4/RootedFile.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
#undef GetObject
extern CRules *g_rules;

// From src/Game/0x00741F10_Command_Command.cpp
// FUNCTION: 0x00741F10
Command::Command()
{
    sequence = 0;
    type = 0;
    data = 0;
    signalComplete = 1;
    isStatic = 0;
    playerIssued = 0;
}

// From src/Game/0x00741F30_Command_Command_constCommand.cpp
// FUNCTION: 0x00741F30
Command::Command(const Command &source)
{
    sequence = source.sequence;
    type = source.type;
    data = new CDataArrays(*source.data);
    signalComplete = source.signalComplete;
    isStatic = source.isStatic;
    playerIssued = source.playerIssued;
}

// From src/Game/0x00741FC0_Command_CopyFrom.cpp
// FUNCTION: 0x00741FC0
Command *Command::CopyFrom(const Command *source)
{
    sequence = source->sequence;
    type = source->type;
    if (source->data != 0)
    {
        if (data != 0)
        {
            delete data;
        }
        data = new CDataArrays(*source->data);
    }
    signalComplete = source->signalComplete;
    isStatic = source->isStatic;
    playerIssued = source->playerIssued;
    return this;
}

// From src/Game/0x00742060_Command_FreeData.cpp
// FUNCTION: 0x00742060
void Command::FreeData()
{
    if (data)
    {
        delete data;
        data = 0;
    }
}

// From src/Game/0x00742080_Command_SetSequence.cpp
// FUNCTION: 0x00742080
void Command::SetSequence(unsigned short sequence)
{
    this->sequence = sequence;
}

// FUNCTION: 0x007468C0
Command *CSCommandHandler::NewCommand()
{
    Command *cmd = static_cast<CommandPool *>(&pool)->AllocateCommand();
    unsigned short seq = nextSequence;
    unsigned short use;
    if (seq > 0)
    {
        use = seq;
        nextSequence = seq + 1;
    }
    else
    {
        use = 1;
        nextSequence = use;
    }
    cmd->SetSequence(use);
    return cmd;
}

// From src/Game/0x00742090_Command_SetType.cpp
// FUNCTION: 0x00742090
void Command::SetType(unsigned char t)
{
    type = t;
}

// From src/Game/0x007420A0_Command_operator.cpp
// FUNCTION: 0x007420A0
int Command::operator==(const Command &other) const
{
    if (type != other.type)
    {
        return 0;
    }
    if (sequence != other.sequence)
    {
        return 0;
    }
    if (isStatic != other.isStatic)
    {
        return 0;
    }
    CDataArrays *d = data;
    if (d != 0)
    {
        CDataArrays *o = other.data;
        if (o != 0)
        {
            if (d->NotEquals(o))
            {
                return 0;
            }
        }
    }
    return 1;
}

// From src/Game/0x007420F0_Command_RespectsHoldPosition.cpp
// FUNCTION: 0x007420F0
int Command::RespectsHoldPosition()
{
    unsigned int local;
    unsigned char *out = (unsigned char *)&local + 3;
    *out = 0;
    g_rules->GetBool(0x5e, this->type, 0x60ba01ed, out);
    return *out;
}

// From src/Game/0x007439C0_Command_Write.cpp
// FUNCTION: 0x007439C0
int Command::Write(CResGFF *gff, void *a2, Gff4::BlockRef &a3)
{
    Gff4::BlockRef *blk = &a3;
    if (blk->block != 0)
    {
        blk->SetUInt8(0x4152, &type);
        blk->SetUInt16(0x4153, &sequence);
        unsigned char temp = (unsigned char)isStatic;
        blk->SetUInt8(0x4154, &temp);
        if (blk->HasField(0x4156))
        {
            temp = (unsigned char)playerIssued;
            blk->SetUInt8(0x4156, &temp);
        }
        if (data != 0)
        {
            Gff4::BlockRef local = blk->GetStructField(0x4155);
            if (local.block != 0)
            {
                data->WriteToSave(0, 0, &local);
                return 1;
            }
        }
    }
    else
    {
        int structIndex;
        gff->AddStructField(&structIndex, a2, "CommandNode", 0x7594);
        gff->WriteFieldBYTE((void *)&structIndex, type, "CommandId");
        gff->WriteFieldWORD((void *)&structIndex, sequence, "Id");
        gff->WriteFieldBYTE((void *)&structIndex, (unsigned char)isStatic, "Static");
        if (data != 0)
        {
            int local[3];
            local[0] = 0;
            local[1] = 0;
            local[2] = 0;
            data->WriteToSave(gff, (unsigned int)&structIndex, local);
        }
    }
    return 1;
}

// From src/Game/0x00743B20_Command_GetIconName.cpp
// FUNCTION: 0x00743B20
ECBase::ECString Command::GetIconName()
{
    unsigned char flag = 0;

    g_rules->GetBool(0x5e, type, 0x749a882a, &flag);
    if (flag)
    {
        ECBase::ECString result(L"");
        if (type == 0x19)
        {
            if (data)
            {
                CClientExoApp *app = g_clientExoApp;
                CCItem *item = app->GetItemById(data->GetObject(1));
                if (item)
                    result = item->GetIconName();
                else
                {
                    int v = data->GetInteger(0);
                    g_rules->GetString(1, v, 0xbcddb871, &result);
                }
            }
        }
        else
            g_rules->GetString(0x5e, type, 0xbcddb871, &result);
        return result;
    }
    return ECBase::ECString(L"");
}

// From src/Game/0x00744A80_Command_GetDisplayName.cpp
// FUNCTION: 0x00744A80
LocString Command::GetDisplayName()
{
    unsigned int stringId;
    unsigned char hasName = 0;
    g_rules->GetBool(0x5e, type, 0x749a882a, &hasName);
    if (hasName)
    {
        if (type == 0x19 && (stringId = 0, data))
        {
            unsigned int row = data->GetInteger(0);
            g_rules->GetInt(1, row, 0x3273f70d, (int *)&stringId);
            if (stringId != 0)
                return LocString(stringId);
            ECBase::ECString a;
            g_rules->GetString(1, row, 0xb49ca166, &a);
            return LocString((L"?(" + a + L")").c_str());
        }
        else
        {
            unsigned int id2 = 0;
            g_rules->GetInt(0x5e, type, 0x406341be, (int *)&id2);
            if (id2 != 0)
                return LocString(id2);
            ECBase::ECString d;
            g_rules->GetString(0x5e, type, 0xb49ca166, &d);
            return LocString((L"?(" + d + ")").c_str());
        }
    }
    return LocString();
}

// From src/Game/0x00744DF0_Command_Read.cpp
// FUNCTION: 0x00744DF0
int Command::Read(CResGFF *dataNode, int key, Gff4::BlockRef &gffStruct)
{
    unsigned char def;
    Gff4::BlockRef local;
    if (gffStruct.block != 0)
    {
        Gff4::BlockRef *blk = &gffStruct;
        def = 0;
        SetType(blk->GetUInt8(0x4152, &def));
        def = 0;
        int v = blk->GetUInt8(0x4154, &def);
        isStatic = v;
        if (blk->HasField(0x4156))
        {
            def = 0;
            int v2 = blk->GetUInt8(0x4156, &def);
            playerIssued = v2;
        }
        Gff4::BlockRef child = blk->GetStructField(0x4155);
        if (child.block == 0)
        {
            return true;
        }
        if (data == 0)
        {
            data = new CDataArrays();
        }
        data->ReadFromSave(0, 0, &child);
        return true;
    }
    int handle;
    dataNode->GetStruct(&handle, (unsigned int *)key, "CommandNode");
    def = dataNode->ReadFieldBYTE((unsigned int *)&handle, "CommandId", &key, 0);
    if (key == 1)
    {
        SetType(def);
    }
    unsigned short seq = dataNode->ReadFieldWORD((unsigned int *)&handle, "Id", &key, 0);
    if (key == 1)
    {
        SetSequence(seq);
    }
    unsigned int st = dataNode->ReadFieldBYTE((unsigned int *)&handle, "Static", &key, 0);
    if (key == 1)
    {
        isStatic = st;
    }
    if (data == 0)
    {
        return true;
    }
    local.block = 0;
    local.blockOffset = 0;
    local.offset = 0;
    data->ReadFromSave(dataNode, (unsigned int)&handle, &local);
    return true;
}

// From src/Game/0x00746520_Command_BuildSaveTemplate.cpp
__forceinline void AddSaveField(Gff4::Template &t, unsigned int id, unsigned int type)
{
    t.AddField(id, Gff4::FieldType(type));
}
// FUNCTION: 0x00746520
int __cdecl Command::BuildSaveTemplate(void *builder)
{
    Gff4::Template t(0x31444d43);
    AddSaveField(t, 0x4152, 0);
    AddSaveField(t, 0x4153, 2);
    AddSaveField(t, 0x4154, 0);
    AddSaveField(t, 0x4156, 0);
    AddSaveField(t, 0x4155, CDataArrays::DefineSaveStruct(builder) | 0x40000000);
    return ((Gff4::RootedFile *)builder)->AddTemplate(&t);
}
