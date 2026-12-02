// Headless checks of the Windows character buffer and original game screens.
#include "../map.cpp"
#include "../position.cpp"
#include "../life.cpp"
#include "../eqipment.cpp"
#include "../ending.cpp"
#include <cassert>

int main() {
    using namespace terminal_win32;
    gameLanguage=Language::Polish;
    terminal_layout(132,35);
    clear();
    mvprintw(2,3,"Zażółć gęślą jaźń");
    const wchar_t* expected=L"Zażółć gęślą jaźń";
    for(int i=0;expected[i];++i) assert(cells[2][3+i].ch==expected[i]);
    init_pair(7,COLOR_BLACK,COLOR_RED);
    attron(A_BOLD); attron(COLOR_PAIR(7));
    mvprintw(3,0,"X");
    assert(cells[3][0].attributes==(A_BOLD|COLOR_PAIR(7)));
    attroff(COLOR_PAIR(7));
    assert(attributes==A_BOLD);
    attroff(A_BOLD);
    mvprintw(5,0,"Keep this row");
    mvprintw(4,columns-1,"X                       ");
    assert(cells[4][columns-1].ch==L'X');
    assert(cells[5][0].ch==L'K');
    clear();
    assert(cells[5][0].ch==L' ');
    mvprose(4,3,"To jest dlugi dialog. To jest dlugi dialog. To jest dlugi dialog. To jest dlugi dialog. To jest dlugi dialog. To jest dlugi dialog. Koniec.");
    assert(cells[5][3].ch!=L' ');
    mvprose(4,3,"Nowy tekst");
    for(int x=3;x<columns;++x) assert(cells[5][x].ch==L' ');
    assert(colors[COLOR_RED]==RGB(255,0,0));
    assert(colors[COLOR_YELLOW]==RGB(255,255,0));
    init_pair(30,COLOR_BLACK,COLOR_WHITE);
    attron(COLOR_PAIR(30));
    mvtitle("Królewskie Ogrody");
    int titleStart=(viewportColumns-16)/2;
    assert(cells[1][titleStart].ch==L'K');
    assert(cells[1][titleStart+15].ch==L'y');
    mvtitle("Kuźnia");
    int shorterStart=(viewportColumns-6)/2;
    for(int x=0;x<columns;++x)
        if(x<shorterStart || x>=shorterStart+6) assert(cells[1][x].attributes==0 && cells[1][x].ch==L' ');
    attroff(COLOR_PAIR(30));
    clear();
    int alive=0; life(100,alive); eqip(0);
    HDC metrics=CreateCompatibleDC(nullptr);
    for(int size=10;size<=32;++size) {
        selectFontSize(metrics,size);
        HGDIOBJ previous=SelectObject(metrics,bold);
        TEXTMETRICW tm; GetTextMetricsW(metrics,&tm);
        assert(cellHeight>=tm.tmHeight+4);
        assert(cellWidth>=tm.tmAveCharWidth);
        SelectObject(metrics,previous);
        // Measure the actual panel artwork, including its outer borders.
        const int frames[]={10,20};
        for(int frame:frames) {
            int left=columns, right=-1, top=rows, bottom=-1;
            for(int y=0;y<rows;++y) for(int x=0;x<columns;++x)
                if(cells[y][x].attributes==COLOR_PAIR(frame)) {
                    if(x<left) left=x; if(x>right) right=x;
                    if(y<top) top=y; if(y>bottom) bottom=y;
                }
            assert(right>=left && bottom>=top);
            assert((right-left+1)*cellWidth==(bottom-top+1)*cellHeight);
        }
    }
    DeleteDC(metrics);
    clear();
    show_map();
    assert(cells[map_screen_y(1)][map_screen_x(2)].attributes==COLOR_PAIR(1));
    assert(cells[map_screen_y(5)][map_screen_x(28)].ch==L'M');
    assert(cells[map_screen_y(5)][map_screen_x(29)].ch==L' ');
    for(int y=2;y<=8;++y) for(int x=30;x<=31;++x)
        assert(cells[map_screen_y(y)][map_screen_x(x)].attributes==COLOR_PAIR(1));
    show_travel_options(5,4);
    assert(cells[map_screen_y(11)][map_screen_x(2)].ch==L'>');
    assert(cells[map_screen_y(12)][map_screen_x(2)].ch==L'>');
    assert(cells[map_screen_y(13)][map_screen_x(2)].ch==L'>');
    assert(map_screen_x(2)==columns-1-map_screen_x(31));
    assert(map_screen_y(1)==rows-1-map_screen_y(13));
    // Every reachable map tile, including (4,6) and (6,6), must paint exactly
    // two cells and leave all other terrain and text untouched.
    for(int y=2;y<=8;++y) for(int x=4;x<=28;x+=2) {
        clear(); show_map();
        Cell original[rows][columns];
        for(int r=0;r<rows;++r) for(int c=0;c<columns;++c) original[r][c]=cells[r][c];
        position(y,x);
        for(int r=0;r<rows;++r) for(int c=0;c<columns;++c) {
            if(r==map_screen_y(y) && (c==map_screen_x(x) || c==map_screen_x(x+1))) {
                assert(cells[r][c].attributes==COLOR_PAIR(7));
                assert(cells[r][c].ch==L' ');
            } else {
                assert(cells[r][c].attributes==original[r][c].attributes);
                assert(cells[r][c].ch==original[r][c].ch);
            }
        }
    }
    int result=0;
    life(100,result); assert(result==0);
    life(0,result); assert(result==4);
    for(int equipment=0;equipment<=4;++equipment) eqip(equipment);
    init_pair(100,COLOR_WHITE,COLOR_WHITE);
    for(int ending=1;ending<=9;++ending) {
        victory(ending);
        assert(cells[15][6].ch==L'Z');
        assert(cells[15][21].ch==L'0'+ending);
    }
    std::puts("PASS: centered Unicode titles and map/movement block; exact player marker on all 91 tiles; square panels, wrapping, glyph margins and endings");
}
