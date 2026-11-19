// Candidate for 0x00455C70 Renderer::FBEffectRequest::FBEffectRequest.

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
    int pad[7];
};
}

namespace Renderer {
class FBEffectRequest {
public:
    FBEffectRequest(int owner, const std::wstring& file, const std::wstring& effect);
    int owner;
    std::wstring file;
    std::wstring effect;
};
}

// FUNCTION: 0x00455C70
Renderer::FBEffectRequest::FBEffectRequest(int owner, const std::wstring& file, const std::wstring& effect)
{
    this->owner = owner;
    this->file = file;
    this->effect = effect;
}
