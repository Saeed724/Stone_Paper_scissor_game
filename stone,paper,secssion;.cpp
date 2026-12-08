
#include <iostream>   
#include <cstdlib>    
#include <ctime>      
using namespace std;
enum engamechoice {
	stone = 1, paper = 2, scissors = 3
};
enum enwinner {
	player = 1, computer = 2, draw = 3
};
struct strroundinfo {
	short rounds;
	engamechoice playerchoice;
	engamechoice compchoice;
	enwinner winner;
	string nameroundwinner;

};
struct strgameresult {


	short howmanyrounds = 0;
	short playerwontimes = 0;
	short computerwontimes = 0;
	short drawtimes = 0;
	enwinner gamerwinner;
	string winnername;

};
int roundnum() {
	short num;

	cout << "please add number from 1 to 10 : ";
	cin >> num;
	return num;
}
int randnum(int from, int to) {
	return rand() % (to - from + 1) + from;
}
engamechoice readplayer() {
	short choice;
	cout << "please enter your choice : [1]stone , [2]paper , [3]scissors ";
	cin >> choice;
	return (engamechoice)choice;
}
engamechoice getcomputer() {
	return engamechoice(randnum(1, 3));
}
enwinner whowintheround(strroundinfo roundinfo) {
	if (roundinfo.compchoice == roundinfo.playerchoice) {
		return enwinner::draw;
	}
	else if ((roundinfo.compchoice == stone && roundinfo.playerchoice == scissors) ||
		(roundinfo.compchoice == paper && roundinfo.playerchoice == stone) ||
		(roundinfo.compchoice == scissors && roundinfo.playerchoice == paper)) {
		return enwinner::computer;
	}
	else {
		return enwinner::player;
	}
}
string winnername(enwinner winner) {
	string arrwinnername[3]{ " player "," computer \a"," draw " };
	return arrwinnername[winner - 1];
}
string choicename(engamechoice choice) {
	string arrchoicegame[3]{ " stone "," paper "," scissors " };
	return arrchoicegame[choice - 1];

}
void colorofscreen(enwinner name) {
	if (name == enwinner::player) {
		system("color 2F");

	}
	else if (name == enwinner::computer) {
		system("color 4F");
	}
	else {
		system("color 6F");
	}

}
void printroundrisult(strroundinfo info) {
	cout << "\n_______________round[" << info.rounds << "]_____________";
	cout << "\nplayer choice : " << choicename(info.playerchoice);
	cout << "\ncomputer choice : " << choicename(info.compchoice);
	cout << "\nwinner the round : " << info.nameroundwinner;
	cout << "\n___________________________________________________\n";
	colorofscreen(info.winner);
}
enwinner whowinthegame(int playerwins, int compwins) {
	if (playerwins > compwins) {
		return enwinner::player;
	}
	else if (compwins > playerwins) {
		return enwinner::computer;
	}
	else {
		return enwinner::draw;
	}
}
strgameresult fillgameresult(short rounds, int playerwins, int compwins, int drawtime) {
	strgameresult gameresult;
	gameresult.howmanyrounds = rounds;
	gameresult.playerwontimes = playerwins;
	gameresult.computerwontimes = compwins;
	gameresult.drawtimes = drawtime;
	gameresult.gamerwinner = whowinthegame(playerwins, compwins);
	gameresult.winnername = winnername(gameresult.gamerwinner);
	return gameresult;
}
strgameresult playgame(short round) {
	strroundinfo roundinfo;
	short draw = 0, playerwins = 0, compwins = 0;
	for (int i = 1;i <= round;i++) {
		roundinfo.rounds = i;
		roundinfo.playerchoice = readplayer();
		roundinfo.compchoice = getcomputer();
		roundinfo.winner = whowintheround(roundinfo);
		roundinfo.nameroundwinner = winnername(roundinfo.winner);
		if (roundinfo.winner == enwinner::player) {
			playerwins++;
		}
		else if (roundinfo.winner == enwinner::computer) {
			compwins++;
		}
		else {
			draw++;
		}
		printroundrisult(roundinfo);
	}
	return fillgameresult(round, playerwins, compwins, draw);
}
void showgameoverscreen()
{
	cout << "\n";
	cout << "\t\t\t\t" << "__________________________________________________\n\n";
	cout << "\t\t\t\t" << "         + + + g a m e  o v e r + + +             \n";
	cout << "\t\t\t\t" << "__________________________________________________\n";
}
void showfinalresult(strgameresult result) {
	cout << "\n";
	cout << "\n____________________game result__________________";
	cout << " \nthe rounds of game : " << result.howmanyrounds;
	cout << " \ncomputer won : " << result.computerwontimes;
	cout << " \nyou won : " << result.playerwontimes;
	cout << "\ndraw : " << result.drawtimes;
	cout << "\nthe winner : " << result.winnername;
	cout << "\n_____________________________________________";
	
	
}

void StartGame()
{
	char playagain = 'Y';

	do
	{
		system("cls");
		system("color 0F");
		strgameresult FinalGameResults = playgame(roundnum());
		showgameoverscreen();
		showfinalresult(FinalGameResults);

		cout << "\ndo you want to play again? (Y/N): ";
		cin >> playagain;

	} while (playagain == 'Y' || playagain == 'y');
}

int main() {
	srand((unsigned)time(NULL));
	StartGame();
}