namespace std { class wstring { public: int pad[7]; wstring(); ~wstring(); }; }
namespace Gff4 { class StructReader { public: std::wstring ReadWStringById(unsigned int, const std::wstring&); }; }
class Plots { public: Gff4::StructReader* GetPlotStruct(void*, unsigned int); std::wstring GetParentPlot(unsigned int); };
// FUNCTION: 0x0075C890
std::wstring Plots::GetParentPlot(unsigned int plot) {
    int buf[4];
    return GetPlotStruct(buf, plot)->ReadWStringById(0x32d9, std::wstring());
}
