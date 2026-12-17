// The original translation unit of the object 0x0046C720..0x0046D170 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Renderer/SubmissionQueueProgram.h"
#include "ECBase/ECDynArray.h"
#include "Renderer/ADAlways.h"
#include <new>
#include "Renderer/ADClassAffinity.h"
#include "Renderer/ADNodeShadowCasterAffinity.h"
#include "Renderer/ADNodeInvisibleShadowCasterAffinity.h"
#include "Renderer/ADIncludesSemanticAffinity.h"
#include "Renderer/ADNoShadowCastAffinity.h"
#include "Renderer/ADSemanticNameAffinity.h"
#include "Renderer/ADMaterialNameAffinity.h"
#include "Renderer/ADAttributeAffinity.h"
#include "Renderer/ADMultiPassAffinity.h"
#include "Graphics/IRenderableNode.h"
#include "Renderer/SubmissionGroup.h"

// FUNCTION: 0x0046C720
void Renderer::SubmissionQueueProgram::BumpVersion()
{
    unsigned v = version;
    version = ((v + 1) & 0x7fff) | (v & 0xffff0000);
}

// FUNCTION: 0x0046C740
void Renderer::SubmissionQueueProgram::SetActiveList(unsigned which)
{
    activeListIndex = which;
    switch (which)
    {
    case 1:
        activeList = &groupsB;
        return;
    default:
        activeList = &groupsA;
        return;
    }
}

// FUNCTION: 0x0046C760 std::vector<void *>::_Tidy

// FUNCTION: 0x0046C790
void Graphics::IRenderableNode::GetClasses(unsigned int *count, void ***data)
{
    unsigned int n = items.size();
    *count = n;
    if (n > 0)
    {
        *data = items.Begin();
    }
}

// FUNCTION: 0x0046C7F0
void Renderer::SubmissionQueueProgram::Clear()
{
    unsigned count = groupsA.size();
    SubmissionGroup **base = groupsA.Begin();
    unsigned i = 0;
    while (i < count)
    {
        base[i]->ClearObjects();
        ++i;
    }
    groupCount = 0;
}

// FUNCTION: 0x0046C870
void Renderer::SubmissionQueueProgram::RemoveObject(Graphics::IRenderableNode *obj)
{
    SubmissionQueueProgram *self = this;
    unsigned count = activeList->size();
    SubmissionGroup **items = activeList->Begin();
    for (unsigned i = 0; i < count; ++i)
    {
        if (items[i]->RemoveObject(obj))
        {
            --self->groupCount;
            return;
        }
    }
}

// FUNCTION: 0x0046C900
void Renderer::SubmissionQueueProgram::Remove(ECBase::ECDynArray<Graphics::IRenderableNode *> *objects)
{
    unsigned count = objects->size();
    Graphics::IRenderableNode **base = objects->Begin();
    for (unsigned i = 0; i < count; ++i)
    {
        RemoveObject(base[i]);
    }
}

// FUNCTION: 0x0046C970 ECBase::ECDynArray<Renderer::SubmissionGroup *>::DeleteAll
template void ECBase::ECDynArray<Renderer::SubmissionGroup *>::DeleteAll(bool);

// FUNCTION: 0x0046CA90
Renderer::SubmissionGroup::SubmissionGroup() : ECBase::ECDynArray<SubmissionStage *>(0), exclusions(0)
{
    enabled = true;
}

// FUNCTION: 0x0046CB00
void Renderer::SubmissionQueueProgram::Classify(Graphics::IRenderableNode *obj)
{
    Graphics::IRenderableNode *o = obj;
    o->items.Clear(false);
    unsigned count = activeList->size();
    SubmissionGroup **first = activeList->Begin();
    for (unsigned i = 0; i < count; ++i)
    {
        if (first[i]->Classify(obj))
            break;
    }
    o->stamp = version;
}

// FUNCTION: 0x0046CBB0
void Renderer::SubmissionQueueProgram::Submit(Graphics::IRenderableNode *obj)
{
    Graphics::IRenderableNode *o = obj;
    if (o->stamp != version)
        Classify(obj);
    unsigned int n = o->items.size();
    unsigned int count = n;
    void **data;
    o->GetClasses(&count, &data);
    for (unsigned int i = 0; i < count; ++i)
    {
        SubmissionStage *stage = static_cast<SubmissionStage *>(data[i]);
        Graphics::IRenderableNode *node = obj;
        stage->items10.push_back(node);
    }
    groupCount++;
}

