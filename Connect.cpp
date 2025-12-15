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
	printf("Do you want to play in single player or multiplayer mode?\n[1] Single player\n[2] Multiplayer");
	int answermode;
	do{
		answermode = getch();
	}while((answermode != 49) && (answermode != 50));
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
	}while((answerdif != 49) && (answerdif != 50) && (answerdif != 51) && (answerdif != 52) && (answerdif != 27));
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
			printf("Mode: Multiplayer\n\nDo you confirm the settings?\n[1] Yes\n[2] No, return");
			do{
				answerconf = getch();
			}while((answerconf != 49) && (answerconf != 50));
			system("cls");
			switch(answerconf){
				case 49:
					redturn();
					break;
				case 50:
					difset();
					break;
			}
			break;
		case 1:
			printf("Mode: Single player\nDifficulty: Very Easy\n\nDo you confirm the settings?\n[1] Yes\n[2] No, return");
			do{
				answerconf = getch();
			}while((answerconf != 49) && (answerconf != 50));
			system("cls");
			switch(answerconf){
				case 49:
					redturn();
					break;
				case 50:
					difset();
					break;
			}
			break;
		case 2:
			printf("Mode: Single player\nDifficulty: Easy\n\nDo you confirm the settings?\n[1] Yes\n[2] No, return");
			do{
				answerconf = getch();
			}while((answerconf != 49) && (answerconf != 50));
			system("cls");
			switch(answerconf){
				case 49:
					redturn();
					break;
				case 50:
					difset();
					break;
			}
			break;
		case 3:
			printf("Mode: Single player\nDifficulty: Medium\n\nDo you confirm the settings?\n[1] Yes\n[2] No, return");
			do{
				answerconf = getch();
			}while((answerconf != 49) && (answerconf != 50));
			system("cls");
			switch(answerconf){
				case 49:
					redturn();
					break;
				case 50:
					difset();
					break;
			}
			break;
		case 4:
			printf("Mode: Single player\nDifficulty: Hard\n\nDo you confirm the settings?\n[1] Yes\n[2] No, return");
			do{
				answerconf = getch();
			}while((answerconf != 49) && (answerconf != 50));
			system("cls");
			switch(answerconf){
				case 49:
					redturn();
					break;
				case 50:
					difset();
					break;
			}
			break;
		case 5:
			printf("Mode: Single player\nDifficulty: Impossible\n\nDo you confirm the settings?\n[1] Yes\n[2] No, return");
			do{
				answerconf = getch();
			}while((answerconf != 49) && (answerconf != 50));
			system("cls");
			switch(answerconf){
				case 49:
					redturn();
					break;
				case 50:
					difset();
					break;
			}
			break;
	}
};
void Con::redturn(){
	showboard();
	set(playerchoice(), 'r');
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
	set(tempy, 'y');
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
	printf("Select the column from 1 to 7 where you want to drop your checker");
	int answercol;
	bool napis = false;
	char value;
	do{
		do{
			answercol = getch();
		}while((answercol != 49) && (answercol != 50) && (answercol != 51) && (answercol != 52) && (answercol != 53) && (answercol != 54) && (answercol != 55));
		value = board[answercol - 49][0];
		if(value != 'x' && napis == false){
			printf("\nSelected column is full, please select another");
			napis = true;
		}
	}while(value != 'x');
	return (answercol - 49);
};	
int Con::AIchoice(int dif){
	if(dif > 3) dif = 3; //to delete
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
	srand(time(0));
	int yv, y, amount = 0, score[7], max = 1, maxscore = 0, length, opplength, sopplength;
	char value, firstvalue;
	bool block;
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
				firstvalue = board[i + 1][y];
				length = 0;
				switch(firstvalue){
					case 'r':
						value = firstvalue;
						length++;
						for(int it = 2; it <= 4; it++){
							if((i + it >= 0) && (i + it <= 6)){
								value = board[i + it][y];
								if(value == 'r'){
									length++;
								}else if(value == 'y'){
									block = true;
									break;
								}else if(value == 'x'){
									block = false;
									break;
								}
							}else{
								block = true;
								break;
							}
						}
						switch(block){
							case true:
								if(length == 3){
									amount += 1000;
								}else if(length == 2){
									if((i - 1 >= 0) && (i - 1 <= 6)){
										value = board[i - 1][y];
										if(value == 'r'){
											amount += 1000;
										}else if(value == 'x'){
											amount += 40;
										}
									}
								}else{
									opplength = 1;
									sopplength = 1;
									if((i - 1 >= 0) && (i - 1 <= 6)){
										value = board[i - 1][y];
										if(value == 'x'){
											opplength++;
											sopplength++;
											if((i - 2 >= 0) && (i - 2 <= 6)){
												value = board[i - 2][y];
												if(value == 'x'){
													opplength++;
													sopplength++;
												}else if(value == 'r'){
													opplength++;
												}
											}
										}else if(value == 'r'){
											opplength++;
											if((i - 2 >= 0) && (i - 2 <= 6)){
												value = board[i - 2][y];
												if(value == 'r'){
													opplength++;
												}
											}
										}
									}
									if(opplength >= 3){
										amount += (20 * (opplength - sopplength));
									}else{
										amount += 10;
									}
								}
								break;
							case false:
								if(length == 3){
									amount += 2000;
								}else if(length == 2){
									amount += 1000;
								}else{
									opplength = 1;
									sopplength = 1;
									if((i - 1 >= 0) && (i - 1 <= 6)){
										value = board[i - 1][y];
										if(value == 'x'){
											opplength++;
											sopplength++;
											if((i - 2 >= 0) && (i - 2 <= 6)){
												value = board[i - 2][y];
												if(value == 'x'){
													opplength++;
													sopplength++;
												}else if(value == 'r'){
													opplength++;
												}
											}
										}else if(value == 'r'){
											opplength++;
											if((i - 2 >= 0) && (i - 2 <= 6)){
												value = board[i - 2][y];
												if(value == 'r'){
													opplength++;
												}
											}
										}
									}
									if(opplength >= 3){
										amount += (20 * (opplength - sopplength));
									}else{
										amount += 10;
									}
								}
								break;
						}
						break;
					case 'y':
						value = firstvalue;
						length++;
						for(int it = 2; it <= 4; it++){
							if((i + it >= 0) && (i + it <= 6)){
								value = board[i + it][y];
								if(value == 'y'){
									length++;
								}else if(value == 'r'){
									block = true;
								}else if(value == 'x'){
									block = false;
								}
							}else{
								block = true;
							}
						}
						switch(block){
							case true:
								if(length == 3){
									amount += 5000;
								}else if(length == 2){
									if((i - 1 >= 0) && (i - 1 <= 6)){
										value = board[i - 1][y];
										if(value == 'y'){
											amount += 5000;
										}else if(value == 'x'){
											amount += 30;
										}
									}
								}else{
									amount += 10;
								}
								break;
							case false:
								if(length == 3){
										amount += 5000;
								}else if(length == 2){
									amount += 200;
								}else{
									amount += 15;
								}
								break;
						}
						break;
				}
			}
			if((i - 1 >= 0) && (i - 1 <= 6)){
				firstvalue = board[i - 1][y];
				length = 0;
				switch(firstvalue){
					case 'r':
						value = firstvalue;
						length++;
						for(int it = 2; it <= 4; it++){
							if((i - it >= 0) && (i - it <= 6)){
								value = board[i - it][y];
								if(value == 'r'){
									length++;
								}else if(value == 'y'){
									block = true;
									break;
								}else if(value == 'x'){
									block = false;
									break;
								}
							}else{
								block = true;
								break;
							}
						}
						switch(block){
							case true:
								if(length == 3){
									amount += 1000;
								}else if(length == 2){
									if((i + 1 >= 0) && (i + 1 <= 6)){
										value = board[i + 1][y];
										if(value == 'r'){
											amount += 1000;
										}else if(value == 'x'){
											amount += 40;
										}
									}
								}else{
									opplength = 1;
									sopplength = 1;
									if((i + 1 >= 0) && (i + 1 <= 6)){
										value = board[i + 1][y];
										if(value == 'x'){
											opplength++;
											sopplength++;
											if((i + 2 >= 0) && (i + 2 <= 6)){
												value = board[i + 2][y];
												if(value == 'x'){
													opplength++;
													sopplength++;
												}else if(value == 'r'){
													opplength++;
												}
											}
										}else if(value == 'r'){
											opplength++;
											if((i + 2 >= 0) && (i + 2 <= 6)){
												value = board[i + 2][y];
												if(value == 'r'){
													opplength++;
												}
											}
										}
									}
									if(opplength >= 3){
										amount += (20 * (opplength - sopplength));
									}else{
										amount += 10;
									}
								}
								break;
							case false:
								if(length == 3){
									amount += 2000;
								}else if(length == 2){
									amount += 1000;
								}else{
									opplength = 1;
									sopplength = 1;
									if((i + 1 >= 0) && (i + 1 <= 6)){
										value = board[i + 1][y];
										if(value == 'x'){
											opplength++;
											sopplength++;
											if((i + 2 >= 0) && (i + 2 <= 6)){
												value = board[i + 2][y];
												if(value == 'x'){
													opplength++;
													sopplength++;
												}else if(value == 'r'){
													opplength++;
												}
											}
										}else if(value == 'r'){
											opplength++;
											if((i + 2 >= 0) && (i + 2 <= 6)){
												value = board[i + 2][y];
												if(value == 'r'){
													opplength++;
												}
											}
										}
									}
									if(opplength >= 3){
										amount += (20 * (opplength - sopplength));
									}else{
										amount += 10;
									}
								}
								break;
						}
						break;
					case 'y':
						value = firstvalue;
						length++;
						for(int it = 2; it <= 4; it++){
							if((i - it >= 0) && (i - it <= 6)){
								value = board[i - it][y];
								if(value == 'y'){
									length++;
								}else if(value == 'r'){
									block = true;
								}else if(value == 'x'){
									block = false;
								}
							}else{
								block = true;
							}
						}
						switch(block){
							case true:
								if(length == 3){
									amount += 5000;
								}else if(length == 2){
									if((i + 1 >= 0) && (i + 1 <= 6)){
										value = board[i + 1][y];
										if(value == 'y'){
											amount += 5000;
										}else if(value == 'x'){
											amount += 30;
										}
									}
								}else{
									amount += 10;
								}
								break;
							case false:
								if(length == 3){
										amount += 5000;
								}else if(length == 2){
									amount += 200;
								}else{
									amount += 15;
								}
								break;
						}
						break;
				}
			}
			if((y + 1 >= 0) && (y + 1 <= 5)){
				firstvalue = board[i][y + 1];
				length = 0;
				switch(firstvalue){
					case 'r':
						value = firstvalue;
						length++;
						for(int it = 2; it <= 4; it++){
							if((y + it >= 0) && (y + it <= 6)){
								value = board[i][y + it];
								if(value == 'r'){
									length++;
								}else{
									break;
								}
							}
						}
						if(length == 3){
							amount += 1000;
						}else if(length == 2){
							amount += 40;
						}else{
							amount += 10;
						}
						break;
					case 'y':
						value = firstvalue;
						length++;
						for(int it = 2; it <= 4; it++){
							if((y + it >= 0) && (y + it <= 6)){
								value = board[i][y + it];
								if(value == 'y'){
									length++;
								}else{
									break;
								}
							}
						}
						if(length == 3){
							amount += 5000;
						}else if(length == 2){
							amount += 30;
						}else{
							amount += 15;
						}
						break;
				}
			}
			if((i + 1 >= 0) && (i + 1 <= 6) && (y + 1 >= 0) && (y + 1 <= 5)){
				firstvalue = board[i + 1][y + 1];
				length = 0;
				switch(firstvalue){
					case 'r':
						value = firstvalue;
						length++;
						for(int it = 2; it <= 4; it++){
							if((i + 1 >= 0) && (i + 1 <= 6) && (y + 1 >= 0) && (y + 1 <= 5)){
								value = board[i + it][y + it];
								if(value == 'r'){
									length++;
								}else if(value == 'y'){
									block = true;
									break;
								}else if(value == 'x'){
									block = false;
									break;
								}
							}else{
								block = true;
								break;
							}
						}
						switch(block){
							case true:
								if(length == 3){
									amount += 1000;
								}else if(length == 2){
									if((i - 1 >= 0) && (i - 1 <= 6) && (y - 1 >= 0) && (y - 1 <= 5)){
										value = board[i - 1][y - 1];
										if(value == 'r'){
											amount += 1000;
										}else if(value == 'x'){
											amount += 40;
										}
									}
								}else{
									opplength = 1;
									sopplength = 1;
									if((i - 1 >= 0) && (i - 1 <= 6) && (y - 1 >= 0) && (y - 1 <= 5)){
										value = board[i - 1][y - 1];
										if(value == 'x'){
											opplength++;
											sopplength++;
											if((i - 2 >= 0) && (i - 2 <= 6) && (y - 2 >= 0) && (y - 2 <= 5)){
												value = board[i - 2][y - 2];
												if(value == 'x'){
													opplength++;
													sopplength++;
												}else if(value == 'r'){
													opplength++;
												}
											}
										}else if(value == 'r'){
											opplength++;
											if((i - 2 >= 0) && (i - 2 <= 6) && (y - 2 >= 0) && (y - 2 <= 5)){
												value = board[i - 2][y - 2];
												if(value == 'r'){
													opplength++;
												}
											}
										}
									}
									if(opplength >= 3){
										amount += (20 * (opplength - sopplength));
									}else{
										amount += 10;
									}
								}
								break;
							case false:
								if(length == 3){
									amount += 2000;
								}else if(length == 2){
									amount += 1000;
								}else{
									opplength = 1;
									sopplength = 1;
									if((i - 1 >= 0) && (i - 1 <= 6) && (y - 1 >= 0) && (y - 1 <= 5)){
										value = board[i - 1][y - 1];
										if(value == 'x'){
											opplength++;
											sopplength++;
											if((i - 2 >= 0) && (i - 2 <= 6) && (y - 2 >= 0) && (y - 2 <= 5)){
												value = board[i - 2][y - 2];
												if(value == 'x'){
													opplength++;
													sopplength++;
												}else if(value == 'r'){
													opplength++;
												}
											}
										}else if(value == 'r'){
											opplength++;
											if((i - 2 >= 0) && (i - 2 <= 6) && (y - 2 >= 0) && (y - 2 <= 5)){
												value = board[i - 2][y - 2];
												if(value == 'r'){
													opplength++;
												}
											}
										}
									}
									if(opplength >= 3){
										amount += (20 * (opplength - sopplength));
									}else{
										amount += 10;
									}
								}
								break;
						}
						break;
					case 'y':
						value = firstvalue;
						length++;
						for(int it = 2; it <= 4; it++){
							if((i + it >= 0) && (i + it <= 6) && (y + it >= 0) && (y + it <= 5)){
								value = board[i + it][y + it];
								if(value == 'y'){
									length++;
								}else if(value == 'r'){
									block = true;
								}else if(value == 'x'){
									block = false;
								}
							}else{
								block = true;
							}
						}
						switch(block){
							case true:
								if(length == 3){
									amount += 5000;
								}else if(length == 2){
									if((i - 1 >= 0) && (i - 1 <= 6) && (y - 1 >= 0) && (y - 1 <= 5)){
										value = board[i - 1][y - 1];
										if(value == 'y'){
											amount += 5000;
										}else if(value == 'x'){
											amount += 30;
										}
									}
								}else{
									amount += 10;
								}
								break;
							case false:
								if(length == 3){
										amount += 5000;
								}else if(length == 2){
									amount += 200;
								}else{
									amount += 15;
								}
								break;
						}
						break;
				}
			}
			if((i - 1 >= 0) && (i - 1 <= 6) && (y - 1 >= 0) && (y - 1 <= 5)){
				firstvalue = board[i - 1][y - 1];
				length = 0;
				switch(firstvalue){
					case 'r':
						value = firstvalue;
						length++;
						for(int it = 2; it <= 4; it++){
							if((i - 1 >= 0) && (i - 1 <= 6) && (y - 1 >= 0) && (y - 1 <= 5)){
								value = board[i - it][y - it];
								if(value == 'r'){
									length++;
								}else if(value == 'y'){
									block = true;
									break;
								}else if(value == 'x'){
									block = false;
									break;
								}
							}else{
								block = true;
								break;
							}
						}
						switch(block){
							case true:
								if(length == 3){
									amount += 1000;
								}else if(length == 2){
									if((i + 1 >= 0) && (i + 1 <= 6) && (y + 1 >= 0) && (y + 1 <= 5)){
										value = board[i + 1][y + 1];
										if(value == 'r'){
											amount += 1000;
										}else if(value == 'x'){
											amount += 40;
										}
									}
								}else{
									opplength = 1;
									sopplength = 1;
									if((i + 1 >= 0) && (i + 1 <= 6) && (y + 1 >= 0) && (y + 1 <= 5)){
										value = board[i + 1][y + 1];
										if(value == 'x'){
											opplength++;
											sopplength++;
											if((i + 2 >= 0) && (i + 2 <= 6) && (y + 2 >= 0) && (y + 2 <= 5)){
												value = board[i + 2][y + 2];
												if(value == 'x'){
													opplength++;
													sopplength++;
												}else if(value == 'r'){
													opplength++;
												}
											}
										}else if(value == 'r'){
											opplength++;
											if((i + 2 >= 0) && (i + 2 <= 6) && (y + 2 >= 0) && (y + 2 <= 5)){
												value = board[i + 2][y + 2];
												if(value == 'r'){
													opplength++;
												}
											}
										}
									}
									if(opplength >= 3){
										amount += (20 * (opplength - sopplength));
									}else{
										amount += 10;
									}
								}
								break;
							case false:
								if(length == 3){
									amount += 2000;
								}else if(length == 2){
									amount += 1000;
								}else{
									opplength = 1;
									sopplength = 1;
									if((i + 1 >= 0) && (i + 1 <= 6) && (y + 1 >= 0) && (y + 1 <= 5)){
										value = board[i + 1][y + 1];
										if(value == 'x'){
											opplength++;
											sopplength++;
											if((i + 2 >= 0) && (i + 2 <= 6) && (y + 2 >= 0) && (y + 2 <= 5)){
												value = board[i + 2][y + 2];
												if(value == 'x'){
													opplength++;
													sopplength++;
												}else if(value == 'r'){
													opplength++;
												}
											}
										}else if(value == 'r'){
											opplength++;
											if((i + 2 >= 0) && (i + 2 <= 6) && (y + 2 >= 0) && (y + 2 <= 5)){
												value = board[i + 2][y + 2];
												if(value == 'r'){
													opplength++;
												}
											}
										}
									}
									if(opplength >= 3){
										amount += (20 * (opplength - sopplength));
									}else{
										amount += 10;
									}
								}
								break;
						}
						break;
					case 'y':
						value = firstvalue;
						length++;
						for(int it = 2; it <= 4; it++){
							if((i - it >= 0) && (i - it <= 6) && (y - it >= 0) && (y - it <= 5)){
								value = board[i - it][y - it];
								if(value == 'y'){
									length++;
								}else if(value == 'r'){
									block = true;
								}else if(value == 'x'){
									block = false;
								}
							}else{
								block = true;
							}
						}
						switch(block){
							case true:
								if(length == 3){
									amount += 5000;
								}else if(length == 2){
									if((i + 1 >= 0) && (i + 1 <= 6) && (y + 1 >= 0) && (y + 1 <= 5)){
										value = board[i + 1][y + 1];
										if(value == 'y'){
											amount += 5000;
										}else if(value == 'x'){
											amount += 30;
										}
									}
								}else{
									amount += 10;
								}
								break;
							case false:
								if(length == 3){
										amount += 5000;
								}else if(length == 2){
									amount += 200;
								}else{
									amount += 15;
								}
								break;
						}
						break;
				}
			}
			if((i + 1 >= 0) && (i + 1 <= 6) && (y - 1 >= 0) && (y - 1 <= 5)){
				firstvalue = board[i + 1][y - 1];
				length = 0;
				switch(firstvalue){
					case 'r':
						value = firstvalue;
						length++;
						for(int it = 2; it <= 4; it++){
							if((i + 1 >= 0) && (i + 1 <= 6) && (y - 1 >= 0) && (y - 1 <= 5)){
								value = board[i + it][y - it];
								if(value == 'r'){
									length++;
								}else if(value == 'y'){
									block = true;
									break;
								}else if(value == 'x'){
									block = false;
									break;
								}
							}else{
								block = true;
								break;
							}
						}
						switch(block){
							case true:
								if(length == 3){
									amount += 1000;
								}else if(length == 2){
									if((i - 1 >= 0) && (i - 1 <= 6) && (y + 1 >= 0) && (y + 1 <= 5)){
										value = board[i - 1][y + 1];
										if(value == 'r'){
											amount += 1000;
										}else if(value == 'x'){
											amount += 40;
										}
									}
								}else{
									opplength = 1;
									sopplength = 1;
									if((i - 1 >= 0) && (i - 1 <= 6) && (y + 1 >= 0) && (y + 1 <= 5)){
										value = board[i - 1][y + 1];
										if(value == 'x'){
											opplength++;
											sopplength++;
											if((i - 2 >= 0) && (i - 2 <= 6) && (y + 2 >= 0) && (y + 2 <= 5)){
												value = board[i - 2][y + 2];
												if(value == 'x'){
													opplength++;
													sopplength++;
												}else if(value == 'r'){
													opplength++;
												}
											}
										}else if(value == 'r'){
											opplength++;
											if((i - 2 >= 0) && (i - 2 <= 6) && (y + 2 >= 0) && (y + 2 <= 5)){
												value = board[i - 2][y + 2];
												if(value == 'r'){
													opplength++;
												}
											}
										}
									}
									if(opplength >= 3){
										amount += (20 * (opplength - sopplength));
									}else{
										amount += 10;
									}
								}
								break;
							case false:
								if(length == 3){
									amount += 2000;
								}else if(length == 2){
									amount += 1000;
								}else{
									opplength = 1;
									sopplength = 1;
									if((i - 1 >= 0) && (i - 1 <= 6) && (y + 1 >= 0) && (y + 1 <= 5)){
										value = board[i - 1][y + 1];
										if(value == 'x'){
											opplength++;
											sopplength++;
											if((i - 2 >= 0) && (i - 2 <= 6) && (y + 2 >= 0) && (y + 2 <= 5)){
												value = board[i - 2][y + 2];
												if(value == 'x'){
													opplength++;
													sopplength++;
												}else if(value == 'r'){
													opplength++;
												}
											}
										}else if(value == 'r'){
											opplength++;
											if((i - 2 >= 0) && (i - 2 <= 6) && (y + 2 >= 0) && (y + 2 <= 5)){
												value = board[i - 2][y + 2];
												if(value == 'r'){
													opplength++;
												}
											}
										}
									}
									if(opplength >= 3){
										amount += (20 * (opplength - sopplength));
									}else{
										amount += 10;
									}
								}
								break;
						}
						break;
					case 'y':
						value = firstvalue;
						length++;
						for(int it = 2; it <= 4; it++){
							if((i + it >= 0) && (i + it <= 6) && (y - it >= 0) && (y - it <= 5)){
								value = board[i + it][y - it];
								if(value == 'y'){
									length++;
								}else if(value == 'r'){
									block = true;
								}else if(value == 'x'){
									block = false;
								}
							}else{
								block = true;
							}
						}
						switch(block){
							case true:
								if(length == 3){
									amount += 5000;
								}else if(length == 2){
									if((i - 1 >= 0) && (i - 1 <= 6) && (y + 1 >= 0) && (y + 1 <= 5)){
										value = board[i - 1][y + 1];
										if(value == 'y'){
											amount += 5000;
										}else if(value == 'x'){
											amount += 30;
										}
									}
								}else{
									amount += 10;
								}
								break;
							case false:
								if(length == 3){
										amount += 5000;
								}else if(length == 2){
									amount += 200;
								}else{
									amount += 15;
								}
								break;
						}
						break;
				}
			}
			if((i - 1 >= 0) && (i - 1 <= 6) && (y + 1 >= 0) && (y + 1 <= 5)){
				firstvalue = board[i - 1][y + 1];
				length = 0;
				switch(firstvalue){
					case 'r':
						value = firstvalue;
						length++;
						for(int it = 2; it <= 4; it++){
							if((i - 1 >= 0) && (i - 1 <= 6) && (y + 1 >= 0) && (y + 1 <= 5)){
								value = board[i - it][y + it];
								if(value == 'r'){
									length++;
								}else if(value == 'y'){
									block = true;
									break;
								}else if(value == 'x'){
									block = false;
									break;
								}
							}else{
								block = true;
								break;
							}
						}
						switch(block){
							case true:
								if(length == 3){
									amount += 1000;
								}else if(length == 2){
									if((i + 1 >= 0) && (i + 1 <= 6) && (y - 1 >= 0) && (y - 1 <= 5)){
										value = board[i + 1][y - 1];
										if(value == 'r'){
											amount += 1000;
										}else if(value == 'x'){
											amount += 40;
										}
									}
								}else{
									opplength = 1;
									sopplength = 1;
									if((i + 1 >= 0) && (i + 1 <= 6) && (y - 1 >= 0) && (y - 1 <= 5)){
										value = board[i + 1][y - 1];
										if(value == 'x'){
											opplength++;
											sopplength++;
											if((i + 2 >= 0) && (i + 2 <= 6) && (y - 2 >= 0) && (y - 2 <= 5)){
												value = board[i + 2][y - 2];
												if(value == 'x'){
													opplength++;
													sopplength++;
												}else if(value == 'r'){
													opplength++;
												}
											}
										}else if(value == 'r'){
											opplength++;
											if((i + 2 >= 0) && (i + 2 <= 6) && (y - 2 >= 0) && (y - 2 <= 5)){
												value = board[i + 2][y - 2];
												if(value == 'r'){
													opplength++;
												}
											}
										}
									}
									if(opplength >= 3){
										amount += (20 * (opplength - sopplength));
									}else{
										amount += 10;
									}
								}
								break;
							case false:
								if(length == 3){
									amount += 2000;
								}else if(length == 2){
									amount += 1000;
								}else{
									opplength = 1;
									sopplength = 1;
									if((i + 1 >= 0) && (i + 1 <= 6) && (y - 1 >= 0) && (y - 1 <= 5)){
										value = board[i + 1][y - 1];
										if(value == 'x'){
											opplength++;
											sopplength++;
											if((i + 2 >= 0) && (i + 2 <= 6) && (y - 2 >= 0) && (y - 2 <= 5)){
												value = board[i + 2][y - 2];
												if(value == 'x'){
													opplength++;
													sopplength++;
												}else if(value == 'r'){
													opplength++;
												}
											}
										}else if(value == 'r'){
											opplength++;
											if((i + 2 >= 0) && (i + 2 <= 6) && (y - 2 >= 0) && (y - 2 <= 5)){
												value = board[i + 2][y - 2];
												if(value == 'r'){
													opplength++;
												}
											}
										}
									}
									if(opplength >= 3){
										amount += (20 * (opplength - sopplength));
									}else{
										amount += 10;
									}
								}
								break;
						}
						break;
					case 'y':
						value = firstvalue;
						length++;
						for(int it = 2; it <= 4; it++){
							if((i - it >= 0) && (i - it <= 6) && (y + it >= 0) && (y + it <= 5)){
								value = board[i - it][y + it];
								if(value == 'y'){
									length++;
								}else if(value == 'r'){
									block = true;
								}else if(value == 'x'){
									block = false;
								}
							}else{
								block = true;
							}
						}
						switch(block){
							case true:
								if(length == 3){
									amount += 5000;
								}else if(length == 2){
									if((i + 1 >= 0) && (i + 1 <= 6) && (y - 1 >= 0) && (y - 1 <= 5)){
										value = board[i + 1][y - 1];
										if(value == 'y'){
											amount += 5000;
										}else if(value == 'x'){
											amount += 30;
										}
									}
								}else{
									amount += 10;
								}
								break;
							case false:
								if(length == 3){
										amount += 5000;
								}else if(length == 2){
									amount += 200;
								}else{
									amount += 15;
								}
								break;
						}
						break;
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
	for(int i = 0; i < 7; i++){
		printf("\nAI: score[%i] == %i",i,score[i]);
	}
	printf("\nPress space to continue",yv,max);
	int enter;
	do{
		enter = getch();
	}while(!(enter == 32));
	return yv;
};
int Con::hard(){
	return 0;
};
int Con::impossible(){
	return 0;
};