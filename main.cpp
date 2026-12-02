#include "terminal.h"
#include <clocale>
#include "map.cpp"
#include "position.cpp"
#include "ending.cpp"
#include "pages.cpp"
#include "start.cpp"
#include "menu.h"

int ph = 5;
int pw = 4;
int vic = 0;
int hp = 100;
int eq = 0;
int cloak = 0;
int ff = 1;

void reset_game(){
    ph=5; pw=4; vic=0; hp=100; eq=0; cloak=0; ff=1;
    before=2; skip=0; skipp=0; slime=0; krasno=0; pusto=0;
    terminal_clear_buttons(); terminal_escape_returns(false);
    terminal_reset_hold(false); terminal_dialog_clicks(false);
    skippingReadText=false; storyTracking=false;
    terminal_normal();
    clear();
}

void play_game(){
    reset_game();
    terminal_layout(132,35);
    while(vic==0){
        storyTracking=true;
        pages(ph,pw,vic,hp,eq,cloak,ff);
        storyTracking=false;
        if(vic>0) break;
        show_map(); position(ph,pw); travel(ph,pw,vic);
    }
    skippingReadText=false; storyTracking=false;
    profile.unlock(vic);
    bool saved=save_profile();
    victory(vic);
    return_to_menu_prompt(saved);
}

auto main() -> int{

std::setlocale(LC_ALL, "");

initscr();
keypad(stdscr, TRUE);
noecho();

load_profile();
#ifdef _WIN32
terminal_win32::onClose=[](){ save_profile(); };
#endif
for(;;){ main_menu(); play_game(); }

return 0;
}
