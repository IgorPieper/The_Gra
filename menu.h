#pragma once
#include "terminal.h"
#include "progress.h"
#include <string>

inline int text_cells(const char* text) {
    int result=0;
    for(;*text;++text) if((static_cast<unsigned char>(*text)&0xC0)!=0x80) ++result;
    return result;
}
inline void centered(int y,const char* text) {
    mvprintw(y,(terminal_columns()-text_cells(text))/2,"%s",text);
}
inline void draw_button(int y,const char* label,int key,bool selected,int width=28,int height=3) {
    int left=(terminal_columns()-width)/2;
    init_pair(110,COLOR_BLACK,COLOR_WHITE);
    init_pair(111,COLOR_WHITE,COLOR_BLACK);
    int color=COLOR_PAIR(selected?111:110);
    attron(color); attron(A_BOLD);
    for(int r=y;r<y+height;++r) for(int x=left;x<left+width;++x) mvprintw(r,x," ");
    centered(y+height/2,label);
    attroff(A_BOLD); attroff(color);
    terminal_register_button(y,left,width,height,key,selected);
}
inline void prepare_menu(int width,int height,bool escapeBack) {
    terminal_layout(width,height); terminal_clear_buttons();
    terminal_escape_returns(escapeBack);
    terminal_dialog_clicks(false);
    terminal_normal();
    clear();
}

inline bool navigate_menu(int key,int& selected,int count) {
    if(key>=MenuHoverKey && key<MenuHoverKey+count) { selected=key-MenuHoverKey; return true; }
    if(key==259 || key==260 || key=='w' || key=='W' || key=='a' || key=='A') { selected=(selected+count-1)%count; return true; }
    if(key==258 || key==261 || key==9 || key=='s' || key=='S' || key=='d' || key=='D') { selected=(selected+1)%count; return true; }
    return false;
}

inline void language_menu() {
    terminal_reset_hold(false);
    int selected=gameLanguage==Language::English?0:1;
    for(;;) {
        prepare_menu(60,22,true);
        centered(2,tr("JĘZYK","LANGUAGE"));
        centered(4,tr("Zmiana obejmuje całą grę.","Applies to the entire game."));
        draw_button(7,"English",'1',selected==0);
        draw_button(11,"Polski",'2',selected==1);
        draw_button(16,tr("Powrót","Back"),'3',selected==2);
        int key=getch();
        if(key==27 || key=='3') return;
        if(navigate_menu(key,selected,3)) continue;
        else {
            int choice=key=='1'?0:key=='2'?1:(key==13 || key==10 || key==' ')?selected:-1;
            if(choice==2) return;
            if(choice>=0) {
                gameLanguage=choice==0?Language::English:Language::Polish;
                selected=choice;
                if(!save_profile()) {
                    centered(20,tr("Nie można zapisać ustawienia.","Could not save your preference.")); getch();
                }
            }
        }
    }
}

