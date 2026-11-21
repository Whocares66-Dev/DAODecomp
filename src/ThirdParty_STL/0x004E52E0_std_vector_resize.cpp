#include <vector>
class Resources { public: void Release(); ~Resources() { Release(); } int unk0; };
class TlkFile;
class CTlkTable { public: struct TlkEntry { TlkFile* file; Resources resource; int unk8; bool operator==(const TlkEntry& o) const { return file == o.file; } bool operator<(const TlkEntry& o) const { return file < o.file; } }; };
// FUNCTION: 0x004E52E0 std::vector<CTlkTable::TlkEntry>::resize
template class std::vector<CTlkTable::TlkEntry>;
