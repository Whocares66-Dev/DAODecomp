// Candidate for 0x005151C0 GUI::ScaleformManager::RemoveMovie.

class ECString;
class GFxMovieView;
class GFxMovieDef;
template <class T> class GPtr;

namespace std {
template <class K, class V>
struct map {
    unsigned int erase(void* key);
    int data[11];
};
}

namespace GUI {
class ScaleformManager {
public:
    void RemoveMovie(void* name, bool alsoUnload);
    int pad0[6];
    std::map<ECString, GFxMovieDef*> movieDefs;       // +0x18
    std::map<ECString, GPtr<GFxMovieView>> movieViews; // +0x44
};
}

// FUNCTION: 0x005151C0
void GUI::ScaleformManager::RemoveMovie(void* name, bool alsoUnload) {
    movieViews.erase(name);
    if (alsoUnload) {
        movieDefs.erase(name);
    }
}
