#define THE_GRA_TEST_INPUT
#define main game_application_main
#include "../main.cpp"
#undef main
#include <cassert>

terminal_win32::Cell original[terminal_win32::rows][terminal_win32::columns];
void unchanged_choice(){
    using namespace terminal_win32;
    assert(!clickAdvances && !choiceNeedsClearing);
    assert(hp==100 && eq==0 && !skippingReadText);
    for(int y=0;y<rows;++y) for(int x=0;x<columns;++x) {
        assert(cells[y][x].ch==original[y][x].ch);
        assert(cells[y][x].attributes==original[y][x].attributes);
    }
}
int main(){
    using namespace terminal_win32;
    const int choices[]={'w','s','d','W','S','D'};
    for(int selected:choices){
        reset_game();storyTracking=true;terminal_layout(132,35);
        mvprose(4,3,"Twój ruch:");mvprose(6,6,"Tak (w)");mvprintw(8,6,"Nie (d)");
        for(int y=0;y<rows;++y) for(int x=0;x<columns;++x) original[y][x]=cells[y][x];
        const int input[]={' ',' ',selected};scriptedKeys=input;scriptedCount=3;scriptedPosition=0;
        skippingReadText=true;testBeforeInput=unchanged_choice;
        assert(choice_wait(900001)==selected && scriptedPosition==3);
        testBeforeInput=nullptr;assert(choiceNeedsClearing);
    }
    reset_game();storyTracking=true;
    const int once[]={' '};scriptedKeys=once;scriptedCount=1;scriptedPosition=0;
    assert(dialog_wait(900002)==' ' && scriptedPosition==1);
    scriptedPosition=0;assert(choice_wait(900003,true)==' ' && scriptedPosition==1);
    // These original math prompts use W/S/D choices without an enclosing loop.
    // Repeated spaces must not silently advance them to the next question.
    reset_game();storyTracking=true;ph=6;pw=22;
    const int math[]={' ',' ','w',' ','d',' ','s',' ','w',' '};
    scriptedKeys=math;scriptedCount=10;scriptedPosition=0;
    pages(ph,pw,vic,hp,eq,cloak,ff);
    assert(scriptedPosition==10 && hp==100 && vic==0);
    std::puts("PASS: spaces ignored for all W/S/D variants with screen/state intact; ordinary dialogue and any-key prompts still accept space; standalone choice prompts cannot be skipped");
}
