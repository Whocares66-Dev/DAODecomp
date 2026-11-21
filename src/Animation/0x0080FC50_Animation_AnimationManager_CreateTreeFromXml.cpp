#include <windows.h>
namespace General { class SafePointer { public: SafePointer& Assign(void*); }; }
namespace Multithreading { class SynchSafePointer : public General::SafePointer { public: SynchSafePointer(void*); ~SynchSafePointer(); void* target; int unk4; }; }
namespace Gff4 { class ImageView { public: void* data; unsigned int size; void* GetRootStructReader(void*); }; }
class XMLParserBase { public: virtual void vf00(); virtual bool vf04(); };
namespace XMLParser2 { XMLParserBase* __cdecl CreateXMLParser(void*, unsigned int); void __cdecl DestroyXMLParser(XMLParserBase*); }
void* __cdecl operator new(unsigned int);
namespace Animation {
class AnimationTree { public: AnimationTree(void*, void*, int); char pad[0x8c]; };
class AnimationTreeBuilder { public: char pad0[0x5c]; AnimationTreeBuilder(void*); ~AnimationTreeBuilder(); void LinkParents(); bool WriteGff(void**, unsigned int*, unsigned int); };
class AnimationManager { public: Multithreading::SynchSafePointer CreateTreeFromXml(void*, unsigned int); };
}
// FUNCTION: 0x0080FC50
Multithreading::SynchSafePointer Animation::AnimationManager::CreateTreeFromXml(void* xml, unsigned int size)
{
    Multithreading::SynchSafePointer result(0);
    XMLParserBase* parser = XMLParser2::CreateXMLParser(xml, size);
    AnimationTreeBuilder builder(parser);
    if (parser->vf04()) {
        builder.LinkParents();
        void* data = 0;
        unsigned int length = 0;
        builder.WriteGff(&data, &length, 0x20204350);
        Gff4::ImageView view;
        view.data = data;
        view.size = length;
        if (data && length > 0x1c && *(unsigned int*)data == 0x20464647 && ((unsigned int*)data)[1] == 0x302e3456) {
            int buf[4];
            view.GetRootStructReader(buf);
            AnimationTree* tree = new AnimationTree(buf, data, 1);
            result.Assign(tree);
        }
    }
    XMLParser2::DestroyXMLParser(parser);
    return result;
}



