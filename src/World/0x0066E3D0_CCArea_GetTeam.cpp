template<class K, class V>
struct Map {
    V* FindValue(K* key);
};

class CCArea {
public:
    Map<int, void*>* GetTeamMapForType(unsigned char object_type);
    void* GetTeam(int teamId, int teamType);
};

// FUNCTION: 0x0066E3D0
void* CCArea::GetTeam(int teamId, int teamType)
{
    return *(void**)GetTeamMapForType((unsigned char)teamType)->FindValue(&teamId);
}
