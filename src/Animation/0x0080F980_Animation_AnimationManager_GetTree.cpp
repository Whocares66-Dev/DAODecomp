#include "Animation/AnimationManager.h"
#include "Animation/AnimationTree.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include <new>

class XMLParserBase { public: virtual void vf00(); virtual bool vf04(); };
namespace XMLParser2 { XMLParserBase* __cdecl CreateXMLParser(void*, unsigned int); void __cdecl DestroyXMLParser(XMLParserBase*); }
extern int DAT_00AF046C;
namespace Animation {
class AnimationTreeBuilder { public: char pad[0x5c]; AnimationTreeBuilder(void*); ~AnimationTreeBuilder(); void LinkParents(); bool WriteGff(void**, unsigned int*, unsigned int); };
}
struct SmallImage { void* data; unsigned int size; };
// FUNCTION: 0x0080F980
Multithreading::SynchSafePointer<Animation::AnimationTree> Animation::AnimationManager::GetTree(const ECBase::ECString& name) {
    Multithreading::SynchSafePointer<AnimationTree> tree = FindTree(name);
    if (tree.target) return tree;
    Resources res = Resources::Find((void*)&name, DAT_00AF046C);
    if (res.resource) {
        SmallImage image;
        unsigned int size = res.Size();
        image.data = res.Data();
        image.size = size;
        if (image.data && image.size > 0x1c && *(unsigned int*)image.data == 0x20464647 && ((unsigned int*)image.data)[1] == 0x302e3456) {
            Gff4::StructReader sr;
            ((Gff4::ImageView*)&image)->GetRootStructReader(&sr);
            AnimationTree* t = new AnimationTree(&sr, res);
            tree = t;
        } else {
            XMLParserBase* parser = XMLParser2::CreateXMLParser(res.Data(), res.Size());
            AnimationTreeBuilder builder(parser);
            if (parser->vf04()) {
                builder.LinkParents();
                void* outData = 0;
                unsigned int outSize = 0;
                builder.WriteGff(&outData, &outSize, 0x20204350);
                SmallImage view; view.data = outData; view.size = outSize;
                if (static_cast<unsigned char>(((Gff4::StructReader*)&view)->HasGff4Header())) {
                    int aux[4];
                    ((Gff4::ImageView*)&view)->GetRootStructReader(aux);
                    AnimationTree* t = new AnimationTree(aux, outData);
                    tree = t;
                }
            }
            XMLParser2::DestroyXMLParser(parser);
        }
    }
    if (tree.target) {
        HandleArgument<AnimationTree> handle = { &tree };
        RegisterTree(handle, name);
    }
    return tree;
}
