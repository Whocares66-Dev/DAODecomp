#include <vector>
#include "ECBase/ECDynArray.h"
#include "Gff4/File.h"
#include "GraphicsStructures/MeshBuilderXML2.h"
#include "XMLParser2/XMLBuilderBase.h"
#include "Multithreading/SynchSafePointer.h"
#include "XMLParser2/IBuilder.h"
#include "Gff4/FlatFile.h"

template<> std::vector<void*>::vector(size_type count);

// FUNCTION: 0x00581200
Multithreading::SynchSafePointer<int> GraphicsStructures::MeshBuilderXML2::TakeResult()
{
    if (!field14)
        return Multithreading::SynchSafePointer<int>(0);
    Multithreading::SynchSafePointer<int> local(field8);
    field14 = false;
    field8 = (int*)0;
    return local;
}

// FUNCTION: 0x005831F0
GraphicsStructures::MeshBuilderXML2::MeshBuilderXML2(XMLParser2::IXMLParser* parser, void* device)
    : XMLParser2::XMLBuilderBase(parser), field8(0), device(device), field14(false),
      field1C(0), field2C(false), field30(0), field34(0), field38(0), field3C(0), field40(0),
      mesh(0x4853454d, 0x312e3056), field_F0(0)
{
    DefineMeshTemplates();
}
