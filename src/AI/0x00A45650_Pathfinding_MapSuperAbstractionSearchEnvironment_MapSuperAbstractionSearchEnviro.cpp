// best attempt, score 4 (0 = match), Claude Haiku 5.5: 0 bytes differ (score 4 = only reference problem). Working shape: base Pathfinding::SearchEnvironment with user ctor `SearchEnvironment() : field_0x4(false) {}` (stand-in members bool field_0x4, void* field_0x8, field_0xC), derived ctor body stores field_0x8/0xC; derived has no declared destructor. Remaining issue is a NAME: the vftable slot 0 at 0x00A45630 is the library's Pathfinding::SearchEnvironment::`scalar deleting destructor' (folded, identical code shared), but our derived class's implicit deleting destructor gets the MapSuperAbstractionSearchEnvironment name at that address. NAME: 0x00A45630 library name "Pathfinding::SearchEnvironment::`scalar deleting destructor'" cannot be declared truthfully from the derived class; likely the derived vtable reuses the base's folded dtor. Also the packet's pure-virtual skeleton was used with no bodies.
// Candidate for 0x00A45650 Pathfinding::MapSuperAbstractionSearchEnvironment::MapSuperAbstractionSearchEnvironment.

namespace Pathfinding {
class SearchEnvironment {
public:
    SearchEnvironment() : field_0x4(false) {}
    virtual ~SearchEnvironment();
    virtual void GetSuccessors(unsigned int node, void* outNodes) = 0;
    virtual void Cost() = 0;
    virtual bool IsDoorCell(unsigned int node) = 0;
    bool field_0x4;
    void* field_0x8;
    void* field_0xC;
};

class MapSuperAbstractionSearchEnvironment : public SearchEnvironment {
public:
    MapSuperAbstractionSearchEnvironment(void* abstraction, void* grid);
    virtual void GetSuccessors(unsigned int node, void* outNodes);
    virtual void Cost();
    virtual bool IsDoorCell(unsigned int node);
};
}

// FUNCTION: 0x00A45650
Pathfinding::MapSuperAbstractionSearchEnvironment::MapSuperAbstractionSearchEnvironment(void* abstraction, void* grid)
{
    field_0x8 = abstraction;
    field_0xC = grid;
}