// FUNCTION: 0x0046CC80
Renderer::SubmissionGroup *Renderer::SubmissionQueueProgram::AddGroup()
{
    SubmissionGroup *g = new SubmissionGroup();
    groupsA.push_back(g);
    SetActiveList(0);
    flags38 |= 1;
    return g;
}

// FUNCTION: 0x0046CD10
void Renderer::SubmissionQueueProgram::Clear(bool releaseStorage)
{
    groupsA.DeleteAll(releaseStorage);
    groupsB.Clear(false);
    SetActiveList(0);
    groupCount = 0;
    BumpVersion();
}

// FUNCTION: 0x0046CD50
void Renderer::SubmissionQueueProgram::RebuildFilteredPasses()
{
    groupsB.Clear(false);
    unsigned count = groupsA.size();
    SubmissionGroup **p = groupsA.Begin();
    for (unsigned i = 0; i < count; ++i)
    {
        if (p[i]->HasIncludes())
            groupsB.push_back(p[i]);
    }
}

// FUNCTION: 0x0046CDD0
Renderer::SubmissionQueueProgram::~SubmissionQueueProgram()
{
    Clear(true);
}

// FUNCTION: 0x0046CE50
void Renderer::SubmissionQueueProgram::Reset()
{
    Clear(false);
}

// FUNCTION: 0x0046CE60
void Renderer::SubmissionQueueProgram::MakeDefault()
{
    Clear(false);
    SubmissionGroup *group = AddGroup();
    SubmissionStage *stage = group->AddClass();
    IAffinityDirective *directive = CreateAffinityDirective(0, 0);
    stage->AddAffinityDirective(directive);
}

// FUNCTION: 0x0046CE90
bool Renderer::SubmissionQueueProgram::LoadXml(const ECBase::ECString &name)
{
    bool ok = false;
    ECBase::ECString path = name + L".sub.xml";
    Resources res = Resources::Find(path, kReadPriorityHigh);
    if (res.resource != 0)
    {
        XMLParser2::IXMLParser *parser = XMLParser2::CreateXMLParser(res.Data(), res.Size());
        SQProgramBuilderXML2 *builder = new SQProgramBuilderXML2(parser, this);
        ok = parser->Parse();
        if (ok == 1)
            ok = builder->errorCode == 0;
        XMLParser2::DestroyXMLParser(parser);
        if (builder)
            delete builder;
    }
    if (ok != 1)
        MakeDefault();
    return ok;
}

// FUNCTION: 0x0046CFD0
void Renderer::SubmissionQueueProgram::UpdateFilteredPasses()
{
    if (flags38 & 1)
    {
        RebuildFilteredPasses();
        SetActiveList(1);
        flags38 &= 0xfffffffe;
    }
}

unsigned Renderer::SubmissionQueueProgram::s_nextSerial;

// FUNCTION: 0x0046CFF0
Renderer::SubmissionQueueProgram::SubmissionQueueProgram()
    : SubmissionQueue(1), groupsA(0), groupCount(0), flags38(0), activeListIndex(0), groupsB(0)
{
    version = s_nextSerial << 16;
    s_nextSerial = (s_nextSerial + 1) & 0xffff;
    SetActiveList(0);
    MakeDefault();
}

// FUNCTION: 0x0046D0C0
void Renderer::SubmissionQueueProgram::Render(RenderContext *context)
{
    unsigned n = groupsA.size();
    SubmissionGroup **base = groupsA.Begin();
    for (unsigned i = 0; i < n; ++i)
        base[i]->Render(context);
    UpdateFilteredPasses();
}

// FUNCTION: 0x0046D140
bool Renderer::SubmissionQueueProgram::Load(ECBase::ECString *name, bool clearFirst)
{
    if (clearFirst)
    {
        Clear(true);
    }
    return LoadXml(*name);
}

namespace Renderer
{
inline ADMultiPassAffinity::ADMultiPassAffinity()
{
}

} // namespace Renderer
