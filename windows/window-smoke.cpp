#define THE_GRA_TEST_INPUT
#define main game_application_main
#include "../main.cpp"
#undef main
#include <cassert>

int main(){
    using namespace terminal_win32;
    HINSTANCE instance=GetModuleHandleW(nullptr);
    WNDCLASSW cls={};cls.lpfnWndProc=procedure;cls.hInstance=instance;cls.lpszClassName=L"TheGraRendererTest";
    assert(RegisterClassW(&cls));
    // Hidden test-owned window: no user window, profile or desktop input is touched.
    window=CreateWindowExW(0,cls.lpszClassName,L"Renderer test",WS_POPUP,0,0,1280,800,nullptr,nullptr,instance,nullptr);
    assert(window);
    RECT initial;GetWindowRect(window,&initial);
    HDC screen=GetDC(nullptr), target=CreateCompatibleDC(screen);
    HBITMAP bitmap=CreateCompatibleBitmap(screen,1280,800);
    HGDIOBJ previous=SelectObject(target,bitmap);
    render_main_menu(1);paint(target);
    int commonCellWidth=cellWidth, commonCellHeight=cellHeight;
    assert(GetPixel(target,gridLeft+34*cellWidth+2,gridTop+4*cellHeight+2)==RGB(102,191,255));
    assert(GetPixel(target,gridLeft+4*cellWidth+2,gridTop+cellHeight+2)==RGB(255,255,255));
    const auto normal=buttons[0], selected=buttons[1];
    int nx=gridLeft+normal.x*cellWidth,ny=gridTop+normal.y*cellHeight;
    int sx=gridLeft+selected.x*cellWidth,sy=gridTop+selected.y*cellHeight;
    assert(GetPixel(target,nx+2,ny+2)==RGB(255,255,255));
    assert(GetPixel(target,sx,sy)==RGB(255,255,255));
    assert(GetPixel(target,sx+2,sy+2)==RGB(0,0,0));
    bool blackNormalText=false,whiteSelectedText=false;
    for(int y=cellHeight;y<2*cellHeight;++y) for(int x=2;x<normal.width*cellWidth-2;++x) {
        if(GetPixel(target,nx+x,ny+y)==RGB(0,0,0)) blackNormalText=true;
        if(GetPixel(target,sx+x,sy+y)==RGB(255,255,255)) whiteSelectedText=true;
    }
    assert(blackNormalText && whiteSelectedText);
    terminal_clear_buttons();terminal_layout(132,35);clear();
    show_map();int result=0;life(100,result);eqip(2);paint(target);
    auto pixel=[&](int row,int column){ return GetPixel(target,gridLeft+column*cellWidth+2,gridTop+row*cellHeight+2); };
    assert(pixel(map_screen_y(1),map_screen_x(2))==RGB(255,0,255));
    assert(pixel(map_screen_y(5),map_screen_x(30))==RGB(255,0,255));
    assert(pixel(map_screen_y(5),map_screen_x(10))==RGB(0,255,0));
    assert(pixel(20,42)==RGB(255,255,255));
    assert(pixel(25,45)==RGB(255,0,0));
    assert(pixel(20,78)==RGB(255,255,255));
    assert(pixel(22,86)==RGB(210,166,121));
    eqip(7);paint(target);assert(pixel(23,88)==RGB(210,166,121));
    eqip(9);paint(target);
    assert(pixel(27,86)==RGB(160,160,160));
    assert(pixel(23,88)==RGB(255,255,255));
    eqip(1);paint(target);assert(pixel(22,88)==RGB(255,0,0));
    eqip(6);paint(target);assert(pixel(23,88)==RGB(255,0,255));
    const int layouts[][2]={{60,22},{70,29},{132,35},{40,23},{92,30}};
    for(const auto& layout:layouts) {
        terminal_clear_buttons();terminal_layout(layout[0],layout[1]);clear();paint(target);
        RECT after;GetWindowRect(window,&after);
        assert(EqualRect(&initial,&after));
        assert(cellWidth==commonCellWidth && cellHeight==commonCellHeight);
        assert(cellHeight==2*cellWidth);
    }
    SelectObject(target,previous);DeleteObject(bitmap);DeleteDC(target);ReleaseDC(nullptr,screen);
    DestroyWindow(window);window=nullptr;
    std::puts("PASS: pink map frame, white health/item frames, light-blue logo, tan sword, gray shovel; monochrome buttons and fixed window geometry");
}
