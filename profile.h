#pragma once
#include "language.h"
#include <cstdint>
#include <cstdlib>
#include <cwchar>
#include <vector>
#include <algorithm>
#ifndef _WIN32
#include <sys/stat.h>
#endif

struct Profile {
    std::uint32_t endings=0;
    std::vector<std::uint64_t> seenDialogs;
    bool unlocked(int ending) const { return ending>=1 && ending<=9 && (endings&(1u<<(ending-1))); }
    void unlock(int ending) { if(ending>=1 && ending<=9) endings|=1u<<(ending-1); }
    bool seen(std::uint64_t key) const { return std::find(seenDialogs.begin(),seenDialogs.end(),key)!=seenDialogs.end(); }
    void remember(std::uint64_t key) { if(!seen(key)) seenDialogs.push_back(key); }
};
inline Profile profile;

// Private meta-progress only: no position, inventory, health, choices or live
// playthrough state is serialized. V1 ending/language records remain readable.
inline bool write_profile(FILE* file) {
    const std::uint32_t record[]={0x54475233,profile.endings,static_cast<std::uint32_t>(gameLanguage),static_cast<std::uint32_t>(profile.seenDialogs.size())};
    return file && std::fwrite(record,sizeof(record),1,file)==1
        && (profile.seenDialogs.empty() || std::fwrite(profile.seenDialogs.data(),sizeof(std::uint64_t),profile.seenDialogs.size(),file)==profile.seenDialogs.size());
}
inline bool read_profile(FILE* file) {
    std::uint32_t record[3];
    if(!file || std::fread(record,sizeof(record),1,file)!=1 || record[1]>511 || record[2]>1) return false;
    Profile loaded; loaded.endings=record[1];
    if(record[0]==0x54475233) {
        std::uint32_t count;
        if(std::fread(&count,sizeof(count),1,file)!=1 || count>65536) return false;
        loaded.seenDialogs.resize(count);
        if(count && std::fread(loaded.seenDialogs.data(),sizeof(std::uint64_t),count,file)!=count) return false;
    } else if(record[0]!=0x54475231) return false;
    profile=std::move(loaded); gameLanguage=static_cast<Language>(record[2]); return true;
}
#ifdef _WIN32
inline bool profile_path(wchar_t* path,int capacity,bool temporary=false) {
#ifdef THE_GRA_TEST_INPUT
    return std::swprintf(path,capacity,L".tools\\menu-smoke-progress.dat%ls",temporary?L".tmp":L"")>=0;
#else
    wchar_t base[MAX_PATH];
    DWORD size=GetEnvironmentVariableW(L"LOCALAPPDATA",base,MAX_PATH);
    if(!size || size>=MAX_PATH) return false;
    wchar_t directory[MAX_PATH];
    if(std::swprintf(directory,MAX_PATH,L"%ls\\TheGra",base)<0) return false;
    if(!CreateDirectoryW(directory,nullptr) && GetLastError()!=ERROR_ALREADY_EXISTS) return false;
    return std::swprintf(path,capacity,L"%ls\\progress.dat%ls",directory,temporary?L".tmp":L"")>=0;
#endif
}
inline void load_profile() {
    wchar_t path[MAX_PATH]; if(!profile_path(path,MAX_PATH)) return;
    FILE* file=_wfopen(path,L"rb"); if(file) { read_profile(file); std::fclose(file); }
}
inline bool save_profile() {
    wchar_t path[MAX_PATH],temporary[MAX_PATH];
    if(!profile_path(path,MAX_PATH) || !profile_path(temporary,MAX_PATH,true)) return false;
    FILE* file=_wfopen(temporary,L"wb"); if(!file) return false;
    bool success=write_profile(file); if(std::fclose(file)!=0) success=false;
    return success && MoveFileExW(temporary,path,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH);
}
#else
inline const char* profile_path() {
    static char path[4096]; const char* home=std::getenv("HOME");
    if(!home) return nullptr;
    std::snprintf(path,sizeof(path),"%s/.the-gra",home); mkdir(path,0700);
    std::snprintf(path,sizeof(path),"%s/.the-gra/progress.dat",home); return path;
}
inline void load_profile() { const char* path=profile_path(); if(!path) return; FILE* file=std::fopen(path,"rb"); if(file) { read_profile(file); std::fclose(file); } }
inline bool save_profile() { const char* path=profile_path(); if(!path) return false; FILE* file=std::fopen(path,"wb"); if(!file) return false; bool success=write_profile(file); return std::fclose(file)==0 && success; }
#endif
