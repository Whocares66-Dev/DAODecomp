#pragma once
#include <string>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();



namespace Graphics {
class MaterialTextureDeclaration {
public:
    MaterialTextureDeclaration(const MaterialTextureDeclaration& source);
    int parameterNameId;  // +0x0 own, 2 files [type?]; also: unsigned int parameterNameId (used, 3 files), int unk0 (used, 1 files), int unk00 (used, 1 files)
    std::wstring prefix;  // +0x4 own, 4 files; also: std::wstring unk4 (used, 1 files), std::wstring name (used, 1 files), WString prefix (used, 1 files)
    std::wstring suffix;  // +0x20 own, 4 files; also: std::wstring unk20 (used, 1 files), std::wstring path (used, 1 files), WString suffix (used, 1 files)
    unsigned int defaultNameId;  // +0x3C own, 5 files; also: int unk3C (used, 2 files); overlapped by weaker: ? d +0x10
};
}
