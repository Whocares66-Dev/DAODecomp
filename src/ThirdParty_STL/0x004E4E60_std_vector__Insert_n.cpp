#include <vector>
class Resources {
public:
 int unk0;
 Resources();
 Resources(const Resources&);
 Resources& operator=(const Resources&);
 ~Resources() { Release(); }
 void Release();
};
class CTlkTable { public: struct TlkEntry { int unk0; Resources resource; unsigned char unk8; }; };
// FUNCTION: 0x004E4E60 std::vector<CTlkTable::TlkEntry>::_Insert_n
template class std::vector<CTlkTable::TlkEntry>;
