namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}
namespace Gff4 {
struct StructReader {
    std::wstring ReadWStringById(unsigned int fieldId, const std::wstring& defaultText);
};
}
namespace EC {
class ChunkManager {
public:
    void ReadGlobalWindName(Gff4::StructReader* gff);
    char pad0[0x2c];
    std::wstring windName;
};
}
// FUNCTION: 0x005CFD60
void EC::ChunkManager::ReadGlobalWindName(Gff4::StructReader* gff)
{
    windName = gff->ReadWStringById(0xbd3, std::wstring());
}
