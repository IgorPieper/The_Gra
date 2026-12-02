#pragma once
#include "language.h"
#include "runtime.h"

#ifdef _WIN32
#include "windows/terminal_win32.h"
#else
#include <ncurses.h>
constexpr int COLOR_LIGHT_BLUE=COLOR_CYAN, COLOR_GRAY=COLOR_WHITE, COLOR_LIGHT_BROWN=COLOR_YELLOW;
#define mvprose mvprintw
inline void terminal_layout(int,int) {}
#endif

#include <cstdarg>
#include <cstdio>
#include <cstring>

inline int terminal_columns() {
#ifdef _WIN32
    return terminal_win32::viewportColumns;
#else
    return COLS;
#endif
}
inline int terminal_rows() {
#ifdef _WIN32
    return terminal_win32::viewportRows;
#else
    return LINES;
#endif
}

// The map and its movement choices form one 30-column, 13-row block.
// Keep logical map coordinates unchanged for events and player movement.
inline int map_screen_x(int x) { return x+(terminal_columns()-30)/2-2; }
inline int map_screen_y(int y) { return y+(terminal_rows()-13)/2-1; }
inline int mvmap(int y,int x,const char* format,...) {
    char text[8192]; va_list args; va_start(args,format);
    vsnprintf(text,sizeof(text),format,args); va_end(args);
    return mvprintw(map_screen_y(y),map_screen_x(x),"%s",text);
}

inline int mvtitle(const char* format,...) {
    char text[8192]; va_list args; va_start(args,format);
    vsnprintf(text,sizeof(text),format,args); va_end(args);
    char translated[8192]; const char* localized=localize_text(text,translated,sizeof(translated));
    if(localized!=text) std::snprintf(text,sizeof(text),"%s",localized);
    int bytes=static_cast<int>(std::strlen(text));
    while(bytes>0 && text[bytes-1]==' ') text[--bytes]='\0';
    int length=0;
    for(int i=0;i<bytes;++i) if((static_cast<unsigned char>(text[i])&0xC0)!=0x80) ++length;
#ifdef _WIN32
    for(int x=0;x<terminal_win32::columns;++x) terminal_win32::cells[1][x]={L' ',0};
#else
    int previous=getattrs(stdscr);
    attrset(A_NORMAL); move(1,0); clrtoeol(); attrset(previous);
#endif
    int x=(terminal_columns()-length)/2;
    return mvprintw(1,x>0?x:0,"%s",text);
}

inline void terminal_clear_buttons() {
#ifdef _WIN32
    terminal_win32::buttonCount=0;
#endif
}
inline void terminal_normal() {
#ifdef _WIN32
    terminal_win32::attributes=0;
#else
    attrset(A_NORMAL);
#endif
}
inline void terminal_escape_returns(bool enabled) {
#ifdef _WIN32
    terminal_win32::escapeReturns=enabled;
#endif
}
inline void terminal_register_button(int y,int x,int width,int height,int key,bool selected=false) {
#ifdef _WIN32
    using namespace terminal_win32;
    if(buttonCount<16) buttons[buttonCount++]={x,y,width,height,key,selected};
#endif
}
inline void terminal_dialog_clicks(bool enabled) {
#ifdef _WIN32
    terminal_win32::clickAdvances=enabled;
#endif
}
inline void terminal_finish_choice() {
#ifdef _WIN32
    finish_choice_screen();
#else
    if(storyTracking && choiceNeedsClearing) {
        int previous=getattrs(stdscr);attrset(A_NORMAL);
        for(int y=4;y<=11;++y) { move(y,3);clrtoeol(); }
        attrset(previous);choiceNeedsClearing=false;clear_story_text();
    }
#endif
}
inline void terminal_reset_hold(bool enabled) {
#ifdef _WIN32
    using namespace terminal_win32;
    resetHoldEnabled=enabled;
    if(!enabled) { resetArmed=false; if(window) KillTimer(window,1); }
#endif
}
