#pragma once
#include <vector>
#include "ECBase/ECString.h"
#include "Renderer/SubmissionQueue.h"
#include "Graphics/IRenderableNode.h"

#include "ECBase/ECDynArray.h"
#include "Renderer/SubmissionGroup.h"
namespace Graphics { class IRenderableNode; }
namespace Renderer
{
class SubmissionQueueProgram : public SubmissionQueue
{
  public:
    virtual void AddAll(ECBase::ECDynArray<Graphics::IRenderableNode *> *items)
    {
        AddAllItems(items);
    }
    ECBase::ECDynArray<SubmissionGroup *> groupsA; // +0x08
    ECBase::ECString name;                         // +0x18
    unsigned groupCount, flags38;
    int unk3C;
    unsigned version;                                  // +0x40: serial in the high word, revision in the low word
    ECBase::ECDynArray<SubmissionGroup *> groupsB;     // +0x44
    ECBase::ECDynArray<SubmissionGroup *> *activeList; // +0x54
    static unsigned s_nextSerial;
    SubmissionQueueProgram();
    virtual ~SubmissionQueueProgram();
    virtual void Submit(Graphics::IRenderableNode *);
    virtual void Remove(ECBase::ECDynArray<Graphics::IRenderableNode *> *);
    virtual void Render(RenderContext *);
    virtual void Clear();
    void BumpVersion();
    void SetActiveList(unsigned);
    void RemoveObject(Graphics::IRenderableNode *);
    void DeleteGroups(bool);
    void Classify(Graphics::IRenderableNode *);
    SubmissionGroup *AddGroup();
    void Clear(bool);
    void RebuildFilteredPasses();
    void Reset();
    void MakeDefault();
    bool LoadXml(const ECBase::ECString &);
    void UpdateFilteredPasses();
    bool Load(ECBase::ECString *, bool);
};
} // namespace Renderer

namespace Renderer
{
class SubmissionGroupList
{
  public:
    int pad0;
    SubmissionGroup **first;
    SubmissionGroup **last;
};
} // namespace Renderer

namespace Renderer
{
struct SubmissionQueueRange
{
    int pad;
    void **first;
    void **last;
    unsigned size() const
    {
        return first == 0 ? 0 : (unsigned)(last - first);
    }
};
} // namespace Renderer

namespace Renderer
{
class SubmissionQueueGroup
{
  public:
    int pad0[4];
    std::vector<int> items;
};
} // namespace Renderer

namespace Renderer
{
class IAffinityDirective;
IAffinityDirective *CreateAffinityDirective(int a, void *b);
}

extern const unsigned int DAT_00AF046C;

#include "Resources.h"
#include "XMLParser2/IXMLParser.h"

namespace XMLParser2
{
IXMLParser *__cdecl CreateXMLParser(void *buffer, unsigned int length);
void __cdecl DestroyXMLParser(IXMLParser *parser);
} // namespace XMLParser2

#include "Renderer/SQProgramBuilderXML2.h"
