namespace std {
template<class T>
struct ThreatTable {
    ThreatTable(unsigned int n);
};
}

namespace Renderer {
class ThreatTable {
public:
    ThreatTable();
    std::ThreatTable<unsigned int> indices;
};
}

// FUNCTION: 0x00741D70
Renderer::ThreatTable::ThreatTable() : indices(0)
{
}
