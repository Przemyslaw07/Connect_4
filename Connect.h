class Con{
	private:
		unsigned short dif1; // difficulty 1
		unsigned short dif2; // difficulty 2
		unsigned short gt; // game type
		char board[7][6];
		void set(int x, char col); 
		void redturn(); 
		void yellowturn();
		void gtset();
		void difset(); 
		void setf();
		void confset(unsigned short);
		int AIchoice(int dif);
		int playerchoice(); 
		void showboard(); 
		void wincheck(char col, int x, int y);
		void win(char col); 
		void drawfun(); 
		void nextgamefun();
		int veryeasy();
		int easy();
		int medium();
		int hard();
		int impossible();
	public:
		Con();
};