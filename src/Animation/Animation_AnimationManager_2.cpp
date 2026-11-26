#include "Animation/AnimationManager.h"
#include "Animation/AnimationTree.h"
#include "Gff4/ImageView.h"

class XMLParserBase { public: virtual void vf00(); virtual bool vf04(); };
namespace XMLParser2 { XMLParserBase* __cdecl CreateXMLParser(void*, unsigned int); void __cdecl DestroyXMLParser(XMLParserBase*); }
namespace Animation {
class AnimationTreeBuilder { public: char pad0[0x5c]; AnimationTreeBuilder(void*); ~AnimationTreeBuilder(); void LinkParents(); bool WriteGff(void**, unsigned int*, unsigned int); };
}

namespace Animation {
// A view of the clip: no header yet (only the members these functions read are declared).
class ModelAnimation {
public:
    void Load();
    int pad0[11];
    unsigned char unk2c;
    unsigned char unk2d;
};
}

// From src/Animation/0x0080FC50_Animation_AnimationManager_CreateTreeFromXml.cpp
// FUNCTION: 0x0080FC50
Multithreading::SynchSafePointer<Animation::AnimationTree> Animation::AnimationManager::CreateTreeFromXml(void* xml, unsigned int size)
{
    Multithreading::SynchSafePointer<AnimationTree> result(0);
    XMLParserBase* parser = XMLParser2::CreateXMLParser(xml, size);
    AnimationTreeBuilder builder(parser);
    if (parser->vf04()) {
        builder.LinkParents();
        void* data = 0;
        unsigned int length = 0;
        builder.WriteGff(&data, &length, 0x20204350);
        unsigned int view[2];
        view[0] = (unsigned int)data;
        view[1] = length;
        if (data && length > 0x1c && *(unsigned int*)data == 0x20464647 && ((unsigned int*)data)[1] == 0x302e3456) {
            int buf[4];
            ((Gff4::ImageView*)view)->GetRootStructReader(buf);
            AnimationTree* tree = new AnimationTree(buf, data);
            result = tree;
        }
    }
    XMLParser2::DestroyXMLParser(parser);
    return result;
}

// From src/Animation/0x0080FEC0_Animation_AnimationManager_IsAdditive.cpp
// FUNCTION: 0x0080FEC0
unsigned char Animation::AnimationManager::IsAdditive(const ECBase::ECString& clipName)
{
    Multithreading::SynchSafePointer<ModelAnimation> local = this->FindAnimation(clipName);
    if (local.target == 0) {
        local = this->LoadAnimation(clipName);
    }
    if (local.target != 0) {
        Animation::ModelAnimation* m = local.Get();
        m->Load();
        return m->unk2d;
    }
    return 0;
}
