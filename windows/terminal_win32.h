#pragma once

// Small implementation of the curses calls used by this game. The Windows
// version draws a Unicode character grid directly, without a terminal or DLLs.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef UNICODE
#define UNICODE
#endif
#include <windows.h>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include "../language.h"
#include "../runtime.h"
#include "../version.h"

constexpr int COLOR_BLACK=0, COLOR_RED=1, COLOR_GREEN=2, COLOR_YELLOW=3;
constexpr int COLOR_BLUE=4, COLOR_MAGENTA=5, COLOR_CYAN=6, COLOR_WHITE=7;
constexpr int COLOR_LIGHT_BLUE=8, COLOR_GRAY=9, COLOR_LIGHT_BROWN=10;
constexpr int A_BOLD=1;
constexpr int COLOR_PAIR(int n) { return n << 8; }
inline int stdscr=0;

namespace terminal_win32 {
constexpr int columns=132, rows=35, padding=10;
inline int viewportColumns=92, viewportRows=21;
inline int cellWidth=10, cellHeight=20, textHeight=16;
struct Cell { wchar_t ch=L' '; int attributes=0; };
struct Pair { int foreground=COLOR_WHITE, background=COLOR_BLACK; };
inline Cell cells[rows][columns];
inline Pair pairs[256];
inline int attributes=0, row=0, column=0, pendingKey=0;
inline HWND window=nullptr;
inline HFONT regular=nullptr, bold=nullptr;
inline bool fullscreen=false;
struct Button { int x,y,width,height,key; bool selected=false; };
inline Button buttons[16];
inline int buttonCount=0, gridLeft=0, gridTop=0;
inline bool escapeReturns=false;
inline bool clickAdvances=false, resetHoldEnabled=false, resetArmed=false;
inline ULONGLONG resetStarted=0;
inline void (*onClose)()=nullptr;
inline bool advance_reset_hold(ULONGLONG now) {
    if(!resetArmed || !resetHoldEnabled || now-resetStarted<2000) return false;
    resetArmed=false;
    return true;
}
#ifdef THE_GRA_TEST_INPUT
inline const int* scriptedKeys=nullptr;
inline int scriptedCount=0, scriptedPosition=0;
inline void (*testBeforeInput)()=nullptr;
#endif
inline int buttonKeyAt(int pixelX,int pixelY) {
    int x=pixelX-gridLeft, y=pixelY-gridTop;
    if(x<0 || y<0) return 0;
    x/=cellWidth; y/=cellHeight;
    for(int i=0;i<buttonCount;++i) {
        const auto& b=buttons[i];
        if(x>=b.x && x<b.x+b.width && y>=b.y && y<b.y+b.height) return b.key;
    }
    return 0;
}
inline WINDOWPLACEMENT placement={sizeof(WINDOWPLACEMENT)};
inline COLORREF colors[11]={RGB(0,0,0),RGB(255,0,0),RGB(0,255,0),RGB(255,255,0),
    RGB(0,0,255),RGB(255,0,255),RGB(0,255,255),RGB(255,255,255),
    RGB(102,191,255),RGB(160,160,160),RGB(210,166,121)};

inline void selectFontSize(HDC dc,int size) {
    if(regular) DeleteObject(regular);
    if(bold) DeleteObject(bold);
    regular=CreateFontW(-size,0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,FIXED_PITCH,L"Consolas");
    bold=CreateFontW(-size,0,0,0,FW_BOLD,FALSE,FALSE,FALSE,DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,FIXED_PITCH,L"Consolas");
    HGDIOBJ previous=SelectObject(dc,regular);
    TEXTMETRICW normalMetrics,boldMetrics;
    GetTextMetricsW(dc,&normalMetrics);
    SelectObject(dc,bold); GetTextMetricsW(dc,&boldMetrics);
    SelectObject(dc,previous);
    cellWidth=normalMetrics.tmAveCharWidth>boldMetrics.tmAveCharWidth
        ?normalMetrics.tmAveCharWidth:boldMetrics.tmAveCharWidth;
    textHeight=normalMetrics.tmHeight>boldMetrics.tmHeight?normalMetrics.tmHeight:boldMetrics.tmHeight;
    // Original artwork uses two character columns for one row: a 24 x 12
    // panel must be square. Keep this ratio at every font and window size,
    // increasing both dimensions together to preserve the glyph margins.
    int minimumWidth=(textHeight+5)/2;
    if(cellWidth<minimumWidth) cellWidth=minimumWidth;
    cellHeight=2*cellWidth;
}

inline void paint(HDC target) {
    RECT client; GetClientRect(window,&client);
    if(client.right<=0 || client.bottom<=0) return;
    int size=32;
    do {
        selectFontSize(target,size--);
    } while(size>=6 && (columns*cellWidth+2*padding>client.right || (rows+1)*cellHeight+2*padding>client.bottom));
    int width=client.right, height=client.bottom;
    int left=(width-viewportColumns*cellWidth)/2, top=(height-(viewportRows+1)*cellHeight)/2;
    gridLeft=left; gridTop=top;
    HDC dc=CreateCompatibleDC(target);
    HBITMAP bitmap=CreateCompatibleBitmap(target,width,height);
    HGDIOBJ oldBitmap=SelectObject(dc,bitmap);
    HGDIOBJ oldFont=SelectObject(dc,regular);
    RECT canvas={0,0,width,height};
    FillRect(dc,&canvas,static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)));
    // Paint every background first, so neighboring cells cannot erase glyph overhangs.
    for(int y=0;y<viewportRows;++y) for(int x=0;x<viewportColumns;) {
        int end=x+1, attr=cells[y][x].attributes;
        while(end<viewportColumns && cells[y][end].attributes==attr) ++end;
        SetBkColor(dc,colors[pairs[(attr>>8)&255].background]);
        RECT area={left+x*cellWidth,top+y*cellHeight,left+end*cellWidth,top+(y+1)*cellHeight};
        ExtTextOutW(dc,0,0,ETO_OPAQUE,&area,nullptr,0,nullptr);
        x=end;
    }
    SetBkMode(dc,TRANSPARENT);
    for (int y=0;y<viewportRows;++y) {
        for (int x=0;x<viewportColumns;) {
            int end=x+1, attr=cells[y][x].attributes;
            while(end<viewportColumns && cells[y][end].attributes==attr) ++end;
            Pair pair=pairs[(attr>>8)&255];
            COLORREF foreground=colors[pair.foreground];
            if ((attr&A_BOLD) && pair.foreground==COLOR_WHITE) foreground=RGB(255,255,255);
            SetTextColor(dc,foreground);
            SetBkColor(dc,colors[pair.background]);
            SelectObject(dc,(attr&A_BOLD)?bold:regular);
            wchar_t text[columns];
            int spacing[columns];
            for(int i=x;i<end;++i) { text[i-x]=cells[y][i].ch; spacing[i-x]=cellWidth; }
            ExtTextOutW(dc,left+x*cellWidth,top+y*cellHeight+(cellHeight-textHeight)/2,0,nullptr,text,end-x,spacing);
            x=end;
        }
    }
    for(int i=0;i<buttonCount;++i) if(buttons[i].selected) {
        const auto& b=buttons[i];
        RECT border={left+b.x*cellWidth,top+b.y*cellHeight,left+(b.x+b.width)*cellWidth,top+(b.y+b.height)*cellHeight};
        FrameRect(dc,&border,static_cast<HBRUSH>(GetStockObject(WHITE_BRUSH)));
    }
    SelectObject(dc,regular);
    SetTextColor(dc,RGB(150,150,150)); SetBkColor(dc,RGB(0,0,0));
    const wchar_t* help=gameLanguage==Language::English
        ?(viewportColumns<100?(escapeReturns?L"F11: full screen | Esc: back":L"F11: full screen | Esc: exit"):L"W/S/D or arrows: move | Choices: see text | F11: full screen | Esc: exit")
        :(viewportColumns<100?(escapeReturns?L"F11: pełny ekran | Esc: powrót":L"F11: pełny ekran | Esc: wyjście"):L"W/S/D lub strzałki: ruch | Wybory: według opisu | F11: pełny ekran | Esc: wyjście");
    if(storyTracking) {
        help=gameLanguage==Language::English
            ?(clickAdvances?L"Click/key: next | D: skip read text | F11: full screen | Esc: exit":L"Choose using the keys shown above | F11: full screen | Esc: exit")
            :(clickAdvances?L"Kliknięcie/klawisz: dalej | D: pomiń przeczytane | F11: pełny ekran | Esc: wyjście":L"Wybierz klawiszem wskazanym w tekście | F11: pełny ekran | Esc: wyjście");
    }
    TextOutW(dc,left,top+viewportRows*cellHeight+(cellHeight-textHeight)/2,help,lstrlenW(help));
    BitBlt(target,0,0,width,height,dc,0,0,SRCCOPY);
    SelectObject(dc,oldFont); SelectObject(dc,oldBitmap);
    DeleteObject(bitmap); DeleteDC(dc);
}

