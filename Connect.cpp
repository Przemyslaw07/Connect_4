#include <ctime>
#include <cstdlib>
#include <conio.h>
#include <stdio.h>
#include <cmath>
#include <cctype>

#include "Connect.h"

Con::Con(){
	for(int ix = 0; ix < 7; ix++){
		for(int iy = 0; iy < 6; iy++){
			board[ix][iy] = 'x';
		}
	}
	setting();
};
void Con::setting(){
	printf("Do you want to play in single player or multiplayer mode?\n[1] Single player\n[2] Multiplayer\n[Esc] Exit");
	int answermode;
	do{
		answermode = getch();
	}while((answermode != 49) && (answermode != 50) && (answermode != 27));
	system("cls");
	switch(answermode){
		case 49:
			difset();
			break;
		case 50:
			difficulty = 0;
			setconf();
			break;
	}
};
void Con::difset(){
	printf("Which level of difficulty do you choose?\n[1] Very Easy\n[2] Easy\n[3] Medium\n[4] Hard\n[5] Impossible\n[Esc] Return");
	int answerdif;
	do{
		answerdif = getch();
	}while((answerdif != 49) && (answerdif != 50) && (answerdif != 51) && (answerdif != 52) && (answerdif != 53) && (answerdif != 27));
	system("cls");
	switch(answerdif){
		case 49:
			difficulty = 1;
			setconf();
			break;
		case 50:			
			difficulty = 2;
			setconf();
			break;
		case 51:
			difficulty = 3;
			setconf();
			break;
		case 52:
			difficulty = 4;
			setconf();
			break;
		case 53:
			difficulty = 5;
			setconf();
			break;
		case 27:
			setting();
			break;
	};
};
void Con::setconf(){
	int answerconf;
	switch(difficulty){
		case 0:
			printf("Mode: Multiplayer\n\nDo you confirm the settings?\n[Enter] Yes\n[Esc] No, return");
			do{
				answerconf = getch();
			}while((answerconf != 13) && (answerconf != 27));
			system("cls");
			switch(answerconf){
				case 13:
					redturn();
					break;
				case 27:
					setting();
					break;
			}
			break;
		case 1:
			printf("Mode: Single player\nDifficulty: Very Easy\n\nDo you confirm the settings?\n[Enter] Yes\n[Esc] No, return");
			do{
				answerconf = getch();
			}while((answerconf != 13) && (answerconf != 27));
			system("cls");
			switch(answerconf){
				case 13:
					redturn();
					break;
				case 27:
					difset();
					break;
			}
			break;
		case 2:
			printf("Mode: Single player\nDifficulty: Easy\n\nDo you confirm the settings?\n[Enter] Yes\n[Esc] No, return");
			do{
				answerconf = getch();
			}while((answerconf != 13) && (answerconf != 27));
			system("cls");
			switch(answerconf){
				case 13:
					redturn();
					break;
				case 27:
					difset();
					break;
			}
			break;
		case 3:
			printf("Mode: Single player\nDifficulty: Medium\n\nDo you confirm the settings?\n[Enter] Yes\n[Esc] No, return");
			do{
				answerconf = getch();
			}while((answerconf != 13) && (answerconf != 27));
			system("cls");
			switch(answerconf){
				case 13:
					redturn();
					break;
				case 27:
					difset();
					break;
			}
			break;
		case 4:
			printf("Mode: Single player\nDifficulty: Hard\n\nDo you confirm the settings?\n[Enter] Yes\n[Esc] No, return");
			do{
				answerconf = getch();
			}while((answerconf != 13) && (answerconf != 27));
			system("cls");
			switch(answerconf){
				case 13:
					redturn();
					break;
				case 27:
					difset();
					break;
			}
			break;
		case 5:
			printf("Mode: Single player\nDifficulty: Impossible\n\nDo you confirm the settings?\n[Enter] Yes\n[Esc] No, return");
			do{
				answerconf = getch();
			}while((answerconf != 13) && (answerconf != 27));
			system("cls");
			switch(answerconf){
				case 13:
					redturn();
					break;
				case 27:
					difset();
					break;
			}
			break;
	}
};
void Con::redturn(){
	showboard();
	int tempy = playerchoice();
	if(tempy != 100) set(tempy, 'r');
};
void Con::yellowturn(){
	showboard();
	int tempy;
	switch(difficulty){
		case 0:
			tempy = playerchoice();
			break;
		default:
			tempy = AIchoice(difficulty);
	}
	if(tempy != 100) set(tempy, 'y');
};
void Con::showboard(){
	system("color");
	for(int i = 0; i < 44; i++){
    	printf("\x1B[44m \x1B[0m"); //blue
	}
	printf("\n");
	printf("\x1B[44m \x1B[0m");
	for(int i = 0; i < 7; i++){
		printf("\x1B[44m \x1B[0m");
		printf("\x1B[47;30mCol%i\x1B[0m",i+1);
		printf("\x1B[44m \x1B[0m");
	}
	printf("\x1B[44m \x1B[0m\n");
	for(int ty = 0; ty < 6; ty++){
		for(int i2 = 0; i2 < 44; i2++){
	   		printf("\x1B[44m \x1B[0m"); //blue
		}
		printf("\n");
		for(int i1 = 0; i1 < 2; i1++){
			printf("\x1B[44m \x1B[0m"); //blue
			for(int tx = 0; tx < 7; tx++){
				printf("\x1B[44m \x1B[0m"); //blue
				if(board[tx][ty] == 'r'){
					for(int i2 = 0; i2 < 4; i2++){
						printf("\x1B[41m \x1B[0m"); //red
					}
				}else if(board[tx][ty] == 'y'){
					for(int i2 = 0; i2 < 4; i2++){
						printf("\x1B[43m \x1B[0m"); //yellow
					}
				}else{
					for(int i2 = 0; i2 < 4; i2++){
						putch(' ');
					}
				}
				printf("\x1B[44m \x1B[0m"); //blue
			}
			printf("\x1B[44m \x1B[0m\n"); //blue
		}
	}
	for(int i2 = 0; i2 < 44; i2++){
   		printf("\x1B[44m \x1B[0m"); //blue
	}
	printf("\n\n");
};
int Con::playerchoice(){
	printf("Select the column from 1 to 7 where you want to drop your checker\nIf you want to exit game press [Esc]");
	int answercol;
	bool napis = false;
	char value;
	do{
		do{
			answercol = getch();
		}while((answercol != 49) && (answercol != 50) && (answercol != 51) && (answercol != 52) && (answercol != 53) && (answercol != 54) && (answercol != 55) && (answercol != 27));
		if(answercol == 27) return 100;
		value = board[answercol - 49][0];
		if(value != 'x' && napis == false){
			printf("\nSelected column is full, please select another");
			napis = true;
		}
	}while(value != 'x');
	return (answercol - 49);
};	
int Con::AIchoice(int dif){
	int cy;
	switch(dif){
		case 1:
			cy = veryeasy();
			break;
		case 2:
			cy = easy();
			break;
		case 3:
			cy = medium();
			break;
		case 4:
			cy = hard();
			break;
		case 5:
			cy = impossible();
			break;
	};
	return cy;
};
void Con::set(int x ,char col){
	int y = 0;
	while((board[x][y] == 'x') && (y <= 5)){
		y++;
	};
	board[x][y-1] = col;
	wincheck(col, x, y-1);
};
void Con::wincheck(char col, int x, int y){
	bool winbool = false;
	int amount, tc;
	char value;
	// x
	amount = 1;
	tc = 1;
	value = board[x+tc][y];
	while((x+tc <= 6) && (x+tc >= 0) && (value == col)){
		amount++;
		tc++;
		value = board[x+tc][y];
	}
	tc = 1;
	value = board[x-tc][y];
	while((x-tc <= 6) && (x-tc >= 0) && (value == col)){
		amount++;
		tc++;
		value = board[x-tc][y];
	}
	if(amount >= 4) winbool = true;
	// y
	amount = 1;
	tc = 1;
	value = board[x][y+tc];
	while((y+tc <= 5) && (y+tc >= 0) && (value == col)){
		amount++;
		tc++;
		value = board[x][y+tc];
	}
	if(amount >= 4) winbool = true;
	// xy+-
	amount = 1;
	tc = 1;
	value = board[x+tc][y-tc];
	while((x+tc <= 6) && (x+tc >= 0) && (y-tc <= 5) && (y-tc >= 0) && (value == col)){
		amount++;
		tc++;
		value = board[x+tc][y-tc];
	}
	tc = 1;
	value = board[x-tc][y+tc];
	while((x-tc <= 6) && (x-tc >= 0) && (y+tc <= 5) && (y+tc >= 0) && (value == col)){
		amount++;
		tc++;
		value = board[x-tc][y+tc];
	}
	if(amount >= 4) winbool = true;
	// xy++
	amount = 1;
	tc = 1;
	value = board[x+tc][y+tc];
	while((x+tc <= 6) && (x+tc >= 0) && (y+tc <= 5) && (y+tc >= 0) && (value == col)){
		amount++;
		tc++;
		value = board[x+tc][y+tc];
	}
	tc = 1;
	value = board[x-tc][y-tc];
	while((x-tc <= 6) && (x-tc >= 0) && (y-tc <= 5) && (y-tc >= 0) && (value == col)){
		amount++;
		tc++;
		value = board[x-tc][y-tc];
	}
	if(amount >= 4) winbool = true;
	amount = 1;
	tc = 1;
	//win check
	if(winbool == true){
		win(col);
	}else{
		char valuecheck;
		bool draw = true;
		for(int i = 0; i < 7; i++){
			valuecheck = board[i][0];
			if(valuecheck == 'x'){
				draw = false;
				break;
			}
		}
		if(draw == false){
			system("cls");
			switch(col){
				case 'r':
					yellowturn();
					break;
				case 'y':
					redturn();
					break;
			}
		}else{
			drawfun();
		}
	}
};
void Con::win(char col){
	system("cls");
	showboard();
	switch(col){
		case 'r':
			printf("Red win");
			break;
		case 'y':
			printf("Yellow win");
			break;
	}
	printf("\nPress space to continue");
	int enter;
	do{
		enter = getch();
	}while(!(enter == 32));
};
void Con::drawfun(){
	system("cls");
	showboard();
	printf("Draw");
	printf("\nPress space to continue");
	int enter;
	do{
		enter = getch();
	}while(!(enter == 32));
};
int Con::veryeasy(){
	srand(time(0));
	int yv, y, amount = 0, score[7], max = 1, maxscore = 0;
	char value;
	for(int i = 0; i < 7; i++){
		y = 0;
		while((board[i][y] == 'x') && (y <= 5)){
			y++;
		};
		if(y != 0){
			y--;
			if((i + 1 >= 0) && (i + 1 <= 6)){
				value = board[i + 1][y];
				if((value == 'r') || (value == 'y')) amount++;
			}
			if((i - 1 >= 0) && (i - 1 <= 6)){
				value = board[i - 1][y];
				if((value == 'r') || (value == 'y')) amount++;
			}
			if((y + 1 >= 0) && (y + 1 <= 5)){
				value = board[i][y + 1];
				if((value == 'r') || (value == 'y')) amount++;
			}
			if((i + 1 >= 0) && (i + 1 <= 6) && (y + 1 >= 0) && (y + 1 <= 5)){
				value = board[i + 1][y + 1];
				if((value == 'r') || (value == 'y')) amount++;
			}
			if((i - 1 >= 0) && (i - 1 <= 6) && (y - 1 >= 0) && (y - 1 <= 5)){
				value = board[i - 1][y - 1];
				if((value == 'r') || (value == 'y')) amount++;
			}
			if((i + 1 >= 0) && (i + 1 <= 6) && (y - 1 >= 0) && (y - 1 <= 5)){
				value = board[i + 1][y - 1];
				if((value == 'r') || (value == 'y')) amount++;
			}
			if((i - 1 >= 0) && (i - 1 <= 6) && (y + 1 >= 0) && (y + 1 <= 5)){
				value = board[i - 1][y + 1];
				if((value == 'r') || (value == 'y')) amount++;
			}
			amount++;
			score[i] = amount;
			if(amount > max) max = amount;
			amount = 0;
		}else{
			score[i] = 0;
		}
	}
	for(int i = 0; i < 7; i++){
		amount = score[i];
		if(amount == max) maxscore++;
	}
	if(maxscore > 1){
		int drawscore[maxscore], drawscoreamount = 0;
		for(int i = 0; i < 7; i++){
			amount = score[i];
			if(amount == max){
				drawscore[drawscoreamount] = i;
				drawscoreamount++;
			}
		}
		int losamount = (rand() % drawscoreamount);
		yv = drawscore[losamount];
	}else{
		for(int i = 0; i < 7; i++){
			amount = score[i];
			if(amount == max) yv = i;
		}
	}
	return yv;
};
int Con::easy(){
	srand(time(0));
	int yv, y, amount = 0, score[7], max = 1, maxscore = 0;
	char value, firstvalue;
	for(int i = 0; i < 7; i++){
		y = 0;
		while((board[i][y] == 'x') && (y <= 5)){
			y++;
		};
		if(y != 0){
			y--;
			switch(y){
				case 1:
					amount += 2;
					break;
				case 2:
					amount += 6;
					break;
				case 3:
					amount += 8;
					break;
				case 4:
					amount += 4;
					break;
			}
			if((i + 1 >= 0) && (i + 1 <= 6)){
				value = board[i + 1][y];
				if((value == 'r') || (value == 'y')){
					amount += 10;
					firstvalue = value;
					if((i + 2 >= 0) && (i + 2 <= 6)){
						value = board[i + 2][y];
						if(value == firstvalue){
							amount += 20;
							if((i + 3 >= 0) && (i + 3 <= 6)){
								value = board[i + 3][y];
								if(value == firstvalue) amount += 40;
							}
						} 
					}	
				}
			}
			if((i - 1 >= 0) && (i - 1 <= 6)){
				value = board[i - 1][y];
				if((value == 'r') || (value == 'y')){
					amount += 10;
					firstvalue = value;
					if((i - 2 >= 0) && (i - 2 <= 6)){
						value = board[i - 2][y];
						if(value == firstvalue){
							amount += 20;
							if((i - 3 >= 0) && (i - 3 <= 6)){
								value = board[i - 3][y];
								if(value == firstvalue) amount += 40;
							}
						} 
					}	
				}
			}
			if((y + 1 >= 0) && (y + 1 <= 5)){
				value = board[i][y + 1];
				if((value == 'r') || (value == 'y')){
					amount += 10;
					firstvalue = value;
					if((y + 2 >= 0) && (y + 2 <= 5)){
						value = board[i][y + 2];
						if(value == firstvalue){
							amount += 20;
							if((y + 3 >= 0) && (y + 3 <= 5)){
								value = board[i][y + 3];
								if(value == firstvalue) amount += 40;
							}
						} 
					}	
				}
			}
			if((i + 1 >= 0) && (i + 1 <= 6) && (y + 1 >= 0) && (y + 1 <= 5)){
				value = board[i + 1][y + 1];
				if((value == 'r') || (value == 'y')){
					amount += 10;
					firstvalue = value;
					if((i + 2 >= 0) && (i + 2 <= 6) && (y + 2 >= 0) && (y + 2 <= 5)){
						value = board[i + 2][y + 2];
						if(value == firstvalue){
							amount += 20;
							if((i + 3 >= 0) && (i + 3 <= 6) && (y + 3 >= 0) && (y + 3 <= 5)){
								value = board[i + 3][y + 3];
								if(value == firstvalue) amount += 40;
							}
						} 
					}	
				}
			}
			if((i - 1 >= 0) && (i - 1 <= 6) && (y - 1 >= 0) && (y - 1 <= 5)){
				value = board[i - 1][y - 1];
				if((value == 'r') || (value == 'y')){
					amount += 10;
					firstvalue = value;
					if((i - 2 >= 0) && (i - 2 <= 6) && (y - 2 >= 0) && (y - 2 <= 5)){
						value = board[i - 2][y - 2];
						if(value == firstvalue){
							amount += 20;
							if((i - 3 >= 0) && (i - 3 <= 6) && (y - 3 >= 0) && (y - 3 <= 5)){
								value = board[i - 3][y - 3];
								if(value == firstvalue) amount += 40;
							}
						} 
					}	
				}
			}
			if((i + 1 >= 0) && (i + 1 <= 6) && (y - 1 >= 0) && (y - 1 <= 5)){
				value = board[i + 1][y - 1];
				if((value == 'r') || (value == 'y')){
					amount += 10;
					firstvalue = value;
					if((i + 2 >= 0) && (i + 2 <= 6) && (y - 2 >= 0) && (y - 2 <= 5)){
						value = board[i + 2][y - 2];
						if(value == firstvalue){
							amount += 20;
							if((i + 3 >= 0) && (i + 3 <= 6) && (y - 3 >= 0) && (y - 3 <= 5)){
								value = board[i + 3][y - 3];
								if(value == firstvalue) amount += 40;
							}
						} 
					}	
				}
			}
			if((i - 1 >= 0) && (i - 1 <= 6) && (y + 1 >= 0) && (y + 1 <= 5)){
				value = board[i - 1][y + 1];
				if((value == 'r') || (value == 'y')){
					amount += 10;
					firstvalue = value;
					if((i - 2 >= 0) && (i - 2 <= 6) && (y + 2 >= 0) && (y + 2 <= 5)){
						value = board[i - 2][y + 2];
						if(value == firstvalue){
							amount += 20;
							if((i - 3 >= 0) && (i - 3 <= 6) && (y + 3 >= 0) && (y + 3 <= 5)){
								value = board[i - 3][y + 3];
								if(value == firstvalue) amount += 40;
							}
						} 
					}	
				}
			}
			amount++;
			score[i] = amount;
			if(amount > max) max = amount;
			amount = 0;
		}else{
			score[i] = 0;
		}
	}
	for(int i = 0; i < 7; i++){
		amount = score[i];
		if(amount == max) maxscore++;
	}
	if(maxscore > 1){
		int drawscore[maxscore], drawscoreamount = 0;
		for(int i = 0; i < 7; i++){
			amount = score[i];
			if(amount == max){
				drawscore[drawscoreamount] = i;
				drawscoreamount++;
			}
		}
		int losamount = (rand() % drawscoreamount);
		yv = drawscore[losamount];
	}else{
		for(int i = 0; i < 7; i++){
			amount = score[i];
			if(amount == max) yv = i;
		}
	}	
	return yv;
};
int Con::medium(){
	int yv, y, ty, x, amount = 0, score[7], max = 1, maxscore = 0; 
	int lengthleft, lengthright, sumlength;
	char value;
	bool blockright, blockleft;
	for(int i = 0; i < 7; i++){
		y = 0;
		while((board[i][y] == 'x') && (y <= 5)){
			y++;
		};
		if(y != 0){
			y--;
			// height
			switch(y){
				case 0:
					amount += 1;
					break;
				case 1:
					amount += 3;
					break;
				case 2:
					amount += 8;
					break;
				case 3:
					amount += 5;
					break;
				case 4:
					amount += 3;
					break;
			}
			//start of x check
			// defence
			lengthleft = 0;
			lengthright = 0;
			blockright = true;
			blockleft = true;
			x = i + (lengthright + 1);
			if((x >= 0) && (x <= 6)){
				blockright = false;
				value = board[x][y];
				while(value == 'r'){
					lengthright++;
					x = i + (lengthright + 1);
					if((x < 0) || (x > 6)) break;
					value = board[x][y];
				}
				if((value == 'y') || (x < 0) || (x > 6)) blockright = true;
			}
			x = i - (lengthleft + 1);
			if((x >= 0) && (x <= 6)){
				blockleft = false;
				value = board[x][y];
				while(value == 'r'){
					lengthleft++;
					x = i - (lengthleft + 1);
					if((x < 0) || (x > 6)) break;
					value = board[x][y];
				}
				if((value == 'y') || (x < 0) || (x > 6)) blockleft = true;
			}
			sumlength = lengthleft + lengthright;
			if(sumlength >= 3){
				amount += 3000;
			}else if(sumlength == 2){
				if((blockright == false) && (blockleft == false)){
					amount += 2000;
				}else if(((blockright == true) && (blockleft == false)) || ((blockright == false) && (blockleft == true))){
					amount += 100;
				}
			}else if(sumlength == 1){
				if((blockright == false) && (blockleft == false)) amount += 10;
			}
			// attack
			lengthleft = 0;
			lengthright = 0;
			blockright = true;
			blockleft = true;
			x = i + (lengthright + 1);
			if((x >= 0) && (x <= 6)){
				blockright = false;
				value = board[x][y];
				while(value == 'y'){
					lengthright++;
					x = i + (lengthright + 1);
					if((x < 0) || (x > 6)) break;
					value = board[x][y];
				}
				if((value == 'r') || (x < 0) || (x > 6)) blockright = true;
			}
			x = i - (lengthleft + 1);
			if((x >= 0) && (x <= 6)){
				blockleft = false;
				value = board[x][y];
				while(value == 'y'){
					lengthleft++;
					x = i - (lengthleft + 1);
					if((x < 0) || (x > 6)) break;
					value = board[x][y];
				}
				if((value == 'r') || (x < 0) || (x > 6)) blockleft = true;
			}
			sumlength = lengthleft + lengthright;
			if(sumlength >= 3){
				amount += 5000;
			}else if(sumlength == 2){
				if((blockright == false) && (blockleft == false)){
					amount += 50;
				}else if(((blockright == true) && (blockleft == false)) || ((blockright == false) && (blockleft == true))){
					amount += 10;
				}
			}
			//end of x check
			//start of y check
			// defence
			lengthleft = 0;
			lengthright = 0;
			ty = y + (lengthright + 1);
			if((ty >= 0) && (ty <= 5)){
				value = board[i][ty];
				while(value == 'r'){
					lengthright++;
					ty = y + (lengthright + 1);
					if((ty < 0) || (ty > 5)) break;
					value = board[i][ty];
				}
			}
			ty = y - (lengthleft + 1);
			while((ty >= 0) && (ty <= 5)){
				lengthleft++;
				ty = y - (lengthleft + 1);
			}
			if(lengthright == 3){
				amount += 3000;
			}else if(lengthright == 2){
				if(lengthleft > 0){
					amount += 100;
				}
			}else if(lengthright == 1){
				if(lengthleft > 1){
					amount += 10;
				}
			}
			// attack
			lengthleft = 0;
			lengthright = 0;
			ty = y + (lengthright + 1);
			if((ty >= 0) && (ty <= 5)){
				value = board[i][ty];
				while(value == 'y'){
					lengthright++;
					ty = y + (lengthright + 1);
					if((ty < 0) || (ty > 5)) break;
					value = board[i][ty];
				}
			}
			ty = y - (lengthleft + 1);
			while((ty >= 0) && (ty <= 5)){
				lengthleft++;
				ty = y - (lengthleft + 1);
			}
			if(lengthright == 3){
				amount += 5000;
			}else if(lengthright == 2){
				if(lengthleft > 0){
					amount += 100;
				}
			}else if(lengthright == 1){
				if(lengthleft > 1){
					amount += 50;
				}
			}
			//end of y check
			//start of xy check
			// defence
			lengthleft = 0;
			lengthright = 0;
			blockright = true;
			blockleft = true;
			x = i + (lengthright + 1);
			ty = y + (lengthright + 1);
			if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
				blockright = false;
				value = board[x][ty];
				while(value == 'r'){
					lengthright++;
					x = i + (lengthright + 1);
					ty = y + (lengthright + 1);
					if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
					value = board[x][ty];
				}
				if((value == 'y') || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockright = true;
			}
			x = i - (lengthleft + 1);
			ty = y - (lengthleft + 1);
			if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
				blockleft = false;
				value = board[x][ty];
				while(value == 'r'){
					lengthleft++;
					x = i - (lengthleft + 1);
					ty = y - (lengthleft + 1);
					if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
					value = board[x][ty];
				}
				if((value == 'y') || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockleft = true;
			}
			sumlength = lengthleft + lengthright;
			if(sumlength >= 3){
				amount += 3000;
			}else if(sumlength == 2){
				if((blockright == false) && (blockleft == false)){
					amount += 2000;
				}else if(((blockright == true) && (blockleft == false)) || ((blockright == false) && (blockleft == true))){
					amount += 100;
				}
			}else if(sumlength == 1){
				if((blockright == false) && (blockleft == false)) amount += 10;
			}
			// attack
			lengthleft = 0;
			lengthright = 0;
			blockright = true;
			blockleft = true;
			x = i + (lengthright + 1);
			ty = y + (lengthright + 1);
			if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
				blockright = false;
				value = board[x][ty];
				while(value == 'y'){
					lengthright++;
					x = i + (lengthright + 1);
					ty = y + (lengthright + 1);
					if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
					value = board[x][ty];
				}
				if((value == 'r') || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockright = true;
			}
			x = i - (lengthleft + 1);
			ty = y - (lengthleft + 1);
			if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
				blockleft = false;
				value = board[x][ty];
				while(value == 'y'){
					lengthleft++;
					x = i - (lengthleft + 1);
					ty = y - (lengthleft + 1);
					if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
					value = board[x][ty];
				}
				if((value == 'r') || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockleft = true;
			}
			sumlength = lengthleft + lengthright;
			if(sumlength >= 3){
				amount += 5000;
			}else if(sumlength == 2){
				if((blockright == false) && (blockleft == false)){
					amount += 50;
				}else if(((blockright == true) && (blockleft == false)) || ((blockright == false) && (blockleft == true))){
					amount += 10;
				}
			}
			//end of xy check
			//start of yx check
			// defence
			lengthleft = 0;
			lengthright = 0;
			blockright = true;
			blockleft = true;
			x = i + (lengthright + 1);
			ty = y - (lengthright + 1);
			if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
				blockright = false;
				value = board[x][ty];
				while(value == 'r'){
					lengthright++;
					x = i + (lengthright + 1);
					ty = y - (lengthright + 1);
					if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
					value = board[x][ty];
				}
				if((value == 'y') || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockright = true;
			}
			x = i - (lengthleft + 1);
			ty = y + (lengthleft + 1);
			if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
				blockleft = false;
				value = board[x][ty];
				while(value == 'r'){
					lengthleft++;
					x = i - (lengthleft + 1);
					ty = y + (lengthleft + 1);
					if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
					value = board[x][ty];
				}
				if((value == 'y') || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockleft = true;
			}
			sumlength = lengthleft + lengthright;
			if(sumlength >= 3){
				amount += 3000;
			}else if(sumlength == 2){
				if((blockright == false) && (blockleft == false)){
					amount += 2000;
				}else if(((blockright == true) && (blockleft == false)) || ((blockright == false) && (blockleft == true))){
					amount += 100;
				}
			}else if(sumlength == 1){
				if((blockright == false) && (blockleft == false)) amount += 10;
			}
			// attack
			lengthleft = 0;
			lengthright = 0;
			blockright = true;
			blockleft = true;
			x = i + (lengthright + 1);
			ty = y - (lengthright + 1);
			if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
				blockright = false;
				value = board[x][ty];
				while(value == 'r'){
					lengthright++;
					x = i + (lengthright + 1);
					ty = y - (lengthright + 1);
					if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
					value = board[x][ty];
				}
				if((value == 'y') || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockright = true;
			}
			x = i - (lengthleft + 1);
			ty = y + (lengthleft + 1);
			if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
				blockleft = false;
				value = board[x][ty];
				while(value == 'r'){
					lengthleft++;
					x = i - (lengthleft + 1);
					ty = y + (lengthleft + 1);
					if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
					value = board[x][ty];
				}
				if((value == 'y') || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockleft = true;
			}
			sumlength = lengthleft + lengthright;
			if(sumlength >= 3){
				amount += 5000;
			}else if(sumlength == 2){
				if((blockright == false) && (blockleft == false)){
					amount += 50;
				}else if(((blockright == true) && (blockleft == false)) || ((blockright == false) && (blockleft == true))){
					amount += 10;
				}
			}
			//end of yx check
			//save col value
			if(amount < 1) amount = 1;
			score[i] = amount;
			if(amount > max) max = amount;
			amount = 0;
		}else{
			score[i] = 0;
		}
	}
	//check where to place
	for(int i = 0; i < 7; i++){
		amount = score[i];
		if(amount == max) maxscore++;
	}
	if(maxscore > 1){
		int drawscore[maxscore], drawscoreamount = 0;
		for(int i = 0; i < 7; i++){
			amount = score[i];
			if(amount == max){
				drawscore[drawscoreamount] = i;
				drawscoreamount++;
			}
		}
		srand(time(0));
		int losamount = (rand() % drawscoreamount);
		yv = drawscore[losamount];
	}else{
		for(int i = 0; i < 7; i++){
			amount = score[i];
			if(amount == max) yv = i;
		}
	}
	return yv;
};
int Con::hard(){
	int yv, y, ty, x, amount = 0, score[7], max = 1, maxscore = 0; 
	int lengthleft, lengthright, sumlength;
	char value;
	bool blockright, blockleft;
	for(int i = 0; i < 7; i++){
		y = 0;
		while((board[i][y] == 'x') && (y <= 5)){
			y++;
		};
		if(y != 0){
			y--;
			// height
			switch(y){
				case 0:
					amount += 1;
					break;
				case 1:
					amount += 3;
					break;
				case 2:
					amount += 8;
					break;
				case 3:
					amount += 5;
					break;
				case 4:
					amount += 3;
					break;
			}
			//start of x check
			// defence
			lengthleft = 0;
			lengthright = 0;
			blockright = true;
			blockleft = true;
			x = i + (lengthright + 1);
			if((x >= 0) && (x <= 6)){
				blockright = false;
				value = board[x][y];
				while(value == 'r'){
					lengthright++;
					x = i + (lengthright + 1);
					if((x < 0) || (x > 6)) break;
					value = board[x][y];
				}
				if((value == 'y') || (x < 0) || (x > 6)) blockright = true;
			}
			x = i - (lengthleft + 1);
			if((x >= 0) && (x <= 6)){
				blockleft = false;
				value = board[x][y];
				while(value == 'r'){
					lengthleft++;
					x = i - (lengthleft + 1);
					if((x < 0) || (x > 6)) break;
					value = board[x][y];
				}
				if((value == 'y') || (x < 0) || (x > 6)) blockleft = true;
			}
			sumlength = lengthleft + lengthright;
			if(sumlength >= 3){
				amount += 3000;
			}else if(sumlength == 2){
				if((blockright == false) && (blockleft == false)){
					amount += 2000;
				}else if(((blockright == true) && (blockleft == false)) || ((blockright == false) && (blockleft == true))){
					amount += 100;
				}
			}else if(sumlength == 1){
				if((blockright == false) && (blockleft == false)) amount += 10;
			}
			// attack
			lengthleft = 0;
			lengthright = 0;
			blockright = true;
			blockleft = true;
			x = i + (lengthright + 1);
			if((x >= 0) && (x <= 6)){
				blockright = false;
				value = board[x][y];
				while(value == 'y'){
					lengthright++;
					x = i + (lengthright + 1);
					if((x < 0) || (x > 6)) break;
					value = board[x][y];
				}
				if((value == 'r') || (x < 0) || (x > 6)) blockright = true;
			}
			x = i - (lengthleft + 1);
			if((x >= 0) && (x <= 6)){
				blockleft = false;
				value = board[x][y];
				while(value == 'y'){
					lengthleft++;
					x = i - (lengthleft + 1);
					if((x < 0) || (x > 6)) break;
					value = board[x][y];
				}
				if((value == 'r') || (x < 0) || (x > 6)) blockleft = true;
			}
			sumlength = lengthleft + lengthright;
			if(sumlength >= 3){
				amount += 5000;
			}else if(sumlength == 2){
				if((blockright == false) && (blockleft == false)){
					amount += 50;
				}else if(((blockright == true) && (blockleft == false)) || ((blockright == false) && (blockleft == true))){
					amount += 10;
				}
			}
			//end of x check
			//start of y check
			// defence
			lengthleft = 0;
			lengthright = 0;
			ty = y + (lengthright + 1);
			if((ty >= 0) && (ty <= 5)){
				value = board[i][ty];
				while(value == 'r'){
					lengthright++;
					ty = y + (lengthright + 1);
					if((ty < 0) || (ty > 5)) break;
					value = board[i][ty];
				}
			}
			ty = y - (lengthleft + 1);
			while((ty >= 0) && (ty <= 5)){
				lengthleft++;
				ty = y - (lengthleft + 1);
			}
			if(lengthright == 3){
				amount += 3000;
			}else if(lengthright == 2){
				if(lengthleft > 0){
					amount += 100;
				}
			}else if(lengthright == 1){
				if(lengthleft > 1){
					amount += 10;
				}
			}
			// attack
			lengthleft = 0;
			lengthright = 0;
			ty = y + (lengthright + 1);
			if((ty >= 0) && (ty <= 5)){
				value = board[i][ty];
				while(value == 'y'){
					lengthright++;
					ty = y + (lengthright + 1);
					if((ty < 0) || (ty > 5)) break;
					value = board[i][ty];
				}
			}
			ty = y - (lengthleft + 1);
			while((ty >= 0) && (ty <= 5)){
				lengthleft++;
				ty = y - (lengthleft + 1);
			}
			if(lengthright == 3){
				amount += 5000;
			}else if(lengthright == 2){
				if(lengthleft > 0){
					amount += 100;
				}
			}else if(lengthright == 1){
				if(lengthleft > 1){
					amount += 50;
				}
			}
			//end of y check
			//start of xy check
			// defence
			lengthleft = 0;
			lengthright = 0;
			blockright = true;
			blockleft = true;
			x = i + (lengthright + 1);
			ty = y + (lengthright + 1);
			if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
				blockright = false;
				value = board[x][ty];
				while(value == 'r'){
					lengthright++;
					x = i + (lengthright + 1);
					ty = y + (lengthright + 1);
					if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
					value = board[x][ty];
				}
				if((value == 'y') || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockright = true;
			}
			x = i - (lengthleft + 1);
			ty = y - (lengthleft + 1);
			if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
				blockleft = false;
				value = board[x][ty];
				while(value == 'r'){
					lengthleft++;
					x = i - (lengthleft + 1);
					ty = y - (lengthleft + 1);
					if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
					value = board[x][ty];
				}
				if((value == 'y') || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockleft = true;
			}
			sumlength = lengthleft + lengthright;
			if(sumlength >= 3){
				amount += 3000;
			}else if(sumlength == 2){
				if((blockright == false) && (blockleft == false)){
					amount += 2000;
				}else if(((blockright == true) && (blockleft == false)) || ((blockright == false) && (blockleft == true))){
					amount += 100;
				}
			}else if(sumlength == 1){
				if((blockright == false) && (blockleft == false)) amount += 10;
			}
			// attack
			lengthleft = 0;
			lengthright = 0;
			blockright = true;
			blockleft = true;
			x = i + (lengthright + 1);
			ty = y + (lengthright + 1);
			if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
				blockright = false;
				value = board[x][ty];
				while(value == 'y'){
					lengthright++;
					x = i + (lengthright + 1);
					ty = y + (lengthright + 1);
					if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
					value = board[x][ty];
				}
				if((value == 'r') || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockright = true;
			}
			x = i - (lengthleft + 1);
			ty = y - (lengthleft + 1);
			if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
				blockleft = false;
				value = board[x][ty];
				while(value == 'y'){
					lengthleft++;
					x = i - (lengthleft + 1);
					ty = y - (lengthleft + 1);
					if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
					value = board[x][ty];
				}
				if((value == 'r') || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockleft = true;
			}
			sumlength = lengthleft + lengthright;
			if(sumlength >= 3){
				amount += 5000;
			}else if(sumlength == 2){
				if((blockright == false) && (blockleft == false)){
					amount += 50;
				}else if(((blockright == true) && (blockleft == false)) || ((blockright == false) && (blockleft == true))){
					amount += 10;
				}
			}
			//end of xy check
			//start of yx check
			// defence
			lengthleft = 0;
			lengthright = 0;
			blockright = true;
			blockleft = true;
			x = i + (lengthright + 1);
			ty = y - (lengthright + 1);
			if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
				blockright = false;
				value = board[x][ty];
				while(value == 'r'){
					lengthright++;
					x = i + (lengthright + 1);
					ty = y - (lengthright + 1);
					if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
					value = board[x][ty];
				}
				if((value == 'y') || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockright = true;
			}
			x = i - (lengthleft + 1);
			ty = y + (lengthleft + 1);
			if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
				blockleft = false;
				value = board[x][ty];
				while(value == 'r'){
					lengthleft++;
					x = i - (lengthleft + 1);
					ty = y + (lengthleft + 1);
					if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
					value = board[x][ty];
				}
				if((value == 'y') || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockleft = true;
			}
			sumlength = lengthleft + lengthright;
			if(sumlength >= 3){
				amount += 3000;
			}else if(sumlength == 2){
				if((blockright == false) && (blockleft == false)){
					amount += 2000;
				}else if(((blockright == true) && (blockleft == false)) || ((blockright == false) && (blockleft == true))){
					amount += 100;
				}
			}else if(sumlength == 1){
				if((blockright == false) && (blockleft == false)) amount += 10;
			}
			// attack
			lengthleft = 0;
			lengthright = 0;
			blockright = true;
			blockleft = true;
			x = i + (lengthright + 1);
			ty = y - (lengthright + 1);
			if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
				blockright = false;
				value = board[x][ty];
				while(value == 'r'){
					lengthright++;
					x = i + (lengthright + 1);
					ty = y - (lengthright + 1);
					if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
					value = board[x][ty];
				}
				if((value == 'y') || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockright = true;
			}
			x = i - (lengthleft + 1);
			ty = y + (lengthleft + 1);
			if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
				blockleft = false;
				value = board[x][ty];
				while(value == 'r'){
					lengthleft++;
					x = i - (lengthleft + 1);
					ty = y + (lengthleft + 1);
					if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
					value = board[x][ty];
				}
				if((value == 'y') || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockleft = true;
			}
			sumlength = lengthleft + lengthright;
			if(sumlength >= 3){
				amount += 5000;
			}else if(sumlength == 2){
				if((blockright == false) && (blockleft == false)){
					amount += 50;
				}else if(((blockright == true) && (blockleft == false)) || ((blockright == false) && (blockleft == true))){
					amount += 10;
				}
			}
			//end of yx check
			amount += 3;
			//start of checking the capabilities
			if((y >= 1) && (y <= 5)){
				y--;
				//start of his x check
				lengthleft = 0;
				lengthright = 0;
				x = i + (lengthright + 1);
				if((x >= 0) && (x <= 6)){
					value = board[x][y];
					while(value == 'y'){
						lengthright++;
						x = i + (lengthright + 1);
						if((x < 0) || (x > 6)) break;
						value = board[x][y];
					}
				}
				x = i - (lengthleft + 1);
				if((x >= 0) && (x <= 6)){
					value = board[x][y];
					while(value == 'y'){
						lengthleft++;
						x = i - (lengthleft + 1);
						if((x < 0) || (x > 6)) break;
						value = board[x][y];
					}
				}
				sumlength = lengthleft + lengthright;
				if((sumlength >= 3) && (amount < 3000)) amount = 2;
				//end of x check
				//start of his xy check
				lengthleft = 0;
				lengthright = 0;
				x = i + (lengthright + 1);
				ty = y + (lengthright + 1);
				if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
					value = board[x][ty];
					while(value == 'y'){
						lengthright++;
						x = i + (lengthright + 1);
						ty = y + (lengthright + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board[x][ty];
					}
				}
				x = i - (lengthleft + 1);
				ty = y - (lengthleft + 1);
				if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
					value = board[x][ty];
					while(value == 'y'){
						lengthleft++;
						x = i - (lengthleft + 1);
						ty = y - (lengthleft + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board[x][ty];
					}
				}
				sumlength = lengthleft + lengthright;
				if((sumlength >= 3) && (amount < 3000)) amount = 2;
				//end of xy check
				//start of his yx check
				lengthleft = 0;
				lengthright = 0;
				x = i + (lengthright + 1);
				ty = y - (lengthright + 1);
				if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
					value = board[x][ty];
					while(value == 'y'){
						lengthright++;
						x = i + (lengthright + 1);
						ty = y - (lengthright + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board[x][ty];
					}
				}
				x = i - (lengthleft + 1);
				ty = y + (lengthleft + 1);
				if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
					value = board[x][ty];
					while(value == 'y'){
						lengthleft++;
						x = i - (lengthleft + 1);
						ty = y + (lengthleft + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board[x][ty];
					}
				}
				sumlength = lengthleft + lengthright;
				if((sumlength >= 3) && (amount < 3000)) amount = 2;
				//end of yx check
				//start of opp x check
				lengthleft = 0;
				lengthright = 0;
				x = i + (lengthright + 1);
				if((x >= 0) && (x <= 6)){
					value = board[x][y];
					while(value == 'r'){
						lengthright++;
						x = i + (lengthright + 1);
						if((x < 0) || (x > 6)) break;
						value = board[x][y];
					}
				}
				x = i - (lengthleft + 1);
				if((x >= 0) && (x <= 6)){
					value = board[x][y];
					while(value == 'r'){
						lengthleft++;
						x = i - (lengthleft + 1);
						if((x < 0) || (x > 6)) break;
						value = board[x][y];
					}
				}
				sumlength = lengthleft + lengthright;
				if((sumlength >= 3) && (amount < 3000)) amount = 1;
				//end of x check
				//start of opp xy check
				lengthleft = 0;
				lengthright = 0;
				x = i + (lengthright + 1);
				ty = y + (lengthright + 1);
				if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
					value = board[x][ty];
					while(value == 'r'){
						lengthright++;
						x = i + (lengthright + 1);
						ty = y + (lengthright + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board[x][ty];
					}
				}
				x = i - (lengthleft + 1);
				ty = y - (lengthleft + 1);
				if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
					value = board[x][ty];
					while(value == 'r'){
						lengthleft++;
						x = i - (lengthleft + 1);
						ty = y - (lengthleft + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board[x][ty];
					}
				}
				sumlength = lengthleft + lengthright;
				if((sumlength >= 3) && (amount < 3000)) amount = 1;
				//end of xy check
				//start of opp yx check
				lengthleft = 0;
				lengthright = 0;
				x = i + (lengthright + 1);
				ty = y - (lengthright + 1);
				if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
					value = board[x][ty];
					while(value == 'r'){
						lengthright++;
						x = i + (lengthright + 1);
						ty = y - (lengthright + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board[x][ty];
					}
				}
				x = i - (lengthleft + 1);
				ty = y + (lengthleft + 1);
				if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
					value = board[x][ty];
					while(value == 'r'){
						lengthleft++;
						x = i - (lengthleft + 1);
						ty = y + (lengthleft + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board[x][ty];
					}
				}
				sumlength = lengthleft + lengthright;
				if((sumlength >= 3) && (amount < 3000)) amount = 1;
				//end of yx check
			}
			//end of checking the capabilities
			//save col value
			if(amount < 1) amount = 1;
			score[i] = amount;
			if(amount > max) max = amount;
			amount = 0;
		}else{
			score[i] = 0;
		}
	}
	//check where to place
	for(int i = 0; i < 7; i++){
		amount = score[i];
		if(amount == max) maxscore++;
	}
	if(maxscore > 1){
		int drawscore[maxscore], drawscoreamount = 0;
		for(int i = 0; i < 7; i++){
			amount = score[i];
			if(amount == max){
				drawscore[drawscoreamount] = i;
				drawscoreamount++;
			}
		}
		srand(time(0));
		int losamount = (rand() % drawscoreamount);
		yv = drawscore[losamount];
	}else{
		for(int i = 0; i < 7; i++){
			amount = score[i];
			if(amount == max) yv = i;
		}
	}
	return yv;
};
int Con::impossible(){
	int yv, y, ty, x, amount = 0, score[7], max = 1, maxscore = 0; 
	int lengthleft, lengthright, sumlength;
	char value;
	bool blockright, blockleft;
	for(int i = 0; i < 7; i++){
		y = 0;
		while((board[i][y] == 'x') && (y <= 5)){
			y++;
		};
		if(y != 0){
			y--;
			// height
			switch(y){
				case 0:
					amount += 1;
					break;
				case 1:
					amount += 3;
					break;
				case 2:
					amount += 8;
					break;
				case 3:
					amount += 5;
					break;
				case 4:
					amount += 3;
					break;
			}
			//start of x check
			// defence
			lengthleft = 0;
			lengthright = 0;
			blockright = true;
			blockleft = true;
			x = i + (lengthright + 1);
			if((x >= 0) && (x <= 6)){
				blockright = false;
				value = board[x][y];
				while(value == 'r'){
					lengthright++;
					x = i + (lengthright + 1);
					if((x < 0) || (x > 6)) break;
					value = board[x][y];
				}
				if((value == 'y') || (x < 0) || (x > 6)) blockright = true;
			}
			x = i - (lengthleft + 1);
			if((x >= 0) && (x <= 6)){
				blockleft = false;
				value = board[x][y];
				while(value == 'r'){
					lengthleft++;
					x = i - (lengthleft + 1);
					if((x < 0) || (x > 6)) break;
					value = board[x][y];
				}
				if((value == 'y') || (x < 0) || (x > 6)) blockleft = true;
			}
			sumlength = lengthleft + lengthright;
			if(sumlength >= 3){
				amount += 3000;
			}else if(sumlength == 2){
				if((blockright == false) && (blockleft == false)){
					amount += 2000;
				}else if(((blockright == true) && (blockleft == false)) || ((blockright == false) && (blockleft == true))){
					amount += 100;
				}
			}else if(sumlength == 1){
				if((blockright == false) && (blockleft == false)) amount += 10;
			}
			// attack
			lengthleft = 0;
			lengthright = 0;
			blockright = true;
			blockleft = true;
			x = i + (lengthright + 1);
			if((x >= 0) && (x <= 6)){
				blockright = false;
				value = board[x][y];
				while(value == 'y'){
					lengthright++;
					x = i + (lengthright + 1);
					if((x < 0) || (x > 6)) break;
					value = board[x][y];
				}
				if((value == 'r') || (x < 0) || (x > 6)) blockright = true;
			}
			x = i - (lengthleft + 1);
			if((x >= 0) && (x <= 6)){
				blockleft = false;
				value = board[x][y];
				while(value == 'y'){
					lengthleft++;
					x = i - (lengthleft + 1);
					if((x < 0) || (x > 6)) break;
					value = board[x][y];
				}
				if((value == 'r') || (x < 0) || (x > 6)) blockleft = true;
			}
			sumlength = lengthleft + lengthright;
			if(sumlength >= 3){
				amount += 5000;
			}else if(sumlength == 2){
				if((blockright == false) && (blockleft == false)){
					amount += 50;
				}else if(((blockright == true) && (blockleft == false)) || ((blockright == false) && (blockleft == true))){
					amount += 10;
				}
			}
			//end of x check
			//start of y check
			// defence
			lengthleft = 0;
			lengthright = 0;
			ty = y + (lengthright + 1);
			if((ty >= 0) && (ty <= 5)){
				value = board[i][ty];
				while(value == 'r'){
					lengthright++;
					ty = y + (lengthright + 1);
					if((ty < 0) || (ty > 5)) break;
					value = board[i][ty];
				}
			}
			ty = y - (lengthleft + 1);
			while((ty >= 0) && (ty <= 5)){
				lengthleft++;
				ty = y - (lengthleft + 1);
			}
			if(lengthright == 3){
				amount += 3000;
			}else if(lengthright == 2){
				if(lengthleft > 0){
					amount += 100;
				}
			}else if(lengthright == 1){
				if(lengthleft > 1){
					amount += 10;
				}
			}
			// attack
			lengthleft = 0;
			lengthright = 0;
			ty = y + (lengthright + 1);
			if((ty >= 0) && (ty <= 5)){
				value = board[i][ty];
				while(value == 'y'){
					lengthright++;
					ty = y + (lengthright + 1);
					if((ty < 0) || (ty > 5)) break;
					value = board[i][ty];
				}
			}
			ty = y - (lengthleft + 1);
			while((ty >= 0) && (ty <= 5)){
				lengthleft++;
				ty = y - (lengthleft + 1);
			}
			if(lengthright == 3){
				amount += 5000;
			}else if(lengthright == 2){
				if(lengthleft > 0){
					amount += 100;
				}
			}else if(lengthright == 1){
				if(lengthleft > 1){
					amount += 50;
				}
			}
			//end of y check
			//start of xy check
			// defence
			lengthleft = 0;
			lengthright = 0;
			blockright = true;
			blockleft = true;
			x = i + (lengthright + 1);
			ty = y + (lengthright + 1);
			if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
				blockright = false;
				value = board[x][ty];
				while(value == 'r'){
					lengthright++;
					x = i + (lengthright + 1);
					ty = y + (lengthright + 1);
					if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
					value = board[x][ty];
				}
				if((value == 'y') || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockright = true;
			}
			x = i - (lengthleft + 1);
			ty = y - (lengthleft + 1);
			if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
				blockleft = false;
				value = board[x][ty];
				while(value == 'r'){
					lengthleft++;
					x = i - (lengthleft + 1);
					ty = y - (lengthleft + 1);
					if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
					value = board[x][ty];
				}
				if((value == 'y') || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockleft = true;
			}
			sumlength = lengthleft + lengthright;
			if(sumlength >= 3){
				amount += 3000;
			}else if(sumlength == 2){
				if((blockright == false) && (blockleft == false)){
					amount += 2000;
				}else if(((blockright == true) && (blockleft == false)) || ((blockright == false) && (blockleft == true))){
					amount += 100;
				}
			}else if(sumlength == 1){
				if((blockright == false) && (blockleft == false)) amount += 10;
			}
			// attack
			lengthleft = 0;
			lengthright = 0;
			blockright = true;
			blockleft = true;
			x = i + (lengthright + 1);
			ty = y + (lengthright + 1);
			if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
				blockright = false;
				value = board[x][ty];
				while(value == 'y'){
					lengthright++;
					x = i + (lengthright + 1);
					ty = y + (lengthright + 1);
					if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
					value = board[x][ty];
				}
				if((value == 'r') || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockright = true;
			}
			x = i - (lengthleft + 1);
			ty = y - (lengthleft + 1);
			if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
				blockleft = false;
				value = board[x][ty];
				while(value == 'y'){
					lengthleft++;
					x = i - (lengthleft + 1);
					ty = y - (lengthleft + 1);
					if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
					value = board[x][ty];
				}
				if((value == 'r') || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockleft = true;
			}
			sumlength = lengthleft + lengthright;
			if(sumlength >= 3){
				amount += 5000;
			}else if(sumlength == 2){
				if((blockright == false) && (blockleft == false)){
					amount += 50;
				}else if(((blockright == true) && (blockleft == false)) || ((blockright == false) && (blockleft == true))){
					amount += 10;
				}
			}
			//end of xy check
			//start of yx check
			// defence
			lengthleft = 0;
			lengthright = 0;
			blockright = true;
			blockleft = true;
			x = i + (lengthright + 1);
			ty = y - (lengthright + 1);
			if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
				blockright = false;
				value = board[x][ty];
				while(value == 'r'){
					lengthright++;
					x = i + (lengthright + 1);
					ty = y - (lengthright + 1);
					if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
					value = board[x][ty];
				}
				if((value == 'y') || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockright = true;
			}
			x = i - (lengthleft + 1);
			ty = y + (lengthleft + 1);
			if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
				blockleft = false;
				value = board[x][ty];
				while(value == 'r'){
					lengthleft++;
					x = i - (lengthleft + 1);
					ty = y + (lengthleft + 1);
					if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
					value = board[x][ty];
				}
				if((value == 'y') || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockleft = true;
			}
			sumlength = lengthleft + lengthright;
			if(sumlength >= 3){
				amount += 3000;
			}else if(sumlength == 2){
				if((blockright == false) && (blockleft == false)){
					amount += 2000;
				}else if(((blockright == true) && (blockleft == false)) || ((blockright == false) && (blockleft == true))){
					amount += 100;
				}
			}else if(sumlength == 1){
				if((blockright == false) && (blockleft == false)) amount += 10;
			}
			// attack
			lengthleft = 0;
			lengthright = 0;
			blockright = true;
			blockleft = true;
			x = i + (lengthright + 1);
			ty = y - (lengthright + 1);
			if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
				blockright = false;
				value = board[x][ty];
				while(value == 'r'){
					lengthright++;
					x = i + (lengthright + 1);
					ty = y - (lengthright + 1);
					if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
					value = board[x][ty];
				}
				if((value == 'y') || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockright = true;
			}
			x = i - (lengthleft + 1);
			ty = y + (lengthleft + 1);
			if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
				blockleft = false;
				value = board[x][ty];
				while(value == 'r'){
					lengthleft++;
					x = i - (lengthleft + 1);
					ty = y + (lengthleft + 1);
					if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
					value = board[x][ty];
				}
				if((value == 'y') || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockleft = true;
			}
			sumlength = lengthleft + lengthright;
			if(sumlength >= 3){
				amount += 5000;
			}else if(sumlength == 2){
				if((blockright == false) && (blockleft == false)){
					amount += 50;
				}else if(((blockright == true) && (blockleft == false)) || ((blockright == false) && (blockleft == true))){
					amount += 10;
				}
			}
			//end of yx check
			amount += 3;
			//start of checking the capabilities
			if((y >= 1) && (y <= 5)){
				y--;
				//start of his x check
				lengthleft = 0;
				lengthright = 0;
				x = i + (lengthright + 1);
				if((x >= 0) && (x <= 6)){
					value = board[x][y];
					while(value == 'y'){
						lengthright++;
						x = i + (lengthright + 1);
						if((x < 0) || (x > 6)) break;
						value = board[x][y];
					}
				}
				x = i - (lengthleft + 1);
				if((x >= 0) && (x <= 6)){
					value = board[x][y];
					while(value == 'y'){
						lengthleft++;
						x = i - (lengthleft + 1);
						if((x < 0) || (x > 6)) break;
						value = board[x][y];
					}
				}
				sumlength = lengthleft + lengthright;
				if((sumlength >= 3) && (amount < 3000)) amount = 2;
				//end of x check
				//start of his xy check
				lengthleft = 0;
				lengthright = 0;
				x = i + (lengthright + 1);
				ty = y + (lengthright + 1);
				if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
					value = board[x][ty];
					while(value == 'y'){
						lengthright++;
						x = i + (lengthright + 1);
						ty = y + (lengthright + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board[x][ty];
					}
				}
				x = i - (lengthleft + 1);
				ty = y - (lengthleft + 1);
				if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
					value = board[x][ty];
					while(value == 'y'){
						lengthleft++;
						x = i - (lengthleft + 1);
						ty = y - (lengthleft + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board[x][ty];
					}
				}
				sumlength = lengthleft + lengthright;
				if((sumlength >= 3) && (amount < 3000)) amount = 2;
				//end of xy check
				//start of his yx check
				lengthleft = 0;
				lengthright = 0;
				x = i + (lengthright + 1);
				ty = y - (lengthright + 1);
				if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
					value = board[x][ty];
					while(value == 'y'){
						lengthright++;
						x = i + (lengthright + 1);
						ty = y - (lengthright + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board[x][ty];
					}
				}
				x = i - (lengthleft + 1);
				ty = y + (lengthleft + 1);
				if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
					value = board[x][ty];
					while(value == 'y'){
						lengthleft++;
						x = i - (lengthleft + 1);
						ty = y + (lengthleft + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board[x][ty];
					}
				}
				sumlength = lengthleft + lengthright;
				if((sumlength >= 3) && (amount < 3000)) amount = 2;
				//end of yx check
				//start of opp x check
				lengthleft = 0;
				lengthright = 0;
				x = i + (lengthright + 1);
				if((x >= 0) && (x <= 6)){
					value = board[x][y];
					while(value == 'r'){
						lengthright++;
						x = i + (lengthright + 1);
						if((x < 0) || (x > 6)) break;
						value = board[x][y];
					}
				}
				x = i - (lengthleft + 1);
				if((x >= 0) && (x <= 6)){
					value = board[x][y];
					while(value == 'r'){
						lengthleft++;
						x = i - (lengthleft + 1);
						if((x < 0) || (x > 6)) break;
						value = board[x][y];
					}
				}
				sumlength = lengthleft + lengthright;
				if((sumlength >= 3) && (amount < 3000)) amount = 1;
				if((sumlength == 2) && (amount < 3000)) amount -= 50;
				//end of x check
				//start of opp xy check
				lengthleft = 0;
				lengthright = 0;
				x = i + (lengthright + 1);
				ty = y + (lengthright + 1);
				if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
					value = board[x][ty];
					while(value == 'r'){
						lengthright++;
						x = i + (lengthright + 1);
						ty = y + (lengthright + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board[x][ty];
					}
				}
				x = i - (lengthleft + 1);
				ty = y - (lengthleft + 1);
				if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
					value = board[x][ty];
					while(value == 'r'){
						lengthleft++;
						x = i - (lengthleft + 1);
						ty = y - (lengthleft + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board[x][ty];
					}
				}
				sumlength = lengthleft + lengthright;
				if((sumlength >= 3) && (amount < 3000)) amount = 1;
				if((sumlength == 2) && (amount < 3000)) amount -= 50;
				//end of xy check
				//start of opp yx check
				lengthleft = 0;
				lengthright = 0;
				x = i + (lengthright + 1);
				ty = y - (lengthright + 1);
				if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
					value = board[x][ty];
					while(value == 'r'){
						lengthright++;
						x = i + (lengthright + 1);
						ty = y - (lengthright + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board[x][ty];
					}
				}
				x = i - (lengthleft + 1);
				ty = y + (lengthleft + 1);
				if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
					value = board[x][ty];
					while(value == 'r'){
						lengthleft++;
						x = i - (lengthleft + 1);
						ty = y + (lengthleft + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board[x][ty];
					}
				}
				sumlength = lengthleft + lengthright;
				if((sumlength >= 3) && (amount < 3000)) amount = 1;
				if((sumlength == 2) && (amount < 3000)) amount -= 50;
				//end of yx check
			}
			//end of checking the capabilities
			//save col value
			if(amount < 1) amount = 1;
			score[i] = amount;
			if(amount > max) max = amount;
			amount = 0;
		}else{
			score[i] = 0;
		}
	}
	//check where to place
	for(int i = 0; i < 7; i++){
		amount = score[i];
		if(amount == max) maxscore++;
	}
	if(maxscore > 1){
		int drawscore[maxscore], drawscoreamount = 0;
		for(int i = 0; i < 7; i++){
			amount = score[i];
			if(amount == max){
				drawscore[drawscoreamount] = i;
				drawscoreamount++;
			}
		}
		srand(time(0));
		int losamount = (rand() % drawscoreamount);
		yv = drawscore[losamount];
	}else{
		for(int i = 0; i < 7; i++){
			amount = score[i];
			if(amount == max) yv = i;
		}
	}
	for(int i = 0; i < 7; i++){
		printf("\nAI: score[%i] == %i",i,score[i]);
	}
	printf("\nPress space to continue");
	int enter;
	do{
		enter = getch();
	}while(!(enter == 32));
	return yv;
};