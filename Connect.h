class Con{
	private:
		int difficulty;
		char board[7][6];
		void set(int x, char col); 
		void redturn(); 
		void yellowturn();
		void setting(); 
		void difset(); 
		void setconf();
		int AIchoice(int dif);
		int playerchoice(); 
		void showboard(); 
		void wincheck(char col, int x, int y);
		void win(char col); 
		void drawfun(); 
		int veryeasy();
		int easy();
		int medium();
		int hard();
		int impossible();
	public:
		Con();
};