inline LRESULT CALLBACK procedure(HWND hwnd,UINT message,WPARAM w,LPARAM l) {
    switch(message) {
    case WM_PAINT: { PAINTSTRUCT ps; HDC dc=BeginPaint(hwnd,&ps); paint(dc); EndPaint(hwnd,&ps); return 0; }
    case WM_ERASEBKGND: return 1;
    case WM_SIZE: InvalidateRect(hwnd,nullptr,FALSE); return 0;
    case WM_CLOSE: if(onClose) onClose(); DestroyWindow(hwnd); return 0;
    case WM_DESTROY: PostQuitMessage(0); return 0;
    case WM_LBUTTONUP:
        if(!pendingKey) {
            pendingKey=buttonKeyAt(static_cast<short>(LOWORD(l)),static_cast<short>(HIWORD(l)));
            if(!pendingKey && clickAdvances) pendingKey=' ';
        }
        return 0;
    case WM_MOUSEMOVE:
        if(buttonCount && !pendingKey) {
            int key=buttonKeyAt(static_cast<short>(LOWORD(l)),static_cast<short>(HIWORD(l)));
            if(key) for(int i=0;i<buttonCount;++i) if(buttons[i].key==key) { pendingKey=MenuHoverKey+i; break; }
        }
        return 0;
    case WM_KEYUP:
        if(w=='D') { resetArmed=false; KillTimer(hwnd,1); }
        return 0;
    case WM_KILLFOCUS: resetArmed=false; KillTimer(hwnd,1); return 0;
    case WM_TIMER:
        if(w==1 && advance_reset_hold(GetTickCount64())) {
            KillTimer(hwnd,1); pendingKey=ResetProgressKey;
        }
        return 0;
    case WM_KEYDOWN:
        if(l&(1LL<<30)) return 0; // Holding a key must not skip whole conversations.
        if(w=='D' && resetHoldEnabled) { resetArmed=true; resetStarted=GetTickCount64(); SetTimer(hwnd,1,50,nullptr); }
        if(w==VK_ESCAPE) { if(escapeReturns) pendingKey=27; else { if(onClose) onClose(); DestroyWindow(hwnd); } return 0; }
        if(w==VK_F11) {
            if(!fullscreen) {
                GetWindowPlacement(hwnd,&placement);
                MONITORINFO info={sizeof(MONITORINFO)};
                GetMonitorInfoW(MonitorFromWindow(hwnd,MONITOR_DEFAULTTONEAREST),&info);
                SetWindowLongPtrW(hwnd,GWL_STYLE,WS_POPUP|WS_VISIBLE);
                SetWindowPos(hwnd,HWND_TOP,info.rcMonitor.left,info.rcMonitor.top,
                    info.rcMonitor.right-info.rcMonitor.left,info.rcMonitor.bottom-info.rcMonitor.top,SWP_FRAMECHANGED);
            } else {
                SetWindowLongPtrW(hwnd,GWL_STYLE,WS_OVERLAPPEDWINDOW|WS_VISIBLE);
                SetWindowPlacement(hwnd,&placement);
                SetWindowPos(hwnd,nullptr,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER|SWP_FRAMECHANGED);
            }
            fullscreen=!fullscreen; return 0;
        }
        if(!pendingKey) {
            if(w==VK_UP) pendingKey=259;
            else if(w==VK_DOWN) pendingKey=258;
            else if(w==VK_RIGHT) pendingKey=261;
            else if(w==VK_LEFT) pendingKey=260;
        }
        return 0;
    case WM_CHAR:
        if(!(l&(1LL<<30)) && w!=27 && !pendingKey) pendingKey=static_cast<int>(w);
        return 0;
    }
    return DefWindowProcW(hwnd,message,w,l);
}
}

