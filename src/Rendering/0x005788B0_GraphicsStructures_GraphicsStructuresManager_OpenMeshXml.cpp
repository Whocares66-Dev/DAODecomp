#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "ECBase/ECString.h"
#include <fstream>
#include <string>

// FUNCTION: 0x005788B0
void* GraphicsStructures::GraphicsStructuresManager::OpenMeshXml(const ECBase::ECString& dir, const ECBase::ECString& name)
{
    std::wofstream* stream = new std::wofstream();
    ECBase::ECString fullName = dir + name + L".msh.xml";
    std::wstring path = fullName.c_str();
    std::string narrow(path.begin(), path.end());
    stream->open(narrow.c_str(), std::ios::out);
    *stream << L"<?xml version=\"1.0\" ?>\n";
    *stream << L"<ModelMeshData Name=\"" << name.c_str() << L"\" Version=\"1\">\n";
    return stream;
}
