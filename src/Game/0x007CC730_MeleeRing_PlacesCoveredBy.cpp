// Candidate for 0x007CC730 MeleeRing::PlacesCoveredBy.

namespace std {
template<class T> class vector {
public:
    void push_back(const T& v);
};
}

namespace ECBase {
template<class T> class ECStaticArray {
public:
    static T s_default;
};
}

struct Vec4f { float x, y, z, w; };
namespace Math { typedef Vec4f Vector4f; }
namespace Geometry {
bool __cdecl WithinRadius2D(const Vec4f* a, float ra, const Vec4f* b, float rb);
}

class MeleeRing {
public:
    class Place {
    public:
        char pad0[9];
        bool nearOnly;
    };
    Vec4f centre;
    float radius;
    float degreesPerPlace;
    int countIndex;
    float disabledStart;
    float disabledEnd;
    char pad1[0x24];
    Place** placesData;
    unsigned int placesCount;
    unsigned int PlaceOfPoint(Math::Vector4f* point);
    unsigned int WrapPlaceIndex(int index);
    bool PlaceFacesAway(Place* place, Math::Vector4f* point);
    bool PlaceCoveredByCircle(Place* place, Math::Vector4f* circle, float radius);
    void PlacesCoveredBy(std::vector<unsigned int>* out, Math::Vector4f* point, float radius);
};

// FUNCTION: 0x007CC730
void MeleeRing::PlacesCoveredBy(std::vector<unsigned int>* out, Math::Vector4f* point, float radius)
{
    if (!Geometry::WithinRadius2D(point, radius, &centre, this->radius))
        return;
    unsigned int index = PlaceOfPoint(point);
    unsigned int v = index; out->push_back(v);
    unsigned int k = 1;
    if (placesCount > 1) {

        do {
            v = WrapPlaceIndex(index + k);
            Place* p = *(v >= placesCount ? &ECBase::ECStaticArray<Place*>::s_default : &placesData[v]);
            if (p->nearOnly || PlaceFacesAway(p, point) || !PlaceCoveredByCircle(p, point, radius))
                break;
            out->push_back(v);
            ++k;
        } while (k < placesCount);
    }
    k = 1;
    if (placesCount > 1) {


        do {
            v = WrapPlaceIndex(index - k);
            Place* p = *(v >= placesCount ? &ECBase::ECStaticArray<Place*>::s_default : &placesData[v]);
            if (p->nearOnly || PlaceFacesAway(p, *(Math::Vector4f* volatile*)&point) || !PlaceCoveredByCircle(p, *(Math::Vector4f* volatile*)&point, radius))
                break;
            out->push_back(v);
            ++k;
    
        } while (k < placesCount);
    }
}











