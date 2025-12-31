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
			default:
				return nullptr;
		}
	}
	//player
	int Player::chooseCol(Board& board){
		std::string message = "Select column from 1 to 7 where you want to drop your checker";
		std::string errorMessage = "Selected column is full, please select another";
		std::function<bool(terminalController::Keys)> condition = [&board](terminalController::Keys key) -> bool {
			return (board.getNextEmpty(static_cast<int>(key) - 49) != -1);
		};
		std::vector<terminalController::KeysOptionWithCondition> option;
		option.push_back(terminalController::KeysOptionWithCondition{
			std::vector<terminalController::Keys>{terminalController::Keys::key_1, terminalController::Keys::key_2, terminalController::Keys::key_3, terminalController::Keys::key_4, terminalController::Keys::key_5, terminalController::Keys::key_6, terminalController::Keys::key_7},
			std::string("Select column"), condition, &errorMessage});
		option.push_back(terminalController::KeysOptionWithCondition{std::vector<terminalController::Keys>{terminalController::Keys::key_Esc}, std::string("Exit game"), nullptr, nullptr});

		terminalController::Keys selectedKey = terminalController::input::getKeyOptionWithCondition(option, &message, false);
		if(selectedKey == terminalController::Keys::key_Esc) return 8;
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
				if(board.tryGetChecker(coordinates, direction, 1) != Checkers::none) score++; // score add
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
			// height check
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
			// end height check
			// directions check
			for(CheckDirection direction : {CheckDirection::check_Left, CheckDirection::check_Right, CheckDirection::check_Down, CheckDirection::check_DownLeft, CheckDirection::check_DownRight, CheckDirection::check_UpLeft, CheckDirection::check_UpRight}){
				checker = board.tryGetChecker(coordinates, direction, 1);
				if(checker != Checkers::none){
					int length = board.countCheckersInLine(Coordinates(coordinates).move(direction), checker, direction);
					// score add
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
					// end score add
				}
			}
			// end directions check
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
		int score, max = 0, length[2];
		bool block[2];
		Checkers checker[2];
		std::vector<int> maxIndices{};
		for(int x = 0; x < Board::BOARD_SIZE.x; x++){
			Coordinates coordinates = Coordinates{x, board.getNextEmpty(x)};
			score = 0;
			if(coordinates.y == -1)
				continue;
			// height check
			switch(coordinates.y){
				case 0:
					score += 1;
					break;
				case 1:
					score += 3;
					break;
				case 2:
					score += 8;
					break;
				case 3:
					score += 5;
					break;
				case 4:
					score += 3;
					break;
			}
			// end height check
			// y( | ) axis check
			checker[0] = board.tryGetChecker(coordinates, CheckDirection::check_Down, 1);
			if(checker[0] != Checkers::none){
				length[0] = board.countCheckersInLine(Coordinates(coordinates).move(CheckDirection::check_Down), checker[0], CheckDirection::check_Down);
				// score add
				if(checker[0] == Checkers::Player1Checker){
					switch (length[0]){
						case 3:
							score += 3000;
							break;
						case 2: 
							if(coordinates.y > 0)
								score += 100;
							break;
						case 1:
							if(coordinates.y > 1)
								score += 10;
							break;
						default: break;
					}
				}else if(checker[0] == Checkers::Player2Checker){
					switch (length[0]){
						case 3:
							score += 5000;
							break;
						case 2: 
							if(coordinates.y > 0)
								score += 100;
							break;
						case 1:
							if(coordinates.y > 1)
								score += 50;
							break;
						default: break;
					}
				}
				// end score add
			}
			// end y( | ) axis check
			// axes(x( - ), xy( / ), yx( \ )) check
			Coordinates movedCoordinates;
			for (const CheckDirection (&axis)[2] : CHECK_AXES) { 
				for(int i = 0; i < 2; i++){
					checker[i] = board.tryGetChecker(coordinates, axis[i], 1);
					length[i] = (checker[i] != Checkers::none?board.countCheckersInLine(Coordinates(coordinates).move(axis[i]), checker[i], axis[i]):0);
					movedCoordinates = Coordinates(coordinates).move(axis[i], length[i] + 1);
					block[i] = true;
					if(board.isInsideBoard(movedCoordinates) && board.tryGetChecker(movedCoordinates) == Checkers::none)
						block[i] = false;
				}
				// score add
				if(checker[0] == checker[1]){
					switch (checker[0]){
						case Checkers::Player1Checker:
							switch (length[0] + length[1]){
								case 3:
									score += 3000;
									break;
								case 2: 
									if((!block[0]) && (!block[1]))
										score += 2000;
									else if((block[0] && (!block[1])) || ((!block[0]) && block[1]))
										score += 100;
									break;
								case 1:
									if((!block[0]) && (!block[1]))
										score += 10;
									break;
								default: break;
							}
							break;
						case Checkers::Player2Checker:
							switch (length[0] + length[1]){
								case 3:
									score += 5000;
									break;
								case 2: 
									if((!block[0]) && (!block[1]))
										score += 50;
									else if((block[0] && (!block[1])) || ((!block[0]) && block[1]))
										score += 10;
									break;
								default: break;
							}
							break;
						default:
							break;
					}
				}else{
					for(int i = 0; i < 2; i++){
						switch (checker[i]){
							case Checkers::Player1Checker:
								switch (length[i]){
									case 3:
										score += 3000;
										break;
									case 2: 
										if(!block[i])
											score += 2000;
										else
											score += 100;
										break;
									case 1:
										if(!block[i])
											score += 10;
										break;
									default: break;
								}
								break;
							case Checkers::Player2Checker:
								switch (length[i]){
									case 3:
										score += 5000;
										break;
									case 2: 
										if(!block[i])
											score += 50;
										else
											score += 10;
										break;
									default: break;
								}
								break;
							default:
								break;
						}
					}
				}
				// end score add
			}
			// end axes(x( - ), xy( / ), yx( \ )) check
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
	std::string MediumBot::getDifficultyName(){
		return std::string{"Medium"};
	}
}//namespace c4game