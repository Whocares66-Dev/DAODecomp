namespace std {
struct wstring {
    void* wstring_copy(void* source);
};
}

class Journal {
public:
    char pad0[0x1cc];
    std::wstring storyPlot;
    void* GetStoryPlotResRef(void* outWString);
};

// FUNCTION: 0x0075BC10
void* Journal::GetStoryPlotResRef(void* outWString) {
    volatile int unused = 0;
    std::wstring* out = (std::wstring*)outWString;
    out->wstring_copy(&storyPlot);
    return outWString;
}
