#define THE_GRA_TEST_INPUT
#define main game_application_main
#include "../main.cpp"
#undef main
#include <cassert>

int expectedEnding=0, hintScreens=0;
void inspect_hint(){
    using namespace terminal_win32;
    if(viewportRows!=24) return;
    ++hintScreens;
    wchar_t heading[133];for(int x=0;x<132;++x)heading[x]=cells[1][x].ch;heading[132]=0;
    wchar_t number[8];std::swprintf(number,8,L"%d",expectedEnding);
    assert(std::wcsstr(heading,number));
    int displayed=0;
    for(int y=9;y<19;++y) for(int x=0;x<70;++x) if(cells[y][x].ch!=L' ') {
        assert(x>=8 && x<62);++displayed;
    }
    wchar_t expected[2048];MultiByteToWideChar(CP_UTF8,0,ending_hint(expectedEnding),-1,expected,2048);
    int count=0;for(int i=0;expected[i];++i) if(expected[i]!=L' ')++count;
    assert(displayed==count);
}
int main(){
    using namespace terminal_win32;
    profile=Profile{};
    const Language languages[]={Language::English,Language::Polish};
    for(Language language:languages) {
        gameLanguage=language;
        for(int ending=1;ending<=9;++ending) {
            expectedEnding=ending;hintScreens=0;testBeforeInput=inspect_hint;
            const int script[]={'0'+ending,'1',27};
            scriptedKeys=script;scriptedCount=3;scriptedPosition=0;
            endings_menu();
            assert(scriptedPosition==3 && hintScreens==1);
            assert(profile.endings==0 && profile.seenDialogs.empty());
        }
    }
    testBeforeInput=nullptr;render_endings_menu(8);
    assert(buttonCount==10 && buttons[8].selected && buttons[8].key=='9' && buttons[9].key=='0');
    for(int i=0;i<9;++i) {
        int pair=(cells[buttons[i].y][buttons[i].x].attributes>>8)&255;
        assert(pairs[pair].background==(i==8?COLOR_WHITE:COLOR_BLACK));
        assert(pairs[pair].foreground==(i==8?COLOR_BLACK:COLOR_WHITE));
    }
    gridLeft=17;gridTop=23;cellWidth=10;cellHeight=20;pendingKey=0;
    int x=gridLeft+(buttons[8].x+1)*cellWidth,y=gridTop+buttons[8].y*cellHeight+2;
    assert(buttonKeyAt(x,y)=='9');
    procedure(nullptr,WM_MOUSEMOVE,0,MAKELPARAM(x,y));assert(pendingKey==MenuHoverKey+8);
    pendingKey=0;procedure(nullptr,WM_LBUTTONUP,0,MAKELPARAM(x,y));assert(pendingKey=='9');
    pendingKey=0;
    int selected=9;assert(navigate_menu(9,selected,10) && selected==0);
    assert(navigate_menu('w',selected,10) && selected==9);
    const int keyboard[]={'w','a',13,'1','s',13};
    scriptedKeys=keyboard;scriptedCount=6;scriptedPosition=0;
    endings_menu();assert(scriptedPosition==6);
    profile.unlock(9);render_ending_hint(9);
    wchar_t label[133];for(int c=0;c<132;++c)label[c]=cells[3][c].ch;label[132]=0;
    assert(std::wcsstr(label,L"Bez przebrania"));
    std::puts("PASS: all 9 locked hints accessible in EN/PL; complete text wraps; keyboard navigation/wrapping and mouse ending 9; Back preserves selection; hints do not unlock progress");
}
