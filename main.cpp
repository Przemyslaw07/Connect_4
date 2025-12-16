#include "app.hpp"

int main() {
	c4game::Connect4App app{};
	app.run();
	return 0;
}

/*
Warning:

*/
/*
Change log:
- changed version control tool to git
- added space wait in Simulation
- deleted impossible difficulty level
- moved AI to diffrent file
- changed h to hpp
- changed hpp structure
- changed connect files names to app 
- added namespace (c4game)
- split connect file code
- removed option to choose starting color
- removed simulation wait
*/