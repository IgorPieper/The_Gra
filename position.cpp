#include "progress.h"

void position(int position_height, int position_width){
	
	start_color();
	
	init_pair(7, COLOR_BLACK, COLOR_RED);
	
	attron(COLOR_PAIR(7));
		mvmap(position_height, position_width, "  ");
		move(0,0);
	attroff(COLOR_PAIR(7));
}

int before = 2;

void show_travel_options(int position_height, int position_width){
	
	mvmap(15, 2, "                             ");
	mvmap(17, 2, "                             ");
	mvmap(16, 2, "                             ");
	
	if (position_height>2 && before!=0){
		mvmap(11, 2, "> Chcę udać się w górę (W)");
	}
	if (position_width<=26){	
		mvmap(12, 2, "> Chcę udać się w prawo (D)");
	}
	if (position_height<8 && before!=1){
		mvmap(13, 2, "> Chcę udać się w dół (S)");
	}

}

void travel(int &position_height, int &position_width, int &victory){
	show_travel_options(position_height, position_width);
	
	while(true){
		
		move(map_screen_y(14), map_screen_x(2));
		int wybor = choice_wait(2000);
		
		if((wybor==259 || wybor=='w' || wybor=='W') && (before==1 || before==2) && position_height>2){
		
			position_height--;
			
			before=1;
			
			break;
			
		} else if ((wybor==261 || wybor=='d' || wybor=='D') && position_width<=26){
		
			position_width+=2;
			
			before=2;
			
			break;
			
		} else if ((wybor==258 || wybor=='s' || wybor=='S') && (before==0 || before==2) && position_height<8){
		
			position_height++;
			
			before=0;
			
			break;
		} else if (position_width>26 && position_height>=8){
			
			victory=2;
			
			break;
		} else if (position_width>26 && position_height<=2){
			
			victory=3;
			
			break;
		}

	}
}
