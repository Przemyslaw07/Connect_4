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
		return (board.getNextEmpty(static_cast<int>(key) - 49) != -1);
	}
	//player
	int Player::chooseCol(Board& board){
		std::string message = "Select column from 1 to 7 where you want to drop your checker";
		std::string errorMessage = "Selected column is full, please select another";
		std::vector<KeysOptionWithCondition> option;
		option.push_back(KeysOptionWithCondition{std::vector<Keys>{key_1, key_2, key_3, key_4, key_5, key_6, key_7}, std::string("Select column"), board, inputCondition, &errorMessage});
		option.push_back(KeysOptionWithCondition{std::vector<Keys>{key_Esc}, std::string("Exit game"), board, nullptr, nullptr});

		Keys selectedKey = InputController::getKeyOptionWithCondition(option, &message, false);
		if(selectedKey == key_Esc) return 8;
		return static_cast<int>(selectedKey) - 49;
	}
	std::string Player::getDifficultyName(){
		return std::string{"Player"};
	}
	//very easy
	int VeryEasyBot::chooseCol(Board& board){
		int score, max = 0;
		std::vector<int> maxIndices{};
		for(int x = 0; x < Board::BOARD_SIZE.x; x++){
			Coordinates coordinates = Coordinates{x, board.getNextEmpty(x)};
			score = 0;
			if(coordinates.y == -1)
				continue;
			for(CheckDirection direction : {CheckDirection::check_Left, CheckDirection::check_Right, CheckDirection::check_Down, CheckDirection::check_DownLeft, CheckDirection::check_DownRight, CheckDirection::check_UpLeft, CheckDirection::check_UpRight}){
				if(board.tryGetChecker(coordinates, direction, 1) != Checkers::none) score++;
			}
			if(score == max){
				maxIndices.push_back(x);
			}else if(score > max){
				maxIndices.clear();
				max = score;
				maxIndices.push_back(x);
			}
		}
		srand(time(NULL));
		return maxIndices.at(rand() % maxIndices.size());
	}
	std::string VeryEasyBot::getDifficultyName(){
		return std::string{"Very Easy"};
	}
	//easy
	int EasyBot::chooseCol(Board& board){
		int score, max = 0;
		std::vector<int> maxIndices{};
		Checkers checker;
		for(int x = 0; x < Board::BOARD_SIZE.x; x++){
			Coordinates coordinates = Coordinates{x, board.getNextEmpty(x)};
			score = 0;
			if(coordinates.y == -1)
				continue;

			switch(coordinates.y){
					case 1:
						score += 2;
						break;
					case 2:
						score += 6;
						break;
					case 3:
						score += 8;
						break;
					case 4:
						score += 4;
						break;
				}

			for(CheckDirection direction : {CheckDirection::check_Left, CheckDirection::check_Right, CheckDirection::check_Down, CheckDirection::check_DownLeft, CheckDirection::check_DownRight, CheckDirection::check_UpLeft, CheckDirection::check_UpRight}){
				checker = board.tryGetChecker(coordinates, direction, 1);
				if(checker != Checkers::none){
					Coordinates movedCoordinates = Coordinates(coordinates).move(direction);
					int length = board.countCheckersInLine(movedCoordinates, checker, direction);

					switch (length){
						default:
							score += 40;
							[[fallthrough]];
						case 2: 
							score += 20;
							[[fallthrough]];
						case 1:
							score += 10;
					}

				}
			}
			if(score == max){
				maxIndices.push_back(x);
			}else if(score > max){
				maxIndices.clear();
				max = score;
				maxIndices.push_back(x);
			}
		}
		srand(time(NULL));
		return maxIndices.at(rand() % maxIndices.size());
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
			while((board.getChecker(Coordinates{i, y}) == Checkers::none) && (y <= 5)){
				y++;
			};
			if(y != 0){
				y--;
				// BOARD_SIZE.y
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
					value = board.getChecker(Coordinates{x, y});
					while(value == Checkers::Player1Checker){
						lengthright++;
						x = i + (lengthright + 1);
						if((x < 0) || (x > 6)) break;
						value = board.getChecker(Coordinates{x, y});
					}
					if((value == Checkers::Player2Checker) || (x < 0) || (x > 6)) blockright = true;
				}
				x = i - (lengthleft + 1);
				if((x >= 0) && (x <= 6)){
					blockleft = false;
					value = board.getChecker(Coordinates{x, y});
					while(value == Checkers::Player1Checker){
						lengthleft++;
						x = i - (lengthleft + 1);
						if((x < 0) || (x > 6)) break;
						value = board.getChecker(Coordinates{x, y});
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
					value = board.getChecker(Coordinates{x, y});
					while(value == Checkers::Player2Checker){
						lengthright++;
						x = i + (lengthright + 1);
						if((x < 0) || (x > 6)) break;
						value = board.getChecker(Coordinates{x, y});
					}
					if((value == Checkers::Player1Checker) || (x < 0) || (x > 6)) blockright = true;
				}
				x = i - (lengthleft + 1);
				if((x >= 0) && (x <= 6)){
					blockleft = false;
					value = board.getChecker(Coordinates{x, y});
					while(value == Checkers::Player2Checker){
						lengthleft++;
						x = i - (lengthleft + 1);
						if((x < 0) || (x > 6)) break;
						value = board.getChecker(Coordinates{x, y});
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
					value = board.getChecker(Coordinates{i, ty});
					while(value == Checkers::Player1Checker){
						lengthright++;
						ty = y + (lengthright + 1);
						if((ty < 0) || (ty > 5)) break;
						value = board.getChecker(Coordinates{i, ty});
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
					value = board.getChecker(Coordinates{i, ty});
					while(value == Checkers::Player2Checker){
						lengthright++;
						ty = y + (lengthright + 1);
						if((ty < 0) || (ty > 5)) break;
						value = board.getChecker(Coordinates{i, ty});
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
					value = board.getChecker(Coordinates{x, ty});
					while(value == Checkers::Player1Checker){
						lengthright++;
						x = i + (lengthright + 1);
						ty = y + (lengthright + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board.getChecker(Coordinates{x, ty});
					}
					if((value == Checkers::Player2Checker) || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockright = true;
				}
				x = i - (lengthleft + 1);
				ty = y - (lengthleft + 1);
				if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
					blockleft = false;
					value = board.getChecker(Coordinates{x, ty});
					while(value == Checkers::Player1Checker){
						lengthleft++;
						x = i - (lengthleft + 1);
						ty = y - (lengthleft + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board.getChecker(Coordinates{x, ty});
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
					value = board.getChecker(Coordinates{x, ty});
					while(value == Checkers::Player2Checker){
						lengthright++;
						x = i + (lengthright + 1);
						ty = y + (lengthright + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board.getChecker(Coordinates{x, ty});
					}
					if((value == Checkers::Player1Checker) || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockright = true;
				}
				x = i - (lengthleft + 1);
				ty = y - (lengthleft + 1);
				if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
					blockleft = false;
					value = board.getChecker(Coordinates{x, ty});
					while(value == Checkers::Player2Checker){
						lengthleft++;
						x = i - (lengthleft + 1);
						ty = y - (lengthleft + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board.getChecker(Coordinates{x, ty});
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
					value = board.getChecker(Coordinates{x, ty});
					while(value == Checkers::Player1Checker){
						lengthright++;
						x = i + (lengthright + 1);
						ty = y - (lengthright + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board.getChecker(Coordinates{x, ty});
					}
					if((value == Checkers::Player2Checker) || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockright = true;
				}
				x = i - (lengthleft + 1);
				ty = y + (lengthleft + 1);
				if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
					blockleft = false;
					value = board.getChecker(Coordinates{x, ty});
					while(value == Checkers::Player1Checker){
						lengthleft++;
						x = i - (lengthleft + 1);
						ty = y + (lengthleft + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board.getChecker(Coordinates{x, ty});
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
					value = board.getChecker(Coordinates{x, ty});
					while(value == Checkers::Player1Checker){
						lengthright++;
						x = i + (lengthright + 1);
						ty = y - (lengthright + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board.getChecker(Coordinates{x, ty});
					}
					if((value == Checkers::Player2Checker) || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockright = true;
				}
				x = i - (lengthleft + 1);
				ty = y + (lengthleft + 1);
				if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
					blockleft = false;
					value = board.getChecker(Coordinates{x, ty});
					while(value == Checkers::Player1Checker){
						lengthleft++;
						x = i - (lengthleft + 1);
						ty = y + (lengthleft + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board.getChecker(Coordinates{x, ty});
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
			while((board.getChecker(Coordinates{i, y}) == Checkers::none) && (y <= 5)){
				y++;
			};
			if(y != 0){
				y--;
				// BOARD_SIZE.y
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
					value = board.getChecker(Coordinates{x, y});
					while(value == Checkers::Player1Checker){
						lengthright++;
						x = i + (lengthright + 1);
						if((x < 0) || (x > 6)) break;
						value = board.getChecker(Coordinates{x, y});
					}
					if((value == Checkers::Player2Checker) || (x < 0) || (x > 6)) blockright = true;
				}
				x = i - (lengthleft + 1);
				if((x >= 0) && (x <= 6)){
					blockleft = false;
					value = board.getChecker(Coordinates{x, y});
					while(value == Checkers::Player1Checker){
						lengthleft++;
						x = i - (lengthleft + 1);
						if((x < 0) || (x > 6)) break;
						value = board.getChecker(Coordinates{x, y});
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
					value = board.getChecker(Coordinates{x, y});
					while(value == Checkers::Player2Checker){
						lengthright++;
						x = i + (lengthright + 1);
						if((x < 0) || (x > 6)) break;
						value = board.getChecker(Coordinates{x, y});
					}
					if((value == Checkers::Player1Checker) || (x < 0) || (x > 6)) blockright = true;
				}
				x = i - (lengthleft + 1);
				if((x >= 0) && (x <= 6)){
					blockleft = false;
					value = board.getChecker(Coordinates{x, y});
					while(value == Checkers::Player2Checker){
						lengthleft++;
						x = i - (lengthleft + 1);
						if((x < 0) || (x > 6)) break;
						value = board.getChecker(Coordinates{x, y});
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
					value = board.getChecker(Coordinates{i, ty});
					while(value == Checkers::Player1Checker){
						lengthright++;
						ty = y + (lengthright + 1);
						if((ty < 0) || (ty > 5)) break;
						value = board.getChecker(Coordinates{i, ty});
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
					value = board.getChecker(Coordinates{i, ty});
					while(value == Checkers::Player2Checker){
						lengthright++;
						ty = y + (lengthright + 1);
						if((ty < 0) || (ty > 5)) break;
						value = board.getChecker(Coordinates{i, ty});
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
					value = board.getChecker(Coordinates{x, ty});
					while(value == Checkers::Player1Checker){
						lengthright++;
						x = i + (lengthright + 1);
						ty = y + (lengthright + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board.getChecker(Coordinates{x, ty});
					}
					if((value == Checkers::Player2Checker) || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockright = true;
				}
				x = i - (lengthleft + 1);
				ty = y - (lengthleft + 1);
				if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
					blockleft = false;
					value = board.getChecker(Coordinates{x, ty});
					while(value == Checkers::Player1Checker){
						lengthleft++;
						x = i - (lengthleft + 1);
						ty = y - (lengthleft + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board.getChecker(Coordinates{x, ty});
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
					value = board.getChecker(Coordinates{x, ty});
					while(value == Checkers::Player2Checker){
						lengthright++;
						x = i + (lengthright + 1);
						ty = y + (lengthright + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board.getChecker(Coordinates{x, ty});
					}
					if((value == Checkers::Player1Checker) || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockright = true;
				}
				x = i - (lengthleft + 1);
				ty = y - (lengthleft + 1);
				if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
					blockleft = false;
					value = board.getChecker(Coordinates{x, ty});
					while(value == Checkers::Player2Checker){
						lengthleft++;
						x = i - (lengthleft + 1);
						ty = y - (lengthleft + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board.getChecker(Coordinates{x, ty});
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
					value = board.getChecker(Coordinates{x, ty});
					while(value == Checkers::Player1Checker){
						lengthright++;
						x = i + (lengthright + 1);
						ty = y - (lengthright + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board.getChecker(Coordinates{x, ty});
					}
					if((value == Checkers::Player2Checker) || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockright = true;
				}
				x = i - (lengthleft + 1);
				ty = y + (lengthleft + 1);
				if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
					blockleft = false;
					value = board.getChecker(Coordinates{x, ty});
					while(value == Checkers::Player1Checker){
						lengthleft++;
						x = i - (lengthleft + 1);
						ty = y + (lengthleft + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board.getChecker(Coordinates{x, ty});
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
					value = board.getChecker(Coordinates{x, ty});
					while(value == Checkers::Player1Checker){
						lengthright++;
						x = i + (lengthright + 1);
						ty = y - (lengthright + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board.getChecker(Coordinates{x, ty});
					}
					if((value == Checkers::Player2Checker) || (x < 0) || (x > 6) || (ty < 0) || (ty > 5)) blockright = true;
				}
				x = i - (lengthleft + 1);
				ty = y + (lengthleft + 1);
				if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
					blockleft = false;
					value = board.getChecker(Coordinates{x, ty});
					while(value == Checkers::Player1Checker){
						lengthleft++;
						x = i - (lengthleft + 1);
						ty = y + (lengthleft + 1);
						if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
						value = board.getChecker(Coordinates{x, ty});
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
						value = board.getChecker(Coordinates{x, y});
						while(value == Checkers::Player2Checker){
							lengthright++;
							x = i + (lengthright + 1);
							if((x < 0) || (x > 6)) break;
							value = board.getChecker(Coordinates{x, y});
						}
					}
					x = i - (lengthleft + 1);
					if((x >= 0) && (x <= 6)){
						value = board.getChecker(Coordinates{x, y});
						while(value == Checkers::Player2Checker){
							lengthleft++;
							x = i - (lengthleft + 1);
							if((x < 0) || (x > 6)) break;
							value = board.getChecker(Coordinates{x, y});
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
						value = board.getChecker(Coordinates{x, ty});
						while(value == Checkers::Player2Checker){
							lengthright++;
							x = i + (lengthright + 1);
							ty = y + (lengthright + 1);
							if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
							value = board.getChecker(Coordinates{x, ty});
						}
					}
					x = i - (lengthleft + 1);
					ty = y - (lengthleft + 1);
					if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
						value = board.getChecker(Coordinates{x, ty});
						while(value == Checkers::Player2Checker){
							lengthleft++;
							x = i - (lengthleft + 1);
							ty = y - (lengthleft + 1);
							if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
							value = board.getChecker(Coordinates{x, ty});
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
						value = board.getChecker(Coordinates{x, ty});
						while(value == Checkers::Player2Checker){
							lengthright++;
							x = i + (lengthright + 1);
							ty = y - (lengthright + 1);
							if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
							value = board.getChecker(Coordinates{x, ty});
						}
					}
					x = i - (lengthleft + 1);
					ty = y + (lengthleft + 1);
					if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
						value = board.getChecker(Coordinates{x, ty});
						while(value == Checkers::Player2Checker){
							lengthleft++;
							x = i - (lengthleft + 1);
							ty = y + (lengthleft + 1);
							if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
							value = board.getChecker(Coordinates{x, ty});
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
						value = board.getChecker(Coordinates{x, y});
						while(value == Checkers::Player1Checker){
							lengthright++;
							x = i + (lengthright + 1);
							if((x < 0) || (x > 6)) break;
							value = board.getChecker(Coordinates{x, y});
						}
					}
					x = i - (lengthleft + 1);
					if((x >= 0) && (x <= 6)){
						value = board.getChecker(Coordinates{x, y});
						while(value == Checkers::Player1Checker){
							lengthleft++;
							x = i - (lengthleft + 1);
							if((x < 0) || (x > 6)) break;
							value = board.getChecker(Coordinates{x, y});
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
						value = board.getChecker(Coordinates{x, ty});
						while(value == Checkers::Player1Checker){
							lengthright++;
							x = i + (lengthright + 1);
							ty = y + (lengthright + 1);
							if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
							value = board.getChecker(Coordinates{x, ty});
						}
					}
					x = i - (lengthleft + 1);
					ty = y - (lengthleft + 1);
					if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
						value = board.getChecker(Coordinates{x, ty});
						while(value == Checkers::Player1Checker){
							lengthleft++;
							x = i - (lengthleft + 1);
							ty = y - (lengthleft + 1);
							if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
							value = board.getChecker(Coordinates{x, ty});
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
						value = board.getChecker(Coordinates{x, ty});
						while(value == Checkers::Player1Checker){
							lengthright++;
							x = i + (lengthright + 1);
							ty = y - (lengthright + 1);
							if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
							value = board.getChecker(Coordinates{x, ty});
						}
					}
					x = i - (lengthleft + 1);
					ty = y + (lengthleft + 1);
					if((x >= 0) && (x <= 6) && (ty >= 0) && (ty <= 5)){
						value = board.getChecker(Coordinates{x, ty});
						while(value == Checkers::Player1Checker){
							lengthleft++;
							x = i - (lengthleft + 1);
							ty = y + (lengthleft + 1);
							if((x < 0) || (x > 6) || (ty < 0) || (ty > 5)) break;
							value = board.getChecker(Coordinates{x, ty});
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