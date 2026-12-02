#define THE_GRA_TEST_INPUT
#define main game_application_main
#include "../main.cpp"
#undef main
#include <cassert>

int main() {
    using namespace terminal_win32;
    assert(gameLanguage==Language::English);
    for(const auto& item:englishTranslations) {
        char translated[8192];
        assert(std::strcmp(localize_text(item.polish,translated,sizeof(translated)),item.english)==0);
    }
    render_main_menu(0);
    assert(buttonCount==3);
    assert(buttons[0].key=='1' && buttons[1].key=='2' && buttons[2].key=='3');
    // The same layout drives drawing and mouse hit testing at each scale.
    for(int width=6;width<=20;++width) {
        cellWidth=width; cellHeight=2*width; gridLeft=17; gridTop=23;
        for(int i=0;i<3;++i) {
            const auto& b=buttons[i];
            assert(buttonKeyAt(gridLeft+b.x*cellWidth,gridTop+b.y*cellHeight)==b.key);
            assert(buttonKeyAt(gridLeft+(b.x+b.width)*cellWidth-1,gridTop+(b.y+b.height)*cellHeight-1)==b.key);
        }
        assert(buttonKeyAt(0,0)==0);
    }
    ph=8;pw=28;vic=7;hp=-10;eq=3;cloak=1;ff=0;
    before=1;skip=3;skipp=2;slime=10;krasno=10;pusto=14;
    profile.unlock(7);
    reset_game();
    assert(ph==5 && pw==4 && vic==0 && hp==100 && eq==0 && cloak==0 && ff==1);
    assert(before==2 && skip==0 && skipp==0 && slime==0 && krasno==0 && pusto==0);
    assert(buttonCount==0 && profile.unlocked(7));
    for(int ending=1;ending<=9;++ending) {
        profile.unlock(ending); victory(ending);
        // Every ending can be followed by the same start screen.
        render_main_menu(0); assert(buttonCount==3 && viewportColumns==92 && viewportRows==30);
    }
    assert(profile.endings==511);
    gameLanguage=Language::Polish;
    FILE* file=std::tmpfile(); assert(file); assert(write_profile(file));
    std::rewind(file); profile.endings=0; gameLanguage=Language::English;
    assert(read_profile(file)); assert(profile.endings==511 && gameLanguage==Language::Polish);
    std::fclose(file);
    file=std::tmpfile(); assert(file); std::fputs("bad data",file); std::rewind(file);
    assert(!read_profile(file)); std::fclose(file);
    char translated[8192];
    gameLanguage=Language::English;
    assert(std::strcmp(localize_text("Punkty Życia   ",translated,sizeof(translated)),"Health Points   ")==0);
    terminal_layout(132,35);
    mvtitle("Królewskie Ogrody");
    assert(cells[1][(132-13)/2].ch==L'R');
    clear(); show_map(); position(6,6); show_travel_options(6,6);
    int playerCells=0; for(auto& line:cells) for(auto& cell:line) if(cell.attributes==COLOR_PAIR(7)) ++playerCells;
    assert(playerCells==2);
    // Exercise the real menus, rather than only their drawing routines.
    const int menuKeys[]={'2','2','3','3',27,'1'};
    scriptedKeys=menuKeys; scriptedCount=sizeof(menuKeys)/sizeof(int); scriptedPosition=0;
    main_menu();
    assert(gameLanguage==Language::Polish && scriptedPosition==scriptedCount);
    const int route[]={
        ' ',' ',' ',' ',' ',' ',' ',' ',' ', 'w', // tutorial, then up
        ' ',' ',' ',' ', 'd',' ', 'w',           // gardens, leave rose, up
        ' ',' ',' ', 'd',' ', 'w',               // stranger, leave, up
        ' ', 'w', ' ', ' ', '1'                 // laboratory, enter, ending, menu
    };
    profile.endings=0;
    const Language languages[]={Language::English,Language::Polish};
    for(Language language:languages) {
        gameLanguage=language;
        scriptedKeys=route; scriptedCount=sizeof(route)/sizeof(int); scriptedPosition=0;
        play_game();
        assert(vic==5 && profile.unlocked(5) && scriptedPosition==scriptedCount);
        render_main_menu(0); assert(buttonCount==3);
    }
    profile.endings=0; gameLanguage=Language::English;
    load_profile(); assert(profile.unlocked(5) && gameLanguage==Language::Polish);
    std::puts("PASS: all translations; clickable menus; real language/gallery navigation; 2 complete start-to-ending-to-menu runs (EN/PL); persistent unlocks; resets");
}