inline const char* ending_name(int ending) {
    const char* polish[]={"", "Porwanie księżniczki", "Ruiny areny", "Zatrzymany czas", "Koniec sił", "Eksperyment Profesora", "Spółka transportowa", "Księżniczka z Księżyca", "Wirus", "Bez przebrania"};
    const char* english[]={"", "The Princess Abducted", "Arena Ruins", "Time Stands Still", "Out of Health", "The Professor's Experiment", "The Transport Company", "The Moon Princess", "The Virus", "No Disguise"};
    return tr(polish[ending],english[ending]);
}
inline const char* ending_hint(int ending) {
    const char* polish[]={"",
        "Nie zapomnij o misji Władcy Demonów. Znajdź przebranie, dotrzyj do zamku ludzi i odszukaj komnatę księżniczki.",
        "Nie każda podróż kończy się w zamku. Odwiedź ruiny areny, ale tym razem zostaw różę za sobą.",
        "Zerwij różę w królewskich ogrodach. Zachowaj ją do spotkania ze wspomnieniami przy grobie w ruinach areny.",
        "Do tego finału wystarczy, że zabraknie ci życia. Świat oferuje całkiem sporo okazji do sprawdzenia tej teorii.",
        "Za królewskimi ogrodami pracuje Profesor. Jego laboratorium ma złą sławę. Co się stanie, jeśli mimo ostrzeżeń wejdziesz?",
        "Wykonuj kolejne przysługi dla kultystów. Najmniejsze skrzypce na świecie powinny trafić do kultysty w sklepie z rupieciami.",
        "A może polecenie o księżniczce da się zinterpretować nieco inaczej? Rozejrzyj się w sklepie z zabawkami.",
        "Posłuchaj piratów, zdobądź łopatę i poszukaj skarbu na podejrzanie znajomej zielonej polanie przy mieście ludzi.",
        "Wejdź do kraju ludzi bez płaszcza. Bycie najbardziej rozpoznawalnym zdrajcą ma pewne... konsekwencje."
    };
    const char* english[]={"",
        "Remember the Demon Lord's mission. Find a disguise, reach the human castle and seek the princess's chamber.",
        "Not every journey ends in a castle. Visit the arena ruins, but leave the rose behind this time.",
        "Pick a rose in the royal gardens. Keep it for a meeting with old memories at the grave in the arena ruins.",
        "This ending only requires you to run out of health. The world offers plenty of chances to test that theory.",
        "Beyond the royal gardens, the Professor is hard at work. His laboratory has a bad reputation. What if you enter despite the warnings?",
        "Follow the cultists' chain of errands. The world's smallest violin belongs with the cultist in the junk shop.",
        "Could the order about a princess mean something a little different? Have a look around the toy shop.",
        "Listen to the pirates, obtain a shovel and seek treasure in the suspiciously familiar green meadow beside the human city.",
        "Enter the human realm without a cloak. Being its most recognisable traitor has certain... consequences."
    };
    return tr(polish[ending],english[ending]);
}
inline void wrapped_hint(int y,const char* text) {
    std::string line,word;
    for(const char* cursor=text;;++cursor) {
        if(*cursor && *cursor!=' ') { word+=*cursor; continue; }
        if(!word.empty()) {
            std::string next=line.empty()?word:line+" "+word;
            if(text_cells(next.c_str())>54 && !line.empty()) { centered(y++,line.c_str());line=word; }
            else line=next;
            word.clear();
        }
        if(!*cursor) break;
    }
    if(!line.empty()) centered(y,line.c_str());
}
inline void render_ending_hint(int ending) {
    prepare_menu(70,24,true);
    char title[128];std::snprintf(title,sizeof(title),tr("Zakończenie %d","Ending %d"),ending);centered(1,title);
    centered(3,profile.unlocked(ending)?ending_name(ending):tr("Nieodkryte","Undiscovered"));
    centered(6,tr("PODPOWIEDŹ","HINT"));
    wrapped_hint(9,ending_hint(ending));
    draw_button(19,tr("Powrót","Back"),'1',true);
}
inline void ending_hint_menu(int ending) {
    for(;;) {
        render_ending_hint(ending);
        int key=getch();
        if(key==27 || key=='1' || key==13 || key==10 || key==' ') return;
    }
}
inline void draw_ending_row(int y,const char* text,int key,bool selected) {
    constexpr int left=10,width=50;
    init_pair(112,COLOR_WHITE,COLOR_BLACK);
    init_pair(113,COLOR_BLACK,COLOR_WHITE);
    int color=COLOR_PAIR(selected?113:112);
    attron(color);
    for(int x=left;x<left+width;++x) mvprintw(y,x," ");
    mvprintw(y,left+2,"%s",text);
    attroff(color);
    terminal_register_button(y,left,width,1,key,selected);
}
inline void render_endings_menu(int selected) {
    prepare_menu(70,29,true);
    centered(1,tr("ZAKOŃCZENIA","ENDINGS"));
    int count=0;for(int n=1;n<=9;++n) if(profile.unlocked(n)) ++count;
    char text[256];std::snprintf(text,sizeof(text),tr("Odkryte: %d / 9","Discovered: %d / 9"),count);centered(3,text);
    for(int n=1;n<=9;++n) {
        std::snprintf(text,sizeof(text),"%d. %s",n,profile.unlocked(n)?ending_name(n):tr("??? — Nieodkryte","??? — Undiscovered"));
        draw_ending_row(5+(n-1)*2,text,'0'+n,selected==n-1);
    }
    draw_button(25,tr("Powrót","Back"),'0',selected==9);
    centered(28,tr("Strzałki / WASD / Tab · Enter lub klik: podpowiedź","Arrows / WASD / Tab · Enter or click: hint"));
}
inline void endings_menu() {
    terminal_reset_hold(false);
    int selected=0;
    for(;;) {
        render_endings_menu(selected);
        int key=getch();
        if(key==27 || key=='0') return;
        if(navigate_menu(key,selected,10)) continue;
        int choice=(key>='1' && key<='9')?key-'1':(key==13 || key==10 || key==' ')?selected:-1;
        if(choice==9) return;
        if(choice>=0) { selected=choice;ending_hint_menu(choice+1); }
    }
}

inline void render_main_menu(int selected,bool resetNotice=false) {
    prepare_menu(92,30,false);
    draw_start_logo();
    terminal_reset_hold(true);
    draw_button(17,"Start",'1',selected==0);
    draw_button(21,tr("Język","Language"),'2',selected==1);
    draw_button(25,tr("Zakończenia","Endings"),'3',selected==2);
    centered(29,resetNotice?tr("Postęp zresetowany. Przytrzymaj D, aby zresetować postęp.","Progress reset. Hold D to reset progress.")
        :tr("Przytrzymaj D, aby zresetować postęp.","Hold D to reset progress."));
}
inline void main_menu() {
    int selected=0;
    bool resetNotice=false;
    for(;;) {
        render_main_menu(selected,resetNotice);
        int key=getch();
        if(key==ResetProgressKey) { reset_progress(); resetNotice=true; continue; }
        if(navigate_menu(key,selected,3)) continue;
        else {
            int choice=(key>='1' && key<='3')?key-'1':(key==13 || key==10 || key==' ')?selected:-1;
            if(choice==0) { terminal_clear_buttons(); terminal_escape_returns(false); terminal_reset_hold(false); return; }
            if(choice==1) language_menu();
            if(choice==2) endings_menu();
        }
    }
}

inline void return_to_menu_prompt(bool saved) {
    terminal_clear_buttons(); terminal_escape_returns(true);
    if(!saved) centered(17,tr("Nie można zapisać zakończenia.","Could not save the ending."));
    draw_button(19,tr("Powrót do menu","Return to menu"),'1',true,32);
    for(;;) { int key=getch(); if(key==27 || key=='1' || key==13 || key==10 || key==' ') break; }
    terminal_clear_buttons(); terminal_escape_returns(false);
}
