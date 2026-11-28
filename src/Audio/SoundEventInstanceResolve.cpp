#include <string.h>
#include <SoundEventInstance.h>
#include <SoundManager.h>
#include <EclipsePrivate/CContent.h>
#include <WStringMap.h>
#include <ECBase/ECString.h>
#include <ECBase/ECDynArray.h>

template <> void std::vector<SoundEventInstance *>::push_back(SoundEventInstance *const &value);
template <> ECBase::PoolCharString::~basic_string() throw();

extern const wchar_t *g_voiceCategoryNames[4];
extern ECBase::ECString g_allLinesListName;

static __forceinline SoundManager::SoundSettings GetSoundSettings(SoundManager *manager)
{
    return manager->settings;
}

static __forceinline void ResolveVoiceFallback(SoundEventInstance *self, ECBase::ECString *name, bool mode,
                                               bool &resolved)
{
    ECBase::ECString prefix;
    ECBase::ECString suffix;
    int pos = (int)name->find_last_of(L"/", (ECBase::ECString::size_type)-1);
    if (pos >= 0)
    {
        prefix = name->Left(pos + 1).ToLowerAscii();
        suffix = name->CheckedSubstring(pos + 1, (unsigned)-1);
    }
    if (prefix.Find(L"/vo/", 0) > 0)
    {
        ECBase::ECString path;
        for (int i = 0; i < 4; i++)
        {
            const wchar_t *p = prefix.c_str();
            ECBase::ECString::Format(&path, L"%s%s", p, g_voiceCategoryNames[i]);
            if (self->content->LoadEvent(&path, mode, true))
            {
                const char *lines;
                int index = -1;
                if (self->GetProperty(&g_allLinesListName, &lines))
                {
                    ECBase::PoolCharString lineName = suffix.ToNarrow();
                    const char *target = lineName.c_str();
                    char token[16];
                    const char *cursor = lines;
                    int n = 0;
                    char c;
                    // The property is a semicolon-separated list of voice line names.
                    do
                    {
                        c = *cursor;
                        if (c == 0 || c == ';')
                        {
                            token[n] = 0;
                            ++index;
                            if (strcmp(token, target) == 0)
                            {
                                SoundManager::Get()->StopByPath(name);
                                self->content->SetSoundDefIndex(index, suffix);
                                resolved = true;
                                goto voiceDone;
                            }
                            n = 0;
                        }
                        else
                        {
                            token[n++] = c;
                            if (n > static_cast<int>(sizeof(token)) - 1)
                                n = sizeof(token) - 1;
                        }
                        ++cursor;
                    } while (c);
                }
            }
        }
    voiceDone:;
    }
}

static __forceinline void LoadResolvedEvent(SoundEventInstance *self, ECBase::ECString *name, bool mode, bool &resolved)
{
    resolved = self->content->LoadEvent(name, mode, false);
    if (!resolved)
    {
        ResolveVoiceFallback(self, name, mode, resolved);
    }
}

static __forceinline void ApplyPlaybackLimit(SoundEventInstance *self, ECBase::ECString *name, bool hasProperties,
                                             EventProperties &props)
{
    if (!self->useMaxPlaybacksFix)
        return;

    typedef ECBase::ECDynArray<SoundEventInstance *> InstanceList;
    typedef WStringMap<InstanceList *> GroupMap;
    GroupMap::FindResult found = SoundManager::Get()->maxPlaybackGroups.Find(*name);
    if (found.found)
    {
        InstanceList *list = SoundManager::Get()->maxPlaybackGroups.GetFoundValue(found);
        {
            SoundEventInstance *instance = self;
            list->push_back(instance);
        }
    }
    else
    {
        InstanceList *list = new InstanceList(0);
        {
            InstanceList *value = list;
            SoundManager::Get()->maxPlaybackGroups.Insert(*name, value);
        }
        {
            SoundEventInstance *instance = self;
            list->push_back(instance);
        }
    }
    if (hasProperties)
    {
        self->maxPlaybacks = props.maxPlaybacks;
        if (props.is3D == 1 && props.headRelative == 0 && props.fadeInMs < 100)
        {
            props.fadeInMs = 100;
            self->SetEventProperties(&props);
        }
    }
}

// FUNCTION: 0x005BA530
bool SoundEventInstance::Resolve(const ECBase::ECString &path, bool loadProject, bool precache, bool mode)
{
    ECBase::ECString *name = const_cast<ECBase::ECString *>(&path);
    if (name->empty())
        return false;
    timeSinceStart = -1.0f;
    timeAudible = -1.0f;
    bool resolved = false;
    if (content)
    {
        if (loadProject)
        {
            ECBase::ECString project;
            int pos = (int)name->find_first_of(L"/", 0);
            if (pos >= 0)
            {
                project = name->Left(pos);
            }
            holdsProject = SoundManager::Get()->LoadProject(&project, precache);
            projectName = project;
        }
        {
            SoundManager::SoundSettings settings = GetSoundSettings(SoundManager::Get());
            const int limit = settings.listener.maxAmbientVoices;
            if (limit >= 0 && content->IsAmbientVO(name) && SoundManager::Get()->ambientVoicesPlaying >= limit)
                return false;
        }
        LoadResolvedEvent(this, name, mode, resolved);
        if (resolved)
        {
            static ECBase::ECString s_useMaxPlaybacksFix(L"UseMaxPlaybacksFix");
            int fix = -1;
            GetProperty(&s_useMaxPlaybacksFix, &fix);
            if (fix == 1)
                useMaxPlaybacksFix = 1;
            EventProperties props;
            bool hasProperties = GetEventProperties(&props, false);
            if (hasProperties)
            {
                maxDistance = props.maxDistance;
                is3D = props.is3D;
                unk1C = props.headRelative;
            }
            {
                ECBase::ECString time(L"time");
                timeParamIndex = GetParameterIndex(&time);
            }
            ApplyPlaybackLimit(this, name, hasProperties, props);
            GetLengthMs(&lengthMs, false);
            ParseEventParameters();
            {
                ECBase::ECString category;
                GetCategoryName(category);
                if (category == L"VOnarration" || category == L"VOconversation")
                    occludable = 0;
                if (category == L"music")
                {
                    ECBase::ECString group;
                    GetGroupName(&group);
                    if (group != L"cutscene")
                        return false;
                }
            }
        }
    }
    return resolved;
}
