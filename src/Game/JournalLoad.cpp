#include "Journal.h"
#include "PlotGroup.h"
#include "TlkString.h"
#include "Gff4/BlockRef.h"
#include "CClientExoApp.h"
#include "IGUISystem.h"
#include "GUI/GUILoading.h"

unsigned short g_plotGroupLastId = 65535;
extern CClientExoApp *g_clientExoApp;

template <> inline __declspec(noinline) unsigned short SmartData::Attribute<unsigned short>::Get() const throw()
{
    return this->value;
}

// FUNCTION: 0x006F7290
void Journal::ReadFromSave(Gff4::BlockRef *save)
{
    if (save->block == 0)
    {
        return;
    }

    if (save->HasField(0x408d))
    {
        Gff4::BlockRef groupList;
        save->GetStructListField(&groupList, 0x408d);
        if (groupList.block != 0)
        {
            unsigned int count = groupList.GetListCount();
            g_plotGroupLastId = 0xFFFF;
            Gff4::BlockRef elem;
            for (unsigned int i = 0; i < count; ++i)
            {
                Gff4::BlockRef tmp;
                const Gff4::BlockRef *__restrict source =
                    static_cast<const Gff4::BlockRef *>(groupList.GetStructListElement(&tmp, i));
                elem = *source;
                if (elem.block != 0)
                {
                    void *const groupNameDefault = 0;
                    ECBase::ECString name =
                        elem.GetStringById(0x408e, *reinterpret_cast<const ECBase::ECString *>(&groupNameDefault));
                    PlotGroup *group = AddPlotGroup(name, LocString());
                    if (group != 0)
                    {
                        short priorityDefault = 0;
                        group->priority.Set(elem.GetUInt16(0x4091, &priorityDefault));
                        unsigned char currentExpandedDefault = 0;
                        group->expandedInCurrentQuests.Set(elem.GetUInt8(0x408f, &currentExpandedDefault) != 0);
                        unsigned char completedExpandedDefault = 0;
                        group->expandedInCompletedQuests.Set(elem.GetUInt8(0x4090, &completedExpandedDefault) != 0);
                        if (g_plotGroupLastId == 0xFFFF ||
                            (group->priority.Get() != 0xFFFF && group->priority.Get() > g_plotGroupLastId))
                        {
                            g_plotGroupLastId = group->priority.Get();
                        }
                    }
                }
            }
        }
    }

    Gff4::BlockRef activeList;
    save->GetStructListField(&activeList, 0x4079);
    if (activeList.block != 0)
    {
        Gff4::BlockRef elem;
        elem.block = 0;
        elem.blockOffset = 0;
        elem.offset = 0;
        unsigned int count = activeList.GetListCount();
        for (unsigned int i = 0; i < count; ++i)
        {
            Gff4::BlockRef tmp;
            elem = *static_cast<Gff4::BlockRef *>(activeList.GetStructListElement(&tmp, i));
            if (elem.block != 0)
            {
                void *const resRefDefault = 0;
                ECBase::ECString resRef =
                    elem.GetStringById(0x407e, *reinterpret_cast<const ECBase::ECString *>(&resRefDefault));
                void *nameDefault = 0;
                LocString name = elem.GetTlkString(0x407b, *reinterpret_cast<const LocString *>(&nameDefault));
                void *descriptionDefault = 0;
                LocString description =
                    elem.GetTlkString(0x407c, *reinterpret_cast<const LocString *>(&descriptionDefault));
                void *const parentPlotDefault = 0;
                ECBase::ECString parentPlot =
                    elem.GetStringById(0x407d, *reinterpret_cast<const ECBase::ECString *>(&parentPlotDefault));
                void *const areaTagDefault = 0;
                ECBase::ECString areaTag =
                    elem.GetStringById(0x4080, *reinterpret_cast<const ECBase::ECString *>(&areaTagDefault));
                ECBase::ECString offerId("");
                if (!elem.IsFieldUnset(0x409d))
                {
                    void *const offerIdDefault = 0;
                    offerId = elem.GetStringById(0x409d, *reinterpret_cast<const ECBase::ECString *>(&offerIdDefault));
                }
                bool completed = false;
                if (elem.HasField(0x408b))
                {
                    completed = false;
                    completed = elem.GetUInt8(0x408b, reinterpret_cast<unsigned char *>(&completed)) != 0;
                }
                ECBase::ECString areaName("");
                if (elem.HasField(0x408c))
                {
                    areaName = elem.GetStringById(0x408c, L"");
                }
                bool updated = false;
                if (elem.HasField(0x409c))
                {
                    updated = false;
                    updated = elem.GetUInt8(0x409c, reinterpret_cast<unsigned char *>(&updated)) != 0;
                }
                UpdateEntry(resRef, name, description, parentPlot, areaTag, offerId, areaName, completed, updated);
            }
        }
    }

    Gff4::BlockRef completedList;
    save->GetStructListField(&completedList, 0x407a);
    if (completedList.block != 0)
    {
        Gff4::BlockRef elem;
        elem.block = 0;
        elem.blockOffset = 0;
        elem.offset = 0;
        unsigned int count = completedList.GetListCount();
        for (unsigned int i = 0; i < count; ++i)
        {
            Gff4::BlockRef tmp;
            elem = *static_cast<Gff4::BlockRef *>(completedList.GetStructListElement(&tmp, i));
            if (elem.block != 0)
            {
                void *const resRefDefault = 0;
                ECBase::ECString resRef =
                    elem.GetStringById(0x407e, *reinterpret_cast<const ECBase::ECString *>(&resRefDefault));
                void *nameDefault = 0;
                LocString name = elem.GetTlkString(0x407b, *reinterpret_cast<const LocString *>(&nameDefault));
                void *descriptionDefault = 0;
                LocString description =
                    elem.GetTlkString(0x407c, *reinterpret_cast<const LocString *>(&descriptionDefault));
                void *const parentPlotDefault = 0;
                ECBase::ECString parentPlot =
                    elem.GetStringById(0x407d, *reinterpret_cast<const ECBase::ECString *>(&parentPlotDefault));
                void *const areaTagDefault = 0;
                ECBase::ECString areaTag =
                    elem.GetStringById(0x4080, *reinterpret_cast<const ECBase::ECString *>(&areaTagDefault));
                ECBase::ECString offerId("");
                if (!elem.IsFieldUnset(0x409d))
                {
                    void *const offerIdDefault = 0;
                    offerId = elem.GetStringById(0x409d, *reinterpret_cast<const ECBase::ECString *>(&offerIdDefault));
                }
                bool completed = false;
                if (elem.HasField(0x408b))
                {
                    completed = false;
                    completed = elem.GetUInt8(0x408b, reinterpret_cast<unsigned char *>(&completed)) != 0;
                }
                ECBase::ECString areaName("");
                if (elem.HasField(0x408c))
                {
                    areaName = elem.GetStringById(0x408c, L"");
                }
                bool updated = true;
                UpdateEntry(resRef, name, description, parentPlot, areaTag, offerId, areaName, completed, updated);
                CompletePlot(resRef, false);
            }
        }
    }

    if (save->HasField(0x408a))
    {
        Gff4::BlockRef orphanList;
        save->GetStructListField(&orphanList, 0x408a);
        if (orphanList.block != 0)
        {
            Gff4::BlockRef elem;
            elem.block = 0;
            elem.blockOffset = 0;
            elem.offset = 0;
            unsigned int count = orphanList.GetListCount();
            for (unsigned int i = 0; i < count; ++i)
            {
                Gff4::BlockRef tmp;
                elem = *static_cast<Gff4::BlockRef *>(orphanList.GetStructListElement(&tmp, i));
                if (elem.block != 0)
                {
                    void *const resRefDefault = 0;
                    ECBase::ECString resRef =
                        elem.GetStringById(0x407e, *reinterpret_cast<const ECBase::ECString *>(&resRefDefault));
                    void *nameDefault = 0;
                    LocString name = elem.GetTlkString(0x407b, *reinterpret_cast<const LocString *>(&nameDefault));
                    void *descriptionDefault = 0;
                    LocString description =
                        elem.GetTlkString(0x407c, *reinterpret_cast<const LocString *>(&descriptionDefault));
                    void *const parentPlotDefault = 0;
                    ECBase::ECString parentPlot =
                        elem.GetStringById(0x407d, *reinterpret_cast<const ECBase::ECString *>(&parentPlotDefault));
                    void *const areaTagDefault = 0;
                    ECBase::ECString areaTag =
                        elem.GetStringById(0x4080, *reinterpret_cast<const ECBase::ECString *>(&areaTagDefault));
                    ECBase::ECString offerId("");
                    if (!elem.IsFieldUnset(0x409d))
                    {
                        void *const offerIdDefault = 0;
                        offerId =
                            elem.GetStringById(0x409d, *reinterpret_cast<const ECBase::ECString *>(&offerIdDefault));
                    }
                    AddEntry(resRef, name, description, parentPlot, areaTag, offerId);
                }
            }
        }
    }

    Gff4::BlockRef destList;
    save->GetStructListField(&destList, 0x4081);
    if (destList.block != 0)
    {
        unsigned int count = destList.GetListCount();
        Gff4::BlockRef elem;
        for (unsigned int i = 0; i < count; ++i)
        {
            Gff4::BlockRef tmp;
            const Gff4::BlockRef *__restrict source =
                static_cast<const Gff4::BlockRef *>(destList.GetStructListElement(&tmp, i));
            elem = *source;
            if (elem.block != 0)
            {
                void *const tagDefault = 0;
                ECBase::ECString tag =
                    elem.GetStringById(0x4082, *reinterpret_cast<const ECBase::ECString *>(&tagDefault));
                Gff4::BlockRef guids;
                elem.GetStructFieldRef(&guids, 0x4083);
                unsigned int guidCount = guids.GetListCount();
                for (unsigned int j = 0; j < guidCount; ++j)
                {
                    ECBase::ECString guid = guids.GetListElementString(j);
                    AddPlotDestination(&tag, &guid, false);
                }
            }
        }
    }

    if (save->HasField(0x4084))
    {
        Gff4::BlockRef convList;
        save->GetStructListField(&convList, 0x4084);
        if (convList.block != 0)
        {
            Gff4::BlockRef elem;
            elem.block = 0;
            elem.blockOffset = 0;
            elem.offset = 0;
            unsigned int count = convList.GetListCount();
            for (unsigned int i = 0; i < count; ++i)
            {
                Gff4::BlockRef tmp;
                elem = *static_cast<Gff4::BlockRef *>(convList.GetStructListElement(&tmp, count - i - 1));
                if (elem.block != 0)
                {
                    Gff4::BlockRef lines;
                    elem.GetStructListField(&lines, 0x4085);
                    if (lines.block != 0)
                    {
                        unsigned int lineCount = lines.GetListCount();
                        if (lineCount > 0)
                        {
                            BeginConversationRecord();
                            Gff4::BlockRef lineElem;
                            for (unsigned int j = 0; j < lineCount; ++j)
                            {
                                Gff4::BlockRef tmp2;
                                const Gff4::BlockRef *__restrict source =
                                    static_cast<const Gff4::BlockRef *>(lines.GetStructListElement(&tmp2, j));
                                lineElem = *source;
                                if (lineElem.block != 0)
                                {
                                    unsigned int lineStrRefDefault = 0;
                                    unsigned int lineStrRef = lineElem.GetRawDword(0x4087, &lineStrRefDefault);
                                    unsigned int playerDefault = 0;
                                    bool isPlayer = lineElem.GetUInt8(
                                                        0x4088, reinterpret_cast<unsigned char *>(&playerDefault)) != 0;
                                    if (isPlayer)
                                    {
                                        AddPlayerConversationLine(lineStrRef);
                                    }
                                    else
                                    {
                                        unsigned int speakerDefault = 0;
                                        unsigned int speaker = lineElem.GetRawDword(0x4086, &speakerDefault);
                                        AddConversationLine(speaker, lineStrRef);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    save->GetTlkString(0x407f, LocString()).CopyTo(&storyText);
    ECBase::ECString activePlotName = save->GetStringById(0x407e, L"");
    SetActivePlot(&activePlotName);
    GUI::GUILoading *loading = static_cast<GUI::GUILoading *>(g_clientExoApp->guiSystem->Scene(0xe));
    if (loading != 0)
    {
        storyText.CopyTo(loading->GUILoading_data.GetValueAddress());
        loading->GUILoading_data.NotifyObservers();
    }
}
