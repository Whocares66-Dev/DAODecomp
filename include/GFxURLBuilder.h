#pragma once
// GFxURLBuilder: the SDK class as the game has it (loader layer, SR4).
#include "GFxState.h"
#include "GFxLoaderForward.h"
#include "GFxString.h"

class GFxURLBuilder : public GFxState
{
  public:
    GFxURLBuilder() : GFxState(State_URLBuilder)
    {
    }

    enum FileUse
    {
        File_Regular,
        File_Import,
        File_ImageImport,
        File_LoadMovie,
        File_LoadVars,
        File_LoadXML,
        File_LoadCSS
    };

    struct LocationInfo
    {
        FileUse Use;
        GFxString FileName;
        GFxString ParentPath;

        LocationInfo(FileUse useArg, const GFxString &filenameArg) : Use(useArg), FileName(filenameArg)
        {
        }
        LocationInfo(FileUse useArg, const char *filenameArg) : Use(useArg), FileName(filenameArg)
        {
        }
        LocationInfo(FileUse useArg, const GFxString &filenameArg, const GFxString &athArg)
            : Use(useArg), FileName(filenameArg), ParentPath(athArg)
        {
        }
        LocationInfo(FileUse useArg, const char *filenameArg, const char *pathArg)
            : Use(useArg), FileName(filenameArg), ParentPath(pathArg)
        {
        }
    };

    virtual void BuildURL(GFxString *ppath, const LocationInfo &loc);

    static bool IsPathAbsolute(const char *putf8str);

    static bool ExtractFilePath(GFxString *ppath);

  private:
    friend class GFxLoadStates;
    static void DefaultBuildURL(GFxString *ppath, const LocationInfo &loc);
};
