#pragma once
#include <cstdint>
#include <cstring>
#include "locales/spelling-aliases.generated.h"

inline constexpr int ResetProgressKey=0x110000;
inline constexpr int MenuHoverKey=0x110010;
inline bool storyTracking=false, skippingReadText=false;
inline bool choiceNeedsClearing=false;
inline std::uint64_t storyHashes[12]={};
inline std::uint64_t hash_text(const char* text) {
    std::size_t length=std::strlen(text);
    while(length && (text[length-1]==' ' || text[length-1]=='\r' || text[length-1]=='\n')) --length;
    while(length>=2 && static_cast<unsigned char>(text[length-2])==0xC2 && static_cast<unsigned char>(text[length-1])==0xA0) length-=2;
    if(!length) return 0;
    // Orthographic corrections must not make already-read dialogue look new.
    for(const auto& alias:spellingAliases) {
        if(std::strlen(alias.corrected)==length && std::strncmp(text,alias.corrected,length)==0) {
            text=alias.original;length=std::strlen(text);break;
        }
    }
    std::uint64_t hash=1469598103934665603ull;
    for(std::size_t i=0;i<length;++i) { hash^=static_cast<unsigned char>(text[i]); hash*=1099511628211ull; }
    return hash;
}
inline void record_story_text(int row,int column,const char* text) {
    if(storyTracking && row>=4 && row<=10 && (column==3 || column==6)) storyHashes[row]=hash_text(text);
}
inline std::uint64_t dialog_key(unsigned site) {
    std::uint64_t hash=site;
    for(auto line:storyHashes) { hash^=line; hash*=1099511628211ull; }
    return hash;
}
inline void clear_story_text() { for(auto& line:storyHashes) line=0; }
