#pragma once
#include "EC/RoomBounds.h"
void __cdecl operator_delete(void* p);
#include <map>
#include "VC8StringOperations.h"
namespace EC {

inline RoomBounds::RoomBounds()
    : minX(0.0f), minY(0.0f), minZ(0.0f),
      maxX(0.0f), maxY(0.0f), maxZ(0.0f), name(L"") {}

class RoomBoundsMap : public std::map<int, RoomBounds> {
public:
    RoomBoundsMap(float a0, float a1, float a2, float a3, float a4, float a5, std::wstring s);
    ~RoomBoundsMap();
    int unkC;
    struct Bounds : RoomBounds {
        __forceinline std::wstring& getLabel() { return name; }
        __forceinline const std::wstring& getLabel() const { return name; }
        __forceinline void setLabel(const std::wstring& value) {
            reinterpret_cast<StringAssignment*>(&name)->FUN_004C2AB0(value);
        }
        __declspec(property(get=getLabel, put=setLabel)) std::wstring label;
    private:
        // External std::wstring copy assignment used by the map constructor.
        struct StringAssignment {
            std::wstring& FUN_004C2AB0(const std::wstring&);
        };
    } bounds;
};
}

