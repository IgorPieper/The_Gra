#define THE_GRA_TEST_INPUT
#define main game_application_main
#include "../main.cpp"
#undef main
#include <cassert>

template<std::size_t N> void keys(const int (&input)[N]) {
    terminal_win32::scriptedKeys=input;
    terminal_win32::scriptedCount=N;
    terminal_win32::scriptedPosition=0;
}
void all_keys_used(){ assert(terminal_win32::scriptedPosition==terminal_win32::scriptedCount); }
void event_at(int y,int x){
    ph=y;pw=x;storyTracking=true;terminal_layout(132,35);
    pages(ph,pw,vic,hp,eq,cloak,ff);storyTracking=false;
}
int main(){
    using namespace terminal_win32;
    profile=Profile{};
    for(const auto& alias:spellingAliases) assert(hash_text(alias.corrected)==hash_text(alias.original));
    gameLanguage=Language::English;
    int selected=2;
    assert(navigate_menu(9,selected,3) && selected==0);
    const int forward[]={258,261,'s','S','d','D',9};
    for(int key:forward){selected=2;assert(navigate_menu(key,selected,3) && selected==0);}
    const int backward[]={259,260,'w','W','a','A'};
    for(int key:backward){selected=0;assert(navigate_menu(key,selected,3) && selected==2);}
    render_main_menu(1);
    assert(pairs[110].foreground==COLOR_BLACK && pairs[110].background==COLOR_WHITE);
    assert(pairs[111].foreground==COLOR_WHITE && pairs[111].background==COLOR_BLACK);
    assert(!buttons[0].selected && buttons[1].selected && !buttons[2].selected);
    assert(cells[18][32].attributes==(A_BOLD|COLOR_PAIR(110)));
    assert(cells[22][32].attributes==(A_BOLD|COLOR_PAIR(111)));
    resetHoldEnabled=true; resetArmed=true; resetStarted=100;
    assert(!advance_reset_hold(2099));
    assert(advance_reset_hold(2100));
    assert(!advance_reset_hold(3000));
    resetArmed=true;terminal_reset_hold(false);assert(!advance_reset_hold(5000));
    terminal_clear_buttons();gridLeft=0;gridTop=0;pendingKey=0;
    terminal_dialog_clicks(true);procedure(nullptr,WM_LBUTTONUP,0,MAKELPARAM(100,100));assert(pendingKey==' ');
    pendingKey=0;terminal_dialog_clicks(false);procedure(nullptr,WM_LBUTTONUP,0,MAKELPARAM(100,100));assert(pendingKey==0);

    // First visit is manual. A repeat skips all read text but still takes damage.
    const int readThree[]={' ',' ',' '}; keys(readThree);reset_game();event_at(4,8);all_keys_used();assert(hp==90);
    const auto remembered=profile.seenDialogs;
    const int skipOne[]={'d'};keys(skipOne);reset_game();gameLanguage=Language::Polish;event_at(4,8);all_keys_used();assert(hp==90);
    assert(profile.seenDialogs==remembered);
    // Automatic rewards still execute too.
    keys(readThree);reset_game();event_at(8,4);all_keys_used();assert(eq==2);
    keys(skipOne);reset_game();event_at(8,4);all_keys_used();assert(eq==2);
    // Item exchange must consume an explicit new choice after skipping.
    const int readExchange[]={' ',' ','d',' '};keys(readExchange);reset_game();eq=1;event_at(6,16);all_keys_used();assert(eq==1 && hp==90);
    const int skipExchange[]={'d','w',' '};keys(skipExchange);reset_game();eq=1;event_at(6,16);all_keys_used();assert(eq==3 && hp==90 && !skippingReadText);
    // A genuinely new screen interrupts automatic skipping.
    storyTracking=true;clear();mvprose(4,3,"Nieznany testowy dialog");skippingReadText=true;
    const int once[]={' '};keys(once);dialog_wait(900001);all_keys_used();assert(!skippingReadText);
    // Language-independent reading history and ending flags survive restarts.
    profile.unlock(3);assert(save_profile());
    auto history=profile.seenDialogs;
    hp=17;eq=9;ph=8;pw=28;cloak=1;
    FILE* file=std::tmpfile();assert(file);assert(write_profile(file));
    assert(std::ftell(file)==16+static_cast<long>(history.size()*8));
    std::rewind(file);profile=Profile{};assert(read_profile(file));std::fclose(file);
    assert(profile.unlocked(3) && profile.seenDialogs==history);
    reset_game();assert(hp==100 && eq==0 && ph==5 && pw==4 && cloak==0);
    assert(profile.unlocked(3) && profile.seenDialogs==history);
    // Upgrade the original 12-byte profile without losing endings/language.
    file=std::tmpfile();const std::uint32_t old[]={0x54475231,16,1};std::fwrite(old,sizeof(old),1,file);std::rewind(file);
    assert(read_profile(file));std::fclose(file);assert(profile.unlocked(5) && gameLanguage==Language::Polish);
    // Holding D resets only persistent meta-progress, while preserving language.
    profile.remember(123);const int resetKeys[]={ResetProgressKey,'1'};keys(resetKeys);main_menu();all_keys_used();
    assert(profile.endings==0 && profile.seenDialogs.empty() && gameLanguage==Language::Polish);
    profile.unlock(1);load_profile();assert(profile.endings==0 && profile.seenDialogs.empty());
    std::puts("PASS: WASD/arrows/Tab wrapping, monochrome buttons, 2-second reset, dialog clicks, skip damage/rewards, exchange/new-text barriers, private metadata-only persistence and V1 migration");
}
