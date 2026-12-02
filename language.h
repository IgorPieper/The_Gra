#pragma once
#include <cstring>
#include <cstdio>
#include "locales/en.generated.h"

enum class Language { English=0, Polish=1 };
inline Language gameLanguage=Language::English;
inline const char* tr(const char* polish,const char* english) {
    return gameLanguage==Language::Polish?polish:english;
}
inline const char* localize_text(const char* source,char* destination,int capacity) {
    if(gameLanguage==Language::Polish) return source;
    int bytes=static_cast<int>(std::strlen(source)), length=bytes;
    while(length>0) {
        if(source[length-1]==' ') --length;
        else if(length>=2 && static_cast<unsigned char>(source[length-2])==0xC2 && static_cast<unsigned char>(source[length-1])==0xA0) length-=2;
        else break;
    }
    for(const auto& item:englishTranslations) {
        if(static_cast<int>(std::strlen(item.polish))==length && std::strncmp(source,item.polish,length)==0) {
            std::snprintf(destination,capacity,"%s%s",item.english,source+length);
            return destination;
        }
    }
    return source;
}
