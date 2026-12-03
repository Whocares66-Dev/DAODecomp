#include "CurrentActionQueue.h"
#include "AIMaster.h"
#include "CClientExoApp.h"
#include "CSCommandHandler.h"
#include "CSSubActionHandler.h"
#include "Command.h"
#include "CommandPool.h"
#include "Gff4/BlockRef.h"
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include "SubAction.h"
#include "SubActionPool.h"

#undef TypeWord

template <> inline __declspec(noinline) std::pair<std::list<SubAction *>::iterator, bool>::pair() : first(), second()
{
}
template __declspec(noinline) std::list<SubAction *>::size_type std::list<SubAction *>::size() const;

static __forceinline void AddSaveField(Gff4::Template &tmpl, unsigned int id, unsigned int word)
{
    tmpl.AddField(id, Gff4::FieldType(word));
}

// FUNCTION: 0x00743D80
void CurrentActionQueue::WriteBlank(void *structRef)
{
    Gff4::BlockRef list;
    Gff4::BlockRef *ref = static_cast<Gff4::BlockRef *>(structRef);
    Gff4::Handle commandRef = ref->GetReferenceField(0x4150);
    reinterpret_cast<Gff4::BlockRef *>(&commandRef)->SetReferenceNull();
    ref->GetStructListField(&list, 0x415a);
    if (list.block != 0)
    {
        list.ResizeList(0);
    }
}

// FUNCTION: 0x00745110
void CurrentActionQueue::Write(void *gffStruct)
{
    Gff4::BlockRef *target = static_cast<Gff4::BlockRef *>(gffStruct);
    {
        bool keep = false;
        Gff4::Handle ref = target->GetReferenceField(0x4150);
        Gff4::BlockRef *commandRef = reinterpret_cast<Gff4::BlockRef *>(&ref);
        if (command != 0)
        {
            commandRef->AllocateReferenced();
            Gff4::Handle resolved = commandRef->ResolveReference();
            if (resolved.block != 0)
            {
                keep = command->Write(0, 0, reinterpret_cast<Gff4::BlockRef &>(resolved)) != 0;
            }
        }
        if (!keep)
        {
            commandRef->SetReferenceNull();
        }
    }
    Gff4::BlockRef list;
    Gff4::BlockRef out;
    target->GetStructListField(&list, 0x415a);
    if (list.block != 0)
    {
        unsigned int count = subActions.size();
        list.ResizeList(count);
        if (!subActions.empty())
        {
            unsigned int index = 0;
            Gff4::BlockRef element(0, 0, Gff4::TypeWord(0));
            ECBase::ECList<SubAction *>::Cursor cursor;
            SubAction *action = *subActions.GetFirst(&cursor);
            while (cursor.second == true)
            {
                element = *static_cast<Gff4::BlockRef *>(list.GetStructListElement(&out, index));
                if (element.block != 0)
                {
                    action->Write(&element);
                }
                action = *subActions.GetNext_0xC(&cursor);
                ++index;
            }
        }
    }
}

// FUNCTION: 0x00745240
void CurrentActionQueue::RemoveSubAction(void *command)
{
    subActions.ListRemoveValue(reinterpret_cast<SubAction *const *>(&command));
}

// FUNCTION: 0x00745AE0
CurrentActionQueue::CurrentActionQueue() : subActions(0)
{
    command = 0;
    clearedWhileRunning = 0;
    running = 0;
}

static __forceinline void ReleaseSubAction(CSSubActionHandler *handler, SubAction *action)
{
    handler->pool.Release(reinterpret_cast<unsigned int *>(&action));
}

// FUNCTION: 0x00745B10
void CurrentActionQueue::ReleaseSubActions()
{
    CSSubActionHandler *handler = g_clientExoApp->aiMaster->subActionHandler;
    ECBase::ECList<SubAction *>::Cursor cursor;
    SubAction *elem = *subActions.GetFirst(&cursor);
    while (cursor.second == true)
    {
        SubAction *next = *subActions.GetNext_0xC(&cursor);
        if (elem != running)
        {
            subActions.ListRemoveValue(&elem);
            ReleaseSubAction(handler, elem);
            elem = next;
        }
        else
        {
            clearedWhileRunning = 1;
        }
    }
}

// FUNCTION: 0x00745C50
CurrentActionQueue::~CurrentActionQueue()
{
    ReleaseSubActions();
    if (command != 0)
    {
        g_clientExoApp->aiMaster->commandHandler->pool.Release(reinterpret_cast<unsigned int *>(&command));
        command = 0;
    }
}

// FUNCTION: 0x00746770
int __cdecl CurrentActionQueue::BuildSaveTemplate(void *builder)
{
    Gff4::Template tmpl(0x31514143);
    AddSaveField(tmpl, 0x4150, Command::BuildSaveTemplate(builder) | 0x60000000);
    AddSaveField(tmpl, 0x415a, SubAction::BuildSaveTemplate(builder) | 0xc0000000);
    return static_cast<Gff4::RootedFile *>(builder)->AddTemplate(&tmpl);
}

template <> inline __declspec(noinline) void std::list<SubAction *>::push_back(SubAction *const &_Val)
{
    _Insert(end(), _Val);
}

static __forceinline void ReleaseQueueSubAction(CSSubActionHandler *handler, SubAction *action)
{
    handler->pool.Release(reinterpret_cast<unsigned int *>(&action));
}

// FUNCTION: 0x00747100
int CurrentActionQueue::Read(void *structRef)
{
    Gff4::BlockRef *source = static_cast<Gff4::BlockRef *>(structRef);
    Gff4::BlockRef list;
    Gff4::Handle commandField = source->GetReferenceField(0x4150);
    Gff4::BlockRef &reference = reinterpret_cast<Gff4::BlockRef &>(commandField);
    if (!reference.IsReferenceNull())
    {
        Gff4::Handle resolved = reference.ResolveReference();
        if (resolved.block != 0)
        {
            CSCommandHandler *handler = g_clientExoApp->aiMaster->commandHandler;
            if (command == 0)
            {
                command = handler->NewCommand();
            }
            if (!command->Read(0, 0, reinterpret_cast<Gff4::BlockRef &>(resolved)))
            {
                handler->pool.Release(reinterpret_cast<unsigned int *>(&command));
                command = 0;
            }
        }
    }

    source->GetStructListField(&list, 0x415a);
    if (list.block != 0)
    {
        CSSubActionHandler *subHandler = g_clientExoApp->aiMaster->subActionHandler;
        unsigned int count = list.GetListCount();
        for (unsigned int index = 0; index < count; ++index)
        {
            Gff4::BlockRef element;
            list.GetStructListElement(&element, index);
            if (element.block != 0)
            {
                SubAction *action = static_cast<SubAction *>(subHandler->pool.New());
                if (action->Read(&element))
                {
                    subActions.push_back(action);
                }
                else
                {
                    ReleaseQueueSubAction(subHandler, action);
                }
            }
        }
    }
    return 1;
}
