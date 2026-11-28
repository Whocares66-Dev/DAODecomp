// Candidate for 0x00A322A0 NameRegistry::Entry40::~Entry40

namespace std
{
struct wstring
{
    ~wstring();
    int unk[7];
};
} // namespace std

namespace NameRegistry
{
class Entry40
{
  public:
    ~Entry40();

  private:
    int unk0;
    std::wstring first;  // +0x04
    std::wstring second; // +0x20
};
} // namespace NameRegistry

// FUNCTION: 0x00A322A0
NameRegistry::Entry40::~Entry40()
{
}
