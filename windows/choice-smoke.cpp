#define THE_GRA_TEST_INPUT
#define main game_application_main
#include "../main.cpp"
#undef main
#include <cassert>

int choices=0, afterChoice=0;
void inspect_laboratory(){
    using namespace terminal_win32;
    if(!clickAdvances) ++choices;
    if(scriptedPosition>=2) {
        assert(clickAdvances);
        ++afterChoice;
        for(int y=6;y<=11;++y) for(int x=3;x<columns;++x) assert(cells[y][x].ch==L' ');
        assert(cells[1][0].ch==L' ');
        bool title=false;for(int x=0;x<columns;++x) if(cells[1][x].ch!=L' ') title=true;
        assert(title);
        assert(cells[20][42].attributes==COLOR_PAIR(10));
        assert(cells[20][78].attributes==COLOR_PAIR(20));
    }
}
int main(){
    using namespace terminal_win32;
    const Language languages[]={Language::English,Language::Polish};
    for(Language language:languages) for(bool enter:{false,true}) {
        reset_game();gameLanguage=language;storyTracking=true;ph=2;pw=4;
        const int yes[]={' ','w',' ',' '},no[]={' ','d',' '};
        scriptedKeys=enter?yes:no;scriptedCount=enter?4:3;scriptedPosition=0;
        choices=afterChoice=0;testBeforeInput=inspect_laboratory;
        pages(ph,pw,vic,hp,eq,cloak,ff);
        testBeforeInput=nullptr;storyTracking=false;
        assert(scriptedPosition==scriptedCount);
        assert(choices==1 && afterChoice==(enter?2:1));
        assert(vic==(enter?5:0));
    }
    render_main_menu(0);
    assert(pairs[100].background==COLOR_WHITE && pairs[101].background==COLOR_LIGHT_BLUE);
    assert(cells[1][4].attributes==COLOR_PAIR(100));
    assert(cells[4][34].attributes==COLOR_PAIR(101));
    gameLanguage=Language::English;render_main_menu(0);
    wchar_t caption[133];for(int x=0;x<132;++x)caption[x]=cells[29][x].ch;caption[132]=0;
    assert(std::wcsstr(caption,L"Hold D to reset progress.") && !std::wcsstr(caption,L"seconds"));
    render_main_menu(0,true);for(int x=0;x<132;++x)caption[x]=cells[29][x].ch;
    assert(!std::wcsstr(caption,L"seconds"));
    std::puts("PASS: laboratory Yes/No in EN/PL has exactly one choice; no stale answers during follow-up; title/panels intact; blue GRA and shortened reset caption");
}
