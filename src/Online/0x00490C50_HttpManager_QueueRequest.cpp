namespace std {
template <class T> struct vector {
    int pad[4];
    void push_back(void* value);
};
}

struct OnlineRec40A;

namespace Online {
class HttpRecord {
public:
    HttpRecord();
    ~HttpRecord();
    unsigned char unk00;
    int unk04;
};

class HttpRequest {
public:
    unsigned char flag0;
    int unk4;
    void BuildHeaders(void* out);
    void BuildQueryString(void* out);
};
}

class HttpManager {
public:
    char pad0[0x54];
    std::vector<OnlineRec40A> queue;
    bool IsQueued(void* request);
    void QueueRequest(void* request);
};

// FUNCTION: 0x00490C50
void HttpManager::QueueRequest(void* request)
{
    int query[7];
    char headers[28];
    Online::HttpRecord rec;
    Online::HttpRequest* req = (Online::HttpRequest*)request;
    rec.unk00 = req->flag0;
    rec.unk04 = req->unk4;
    req->BuildHeaders(headers);
    req->BuildQueryString(query);
    if (!IsQueued(&rec)) {
        queue.push_back(&rec);
    }
}
