#pragma once
#include "terminal.h"
#include "profile.h"

inline int dialog_wait(unsigned site) {
    terminal_finish_choice();
    const auto key=dialog_key(site);
    const bool alreadySeen=profile.seen(key);
    profile.remember(key);
    int input;
    if(skippingReadText && alreadySeen) return ' ';
    if(!alreadySeen) skippingReadText=false;
    save_profile();
    terminal_dialog_clicks(true);
    input=getch();
    terminal_dialog_clicks(false);
    if((input=='d' || input=='D') && alreadySeen) skippingReadText=true;
    return input;
}
inline int choice_wait(unsigned,bool allowSpace=false) {
    skippingReadText=false; terminal_dialog_clicks(false);
    save_profile();
    int input;
    do { input=getch(); } while(input==' ' && !allowSpace);
    choiceNeedsClearing=storyTracking;
#ifndef _WIN32
    terminal_finish_choice();
#endif
    return input;
}
inline void reset_progress() {
    profile=Profile{};
    skippingReadText=false; storyTracking=false;
    save_profile();
}