inline void terminal_layout(int width,int height) {
    using namespace terminal_win32;
    viewportColumns=width; viewportRows=height;
    if(window) InvalidateRect(window,nullptr,FALSE);
}

inline int initscr() {
    using namespace terminal_win32;
    SetProcessDPIAware();
    HINSTANCE instance=GetModuleHandleW(nullptr);
    WNDCLASSW cls={}; cls.lpfnWndProc=procedure; cls.hInstance=instance;
    cls.lpszClassName=L"TheGraWindow"; cls.hCursor=LoadCursorW(nullptr,IDC_ARROW);
    cls.hIcon=LoadIconW(nullptr,IDI_APPLICATION);
    if(!RegisterClassW(&cls)) std::exit(1);
    RECT work; SystemParametersInfoW(SPI_GETWORKAREA,0,&work,0);
    HDC screen=GetDC(nullptr);
    int size=18;
    do { selectFontSize(screen,size--); }
    while(size>=6 && (columns*cellWidth+2*padding>work.right-work.left-60
        || (rows+1)*cellHeight+2*padding>work.bottom-work.top-80));
    ReleaseDC(nullptr,screen);
    RECT rect={0,0,columns*cellWidth+2*padding,(rows+1)*cellHeight+2*padding};
    AdjustWindowRect(&rect,WS_OVERLAPPEDWINDOW,FALSE);
    window=CreateWindowExW(0,cls.lpszClassName,L"The_Gra " THE_GRA_VERSION_W,WS_OVERLAPPEDWINDOW,
        work.left+((work.right-work.left)-(rect.right-rect.left))/2,
        work.top+((work.bottom-work.top)-(rect.bottom-rect.top))/2,
        rect.right-rect.left,rect.bottom-rect.top,nullptr,nullptr,instance,nullptr);
    if(!window) std::exit(1);
    ShowWindow(window,SW_SHOW); UpdateWindow(window);
    return 0;
}
inline int keypad(int,int) { return 0; }
inline int noecho() { return 0; }
inline int start_color() { return 0; }
inline int init_pair(int n,int foreground,int background) {
    if(n>=0 && n<256) terminal_win32::pairs[n]={foreground,background};
    return 0;
}
inline int attron(int attr) { terminal_win32::attributes|=attr; return 0; }
inline int attroff(int attr) { terminal_win32::attributes&=~attr; return 0; }
inline int move(int y,int x) { terminal_win32::row=y; terminal_win32::column=x; return 0; }
inline int clear() {
    using namespace terminal_win32;
    for(auto& line:cells) for(auto& cell:line) cell={L' ',0};
    clear_story_text();
    choiceNeedsClearing=false;
    row=column=0; return 0;
}
inline void finish_choice_screen() {
    using namespace terminal_win32;
    if(!storyTracking || !choiceNeedsClearing) return;
    choiceNeedsClearing=false;
    // Remove the previous question and every answer before the next narrative
    // is drawn. Keep the location title and the health/inventory panels intact.
    for(int y=4;y<=11;++y) for(int x=3;x<columns;++x) cells[y][x]={L' ',0};
    clear_story_text();
}
inline int terminal_print(const char* format,va_list args,bool wrapProse=false) {
    using namespace terminal_win32;
    char text[8192]; vsnprintf(text,sizeof(text),format,args);
    if(storyTracking && row>=4 && row<=10 && (column==3 || column==6)) finish_choice_screen();
    record_story_text(row,column,text);
    char translated[8192]; const char* localized=localize_text(text,translated,sizeof(translated));
    wchar_t unicode[8192];
    int count=MultiByteToWideChar(CP_UTF8,0,localized,-1,unicode,8192);
    // Only explicit narrative calls may clear and wrap a paragraph. Map tiles
    // can occupy these same coordinates and must always retain their exact size.
    if(wrapProse) {
        int startColumn=column, startRow=row, length=count-1;
        while(length>0 && (unicode[length-1]==L' ' || unicode[length-1]==0xA0)) --length;
        for(int y=startRow;y<=startRow+1;++y)
            for(int x=startColumn;x<columns;++x) cells[y][x]={L' ',attributes};
        int index=0, available=columns-startColumn-3;
        for(int y=startRow;y<=startRow+1 && index<length;++y) {
            int end=index+available;
            if(end>length) end=length;
            else { int split=end; while(split>index && unicode[split]!=L' ' && unicode[split]!=0xA0) --split; if(split>index) end=split; }
            for(int i=index;i<end;++i) cells[y][startColumn+i-index]={unicode[i],attributes};
            index=end; while(index<length && (unicode[index]==L' ' || unicode[index]==0xA0)) ++index;
        }
        column=startColumn+length;
        return 0;
    }
    for(int i=0;i<count-1;++i) {
        if(unicode[i]==L'\n') { ++row; column=0; continue; }
        if(row>=0 && row<rows && column>=0 && column<columns) cells[row][column]={unicode[i],attributes};
        ++column; // Clip trailing padding instead of erasing the next line.
    }
    return 0;
}
inline int mvprintw(int y,int x,const char* format,...) {
    move(y,x); va_list args; va_start(args,format); int result=terminal_print(format,args); va_end(args); return result;
}
inline int mvprose(int y,int x,const char* format,...) {
    move(y,x); va_list args; va_start(args,format); int result=terminal_print(format,args,true); va_end(args); return result;
}
inline int printw(const char* format,...) {
    va_list args; va_start(args,format); int result=terminal_print(format,args); va_end(args); return result;
}
inline int getch() {
    using namespace terminal_win32;
#ifdef THE_GRA_TEST_INPUT
    if(testBeforeInput) testBeforeInput();
    if(scriptedPosition>=scriptedCount) { std::fputs("Test input exhausted\n",stderr); std::abort(); }
    return scriptedKeys[scriptedPosition++];
#endif
    InvalidateRect(window,nullptr,FALSE); UpdateWindow(window);
    MSG message;
    while(!pendingKey) {
        if(GetMessageW(&message,nullptr,0,0)<=0) std::exit(0);
        TranslateMessage(&message); DispatchMessageW(&message);
    }
    int result=pendingKey; pendingKey=0; return result;
}
inline int endwin() {
    DestroyWindow(terminal_win32::window);
    DeleteObject(terminal_win32::regular); DeleteObject(terminal_win32::bold);
    return 0;
}
