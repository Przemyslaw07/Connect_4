#include "player.hpp"

namespace c4game{
	std::unique_ptr<BasePlayer> BasePlayer::createPlayer(DifficultyLevel difficultyLevel){
		switch (difficultyLevel)
		{
			case DifficultyLevel::player:
				return std::make_unique<Player>();
			case DifficultyLevel::veryeasy:
				return std::make_unique<VeryEasyBot>();
			case DifficultyLevel::easy:
				return std::make_unique<EasyBot>();
			case DifficultyLevel::medium:
				return std::make_unique<MediumBot>();
			case DifficultyLevel::hard:
				return std::make_unique<HardBot>();
			default:
				return nullptr;
		}
	}
	bool inputCondition(Keys key, const Board& board){
		return (board.getChecker(static_cast<int>(key) - 49, 0) == Checkers::none);
	}
	//player
	int Player::chooseCol(Board& board){
		std::string message = "Select column from 1 to 7 where you want to drop your checker";
		std::string errorMessage = "Selected column is full, please select another";
		std::vector<KeysOption> option;
		option.push_back(KeysOption{std::vector<Keys>{key_1, key_2, key_3, key_4, key_5, key_6, key_7}, std::string("Select column")});
		option.push_back(KeysOption{std::vector<Keys>{key_Esc}, std::string("Exit game")});

		Keys selectedKey;/*
		Checkers checker;
		int column;
		bool isMessage = false;

		do{
			selectedKey = InputController::getKeyOption(option, &message, false);
			if(selectedKey == key_Esc) return 8;
			column = static_cast<int>(selectedKey) - 49;
			checker = board.getChecker(column, 0);
			if(checker != Checkers::none && !isMessage){
				std::cout << "Selected column is full, please select another" <<std::endl;
				isMessage = true;
			}
		}while(checker != Checkers::none);*/

		selectedKey = InputController::getKeyOptionWithCondition(option, &message, false, &errorMessage, inputCondition, board);

		return static_cast<int>(selectedKey) - 49;
	}
	std::string Player::getDifficultyName(){
		return std::string{"Player"};
	}
	//very easy
	int VeryEasyBot::chooseCol(Board& board){
		srand(time(0));
		int yv, y, amount = 0, score[7], max = 1, maxscore = 0;
		char value;
		for(int i = 0; i < 7; i++){
			y = 0;
			while((board.getChecker(i, y) == Checkers::none) && (y <= 5)){
				y++;
			};
			if(y != 0){
				y--;
				if((i + 1 >= 0) && (i + 1 <= 6)){
					value = board.getChecker(i + 1, y);
					if((value == Checkers::Player1Checker) || (value == Checkers::Player2Checker)) amount++;
				}
				if((i - 1 >= 0) && (i - 1 <= 6)){
					value = board.getChecker(i - 1, y);
					if((value == Checkers::Player1Checker) || (value == Checkers::Player2Checker)) amount++;
				}
				if((y + 1 >= 0) && (y + 1 <= 5)){
					value = board.getChecker(i, y + 1);
					if((value == Checkers::Player1Checker) || (value == Checkers::Player2Checker)) amount++;
				}
				if((i + 1 >= 0) && (i + 1 <= 6) && (y + 1 >= 0) && (y + 1 <= 5)){
					value = board.getChecker(i + 1, y + 1);
					if((value == Checkers::Player1Checker) || (value == Checkers::Player2Checker)) amount++;
				}
				if((i - 1 >= 0) && (i - 1 <= 6) && (y - 1 >= 0) && (y - 1 <= 5)){
					value = board.getChecker(i - 1, y - 1);
					if((value == Checkers::Player1Checker) || (value == Checkers::Player2Checker)) amount++;
				}
				if((i + 1 >= 0) && (i + 1 <= 6) && (y - 1 >= 0) && (y - 1 <= 5)){
					value = board.getChecker(i + 1, y - 1);
					if((value == Checkers::Player1Checker) || (value == Checkers::Player2Checker)) amount++;
				}
				if((i - 1 >= 0) && (i - 1 <= 6) && (y + 1 >= 0) && (y + 1 <= 5)){
					value = board.getChecker(i - 1, y + 1);
					if((value == Checkers::Player1Checker) || (value == Checkers::Player2Checker)) amount++;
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
			int drawscoreamount = 0;
			std::vector<int> drawscore;
			drawscore.resize(maxscore);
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
	}
	std::string VeryEasyBot::getDifficultyName(){
		return std::string{"Very Easy"};
	}
	//easy
	int EasyBot::chooseCol(Board& board){
		srand(time(0));
		int yv, y, amount = 0, score[7], max = 1, maxscore = 0;
		char value, firstvalue;
		for(int i = 0; i < 7; i++){
			y = 0;
			while((board.getChecker(i, y) == Checkers::none) && (y <= 5)){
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
					value = board.getChecker(i + 1, y);
					if((value == Checkers::Player1Checker) || (value == Checkers::Player2Checker)){
						amount += 10;
						firstvalue = value;
						if((i + 2 >= 0) && (i + 2 <= 6)){
							value = board.getChecker(i + 2, y);
							if(value == firstvalue){
								amount += 20;
								if((i + 3 >= 0) && (i + 3 <= 6)){
									value = board.getChecker(i + 3, y);
									if(value == firstvalue) amount += 40;
								}
							} 
						}	
					}
				}
				if((i - 1 >= 0) && (i - 1 <= 6)){
					value = board.getChecker(i - 1, y);
					if((value == Checkers::Player1Checker) || (value == Checkers::Player2Checker)){
						amount += 10;
						firstvalue = value;
						if((i - 2 >= 0) && (i - 2 <= 6)){
							value = board.getChecker(i - 2, y);
							if(value == firstvalue){
								amount += 20;
								if((i - 3 >= 0) && (i - 3 <= 6)){
									value = board.getChecker(i - 3, y);
									if(value == firstvalue) amount += 40;
								}
							} 
						}	
					}
				}
				if((y + 1 >= 0) && (y + 1 <= 5)){
					value = board.getChecker(i, y + 1);
					if((value == Checkers::Player1Checker) || (value == Checkers::Player2Checker)){
						amount += 10;
						firstvalue = value;
						if((y + 2 >= 0) && (y + 2 <= 5)){
							value = board.getChecker(i, y + 2);
							if(value == firstvalue){
								amount += 20;
								if((y + 3 >= 0) && (y + 3 <= 5)){
									value = board.getChecker(i, y + 3);
									if(value == firstvalue) amount += 40;
								}
							} 
						}	
					}
				}
				if((i + 1 >= 0) && (i + 1 <= 6) && (y + 1 >= 0) && (y + 1 <= 5)){
					value = board.getChecker(i + 1, y + 1);
					if((value == Checkers::Player1Checker) || (value == Checkers::Player2Checker)){
						amount += 10;
						firstvalue = value;
						if((i + 2 >= 0) && (i + 2 <= 6) && (y + 2 >= 0) && (y + 2 <= 5)){
							value = board.getChecker(i + 2, y + 2);
							if(value == firstvalue){
								amount += 20;
								if((i + 3 >= 0) && (i + 3 <= 6) && (y + 3 >= 0) && (y + 3 <= 5)){
									value = board.getChecker(i + 3, y + 3);
									if(value == firstvalue) amount += 40;
								}
							} 
						}	
					}
				}
				if((i - 1 >= 0) && (i - 1 <= 6) && (y - 1 >= 0) && (y - 1 <= 5)){
					value = board.getChecker(i - 1, y - 1);
					if((value == Checkers::Player1Checker) || (value == Checkers::Player2Checker)){
						amount += 10;
						firstvalue = value;
						if((i - 2 >= 0) && (i - 2 <= 6) && (y - 2 >= 0) && (y - 2 <= 5)){
							value = board.getChecker(i - 2, y - 2);
							if(value == firstvalue){
								amount += 20;
								if((i - 3 >= 0) && (i - 3 <= 6) && (y - 3 >= 0) && (y - 3 <= 5)){
									value = board.getChecker(i - 3, y - 3);
									if(value == firstvalue) amount += 40;
								}
							} 
						}	
					}
				}
				if((i + 1 >= 0) && (i + 1 <= 6) && (y - 1 >= 0) && (y - 1 <= 5)){
					value = board.getChecker(i + 1, y - 1);
					if((value == Checkers::Player1Checker) || (value == Checkers::Player2Checker)){
						amount += 10;
						firstvalue = value;
						if((i + 2 >= 0) && (i + 2 <= 6) && (y - 2 >= 0) && (y - 2 <= 5)){
							value = board.getChecker(i + 2, y - 2);
							if(value == firstvalue){
								amount += 20;
								if((i + 3 >= 0) && (i + 3 <= 6) && (y - 3 >= 0) && (y - 3 <= 5)){
									value = board.getChecker(i + 3, y - 3);
									if(value == firstvalue) amount += 40;
								}
							} 
						}	
					}
				}
				if((i - 1 >= 0) && (i - 1 <= 6) && (y + 1 >= 0) && (y + 1 <= 5)){
					value = board.getChecker(i - 1, y + 1);
					if((value == Checkers::Player1Checker) || (value == Checkers::Player2Checker)){
						amount += 10;
						firstvalue = value;
						if((i - 2 >= 0) && (i - 2 <= 6) && (y + 2 >= 0) && (y + 2 <= 5)){
							value = board.getChecker(i - 2, y + 2);
							if(value == firstvalue){
								amount += 20;
								if((i - 3 >= 0) && (i - 3 <= 6) && (y + 3 >= 0) && (y + 3 <= 5)){
									value = board.getChecker(i - 3, y + 3);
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
			int drawscoreamount = 0;
			std::vector<int> drawscore;
			drawscore.resize(maxscore);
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
	}
	std::string EasyBot::getDifficultyName(){
		return std::string{"Easy"};
	}
	//medium
	int MediumBot::chooseCol(Board& board){
		int yv, y, ty, x, amount = 0, score[7], max = 1, maxscore = 0; 
		int lengthleft, lengthright, sumlength;
		char value;
		bool blockright, blockleft;
		for(int i = 0; i < 7; i++){
			y = 0;
			while((board.getChecker(i, y) == Checkers::none) && (y <= 5)){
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
					value = board.getChecker(x, y);
					while(value == Checkers::Player1Checker){
						lengthright++;
						x = i + (lengthright + 1);
						if((x < 0) || (x > 6)) break;
						value = board.getChecker(x, y);
					}
					if((value == Checkers::Player2Checker) || (x < 0) || (x > 6)) blockright = true;
				}
				x = i - (lengthleft + 1);
				if((x >= 0) && (x <= 6)){
					blockleft = false;
					value = board.getChecker(x, y);
					while(value == Checkers::Player1Checker){
						lengthleft++;
						x = i - (lengthleft + 1);
						if((x < 0) || (x > 6)) break;
						value = board.getChecker(x, y);
					}
					if((value == Checkers::Player2Checker) || (x < 0) || (x > 6)) blockleft = true;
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
					value = board.getChecker(x, y);
					while(value == Checkers::Player2Checker){
						lengthright++;
						x = i + (lengthright + 1);
						if((x < 0) || (x > 6)) break;
						value = board.getChecker(x, y);
					}
					if((value == Checkers::Player1Checker) || (x < 0) || (x > 6)) blockright = true;
				}
				x = i - (lengthleft + 1);
				if((x >= 0) && (x <= 6)){
					blockleft = false;
					value = board.getChecker(x, y);
					while(value == Checkers::Player2Checker){
						lengthleft++;
						x = i - (lengthleft + 1);
						if((x < 0) || (x > 6)) break;
						value = board.getChecker(x, y);
					}
					if((value == Checkers::Player1Checker) || (x < 0) || (x > 6)) blockleft = true;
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
					value = board.getChecker(i, ty);
					while(value == Checkers::Player1Checker){
						lengthright++;
						ty = y + (lengthright + 1);
						if((ty < 0) || (ty > 5)) break;
						value = board.getChecker(i, ty);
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
					value = board.getChecker(i, ty);
					while(value == Checkers::Player2Checker){
						lengthright++;
						ty = y + (lengthright + 1);
						if((ty < 0) || (ty > 5)) break;
						value = board.getChecker(i, ty);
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
					value = board.getChecker(x, ty);
					while(value == Checkers::Player1Checker){
						lengthright++;
						x = i + (lengthright + 1);
						ty = y + (lengthright + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board.getChecker(x, ty);
					}
					if((value == Checkers::Player2Checker) || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockright = true;
				}
				x = i - (lengthleft + 1);
				ty = y - (lengthleft + 1);
				if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
					blockleft = false;
					value = board.getChecker(x, ty);
					while(value == Checkers::Player1Checker){
						lengthleft++;
						x = i - (lengthleft + 1);
						ty = y - (lengthleft + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board.getChecker(x, ty);
					}
					if((value == Checkers::Player2Checker) || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockleft = true;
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
					value = board.getChecker(x, ty);
					while(value == Checkers::Player2Checker){
						lengthright++;
						x = i + (lengthright + 1);
						ty = y + (lengthright + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board.getChecker(x, ty);
					}
					if((value == Checkers::Player1Checker) || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockright = true;
				}
				x = i - (lengthleft + 1);
				ty = y - (lengthleft + 1);
				if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
					blockleft = false;
					value = board.getChecker(x, ty);
					while(value == Checkers::Player2Checker){
						lengthleft++;
						x = i - (lengthleft + 1);
						ty = y - (lengthleft + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board.getChecker(x, ty);
					}
					if((value == Checkers::Player1Checker) || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockleft = true;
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
					value = board.getChecker(x, ty);
					while(value == Checkers::Player1Checker){
						lengthright++;
						x = i + (lengthright + 1);
						ty = y - (lengthright + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board.getChecker(x, ty);
					}
					if((value == Checkers::Player2Checker) || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockright = true;
				}
				x = i - (lengthleft + 1);
				ty = y + (lengthleft + 1);
				if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
					blockleft = false;
					value = board.getChecker(x, ty);
					while(value == Checkers::Player1Checker){
						lengthleft++;
						x = i - (lengthleft + 1);
						ty = y + (lengthleft + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board.getChecker(x, ty);
					}
					if((value == Checkers::Player2Checker) || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockleft = true;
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
					value = board.getChecker(x, ty);
					while(value == Checkers::Player1Checker){
						lengthright++;
						x = i + (lengthright + 1);
						ty = y - (lengthright + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board.getChecker(x, ty);
					}
					if((value == Checkers::Player2Checker) || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockright = true;
				}
				x = i - (lengthleft + 1);
				ty = y + (lengthleft + 1);
				if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
					blockleft = false;
					value = board.getChecker(x, ty);
					while(value == Checkers::Player1Checker){
						lengthleft++;
						x = i - (lengthleft + 1);
						ty = y + (lengthleft + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board.getChecker(x, ty);
					}
					if((value == Checkers::Player2Checker) || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockleft = true;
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
			int drawscoreamount = 0;
			std::vector<int> drawscore;
			drawscore.resize(maxscore);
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
	}
	std::string MediumBot::getDifficultyName(){
		return std::string{"Meduim"};
	}
	//hard
	int HardBot::chooseCol(Board& board){
		int yv, y, ty, x, amount = 0, score[7], max = 1, maxscore = 0; 
		int lengthleft, lengthright, sumlength;
		char value;
		bool blockright, blockleft;
		for(int i = 0; i < 7; i++){
			y = 0;
			while((board.getChecker(i, y) == Checkers::none) && (y <= 5)){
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
					value = board.getChecker(x, y);
					while(value == Checkers::Player1Checker){
						lengthright++;
						x = i + (lengthright + 1);
						if((x < 0) || (x > 6)) break;
						value = board.getChecker(x, y);
					}
					if((value == Checkers::Player2Checker) || (x < 0) || (x > 6)) blockright = true;
				}
				x = i - (lengthleft + 1);
				if((x >= 0) && (x <= 6)){
					blockleft = false;
					value = board.getChecker(x, y);
					while(value == Checkers::Player1Checker){
						lengthleft++;
						x = i - (lengthleft + 1);
						if((x < 0) || (x > 6)) break;
						value = board.getChecker(x, y);
					}
					if((value == Checkers::Player2Checker) || (x < 0) || (x > 6)) blockleft = true;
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
					value = board.getChecker(x, y);
					while(value == Checkers::Player2Checker){
						lengthright++;
						x = i + (lengthright + 1);
						if((x < 0) || (x > 6)) break;
						value = board.getChecker(x, y);
					}
					if((value == Checkers::Player1Checker) || (x < 0) || (x > 6)) blockright = true;
				}
				x = i - (lengthleft + 1);
				if((x >= 0) && (x <= 6)){
					blockleft = false;
					value = board.getChecker(x, y);
					while(value == Checkers::Player2Checker){
						lengthleft++;
						x = i - (lengthleft + 1);
						if((x < 0) || (x > 6)) break;
						value = board.getChecker(x, y);
					}
					if((value == Checkers::Player1Checker) || (x < 0) || (x > 6)) blockleft = true;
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
					value = board.getChecker(i, ty);
					while(value == Checkers::Player1Checker){
						lengthright++;
						ty = y + (lengthright + 1);
						if((ty < 0) || (ty > 5)) break;
						value = board.getChecker(i, ty);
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
					value = board.getChecker(i, ty);
					while(value == Checkers::Player2Checker){
						lengthright++;
						ty = y + (lengthright + 1);
						if((ty < 0) || (ty > 5)) break;
						value = board.getChecker(i, ty);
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
					value = board.getChecker(x, ty);
					while(value == Checkers::Player1Checker){
						lengthright++;
						x = i + (lengthright + 1);
						ty = y + (lengthright + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board.getChecker(x, ty);
					}
					if((value == Checkers::Player2Checker) || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockright = true;
				}
				x = i - (lengthleft + 1);
				ty = y - (lengthleft + 1);
				if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
					blockleft = false;
					value = board.getChecker(x, ty);
					while(value == Checkers::Player1Checker){
						lengthleft++;
						x = i - (lengthleft + 1);
						ty = y - (lengthleft + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board.getChecker(x, ty);
					}
					if((value == Checkers::Player2Checker) || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockleft = true;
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
					value = board.getChecker(x, ty);
					while(value == Checkers::Player2Checker){
						lengthright++;
						x = i + (lengthright + 1);
						ty = y + (lengthright + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board.getChecker(x, ty);
					}
					if((value == Checkers::Player1Checker) || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockright = true;
				}
				x = i - (lengthleft + 1);
				ty = y - (lengthleft + 1);
				if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
					blockleft = false;
					value = board.getChecker(x, ty);
					while(value == Checkers::Player2Checker){
						lengthleft++;
						x = i - (lengthleft + 1);
						ty = y - (lengthleft + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board.getChecker(x, ty);
					}
					if((value == Checkers::Player1Checker) || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockleft = true;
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
					value = board.getChecker(x, ty);
					while(value == Checkers::Player1Checker){
						lengthright++;
						x = i + (lengthright + 1);
						ty = y - (lengthright + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board.getChecker(x, ty);
					}
					if((value == Checkers::Player2Checker) || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockright = true;
				}
				x = i - (lengthleft + 1);
				ty = y + (lengthleft + 1);
				if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
					blockleft = false;
					value = board.getChecker(x, ty);
					while(value == Checkers::Player1Checker){
						lengthleft++;
						x = i - (lengthleft + 1);
						ty = y + (lengthleft + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board.getChecker(x, ty);
					}
					if((value == Checkers::Player2Checker) || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockleft = true;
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
					value = board.getChecker(x, ty);
					while(value == Checkers::Player1Checker){
						lengthright++;
						x = i + (lengthright + 1);
						ty = y - (lengthright + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board.getChecker(x, ty);
					}
					if((value == Checkers::Player2Checker) || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockright = true;
				}
				x = i - (lengthleft + 1);
				ty = y + (lengthleft + 1);
				if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
					blockleft = false;
					value = board.getChecker(x, ty);
					while(value == Checkers::Player1Checker){
						lengthleft++;
						x = i - (lengthleft + 1);
						ty = y + (lengthleft + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board.getChecker(x, ty);
					}
					if((value == Checkers::Player2Checker) || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockleft = true;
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
						value = board.getChecker(x, y);
						while(value == Checkers::Player2Checker){
							lengthright++;
							x = i + (lengthright + 1);
							if((x < 0) || (x > 6)) break;
							value = board.getChecker(x, y);
						}
					}
					x = i - (lengthleft + 1);
					if((x >= 0) && (x <= 6)){
						value = board.getChecker(x, y);
						while(value == Checkers::Player2Checker){
							lengthleft++;
							x = i - (lengthleft + 1);
							if((x < 0) || (x > 6)) break;
							value = board.getChecker(x, y);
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
						value = board.getChecker(x, ty);
						while(value == Checkers::Player2Checker){
							lengthright++;
							x = i + (lengthright + 1);
							ty = y + (lengthright + 1);
							if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
							value = board.getChecker(x, ty);
						}
					}
					x = i - (lengthleft + 1);
					ty = y - (lengthleft + 1);
					if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
						value = board.getChecker(x, ty);
						while(value == Checkers::Player2Checker){
							lengthleft++;
							x = i - (lengthleft + 1);
							ty = y - (lengthleft + 1);
							if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
							value = board.getChecker(x, ty);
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
						value = board.getChecker(x, ty);
						while(value == Checkers::Player2Checker){
							lengthright++;
							x = i + (lengthright + 1);
							ty = y - (lengthright + 1);
							if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
							value = board.getChecker(x, ty);
						}
					}
					x = i - (lengthleft + 1);
					ty = y + (lengthleft + 1);
					if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
						value = board.getChecker(x, ty);
						while(value == Checkers::Player2Checker){
							lengthleft++;
							x = i - (lengthleft + 1);
							ty = y + (lengthleft + 1);
							if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
							value = board.getChecker(x, ty);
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
						value = board.getChecker(x, y);
						while(value == Checkers::Player1Checker){
							lengthright++;
							x = i + (lengthright + 1);
							if((x < 0) || (x > 6)) break;
							value = board.getChecker(x, y);
						}
					}
					x = i - (lengthleft + 1);
					if((x >= 0) && (x <= 6)){
						value = board.getChecker(x, y);
						while(value == Checkers::Player1Checker){
							lengthleft++;
							x = i - (lengthleft + 1);
							if((x < 0) || (x > 6)) break;
							value = board.getChecker(x, y);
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
						value = board.getChecker(x, ty);
						while(value == Checkers::Player1Checker){
							lengthright++;
							x = i + (lengthright + 1);
							ty = y + (lengthright + 1);
							if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
							value = board.getChecker(x, ty);
						}
					}
					x = i - (lengthleft + 1);
					ty = y - (lengthleft + 1);
					if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
						value = board.getChecker(x, ty);
						while(value == Checkers::Player1Checker){
							lengthleft++;
							x = i - (lengthleft + 1);
							ty = y - (lengthleft + 1);
							if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
							value = board.getChecker(x, ty);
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
						value = board.getChecker(x, ty);
						while(value == Checkers::Player1Checker){
							lengthright++;
							x = i + (lengthright + 1);
							ty = y - (lengthright + 1);
							if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
							value = board.getChecker(x, ty);
						}
					}
					x = i - (lengthleft + 1);
					ty = y + (lengthleft + 1);
					if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
						value = board.getChecker(x, ty);
						while(value == Checkers::Player1Checker){
							lengthleft++;
							x = i - (lengthleft + 1);
							ty = y + (lengthleft + 1);
							if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
							value = board.getChecker(x, ty);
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
			int drawscoreamount = 0;
			std::vector<int> drawscore;
			drawscore.resize(maxscore);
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
	}
	std::string HardBot::getDifficultyName(){
		return std::string{"Hard"};
	}
}//namespace c4game