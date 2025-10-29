/*
Name:  Albert Perez
Date:  10/26/25
Purpose: MasterMind Version 4
         
*/

//System Libraries
#include <iostream>
#include <iomanip>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <random>
#include <cctype>

using namespace std;

//Function Prototypes
void menu();
vector<int> genCode(int length, int maxValue, bool allowDup);
void fdback(const vector<int> &code, const vector<int> &guess, int maxValue, int &posCrct, int &clrCrct);
void board(const vector<vector<int>> &guesses, const vector<int> &plcment, const vector<int> &colors);


int main(int argv, char **argc) {
    srand(static_cast<unsigned>(time(0)));
    menu();
    return 0;
}

//---------------------------------------------
// Menu / Game Loop
//---------------------------------------------
void menu(){
    cout<<setw(3)<< "            Welcome to Mastermind" << endl;
    cout<<setw(3)<< "--------------------------------------------------------------------------------------------------------------------------------" << endl;
    cout<<setw(1)<< "You must solve a randomly generated number code within 10 tries."<<endl;
    cout<<setw(1)<< "Choose code lengths of 4, 6, or 8. Each code uses numbers from 1–8."<<endl;
    cout<<setw(1)<< "You will receive feedback for how many numbers are correct and in position"<<endl;
    cout<<setw(1)<< "and how many are correct but in the wrong position."<<endl;
    cout<<setw(1)<< "--------------------------------------------------------------------------------------------------------------------------------" << endl;
    cout<<"Enter the length of the code you'd like to solve (4, 6, or 8): ";
	
	//Variables
    int codeLen; 			//Code Length Input (Number of Pegs)
	const int SIZE=8;   	//Size of numbers to generate code from
    const int ATTMPTS=10;   //Attempts allowed to solve the code
	char duplcte;			//Char input variable for allowing duplicates or not
    bool allowDup=false;	//Flag Variable to allow duplicates or not
    cin>>codeLen;
	
	//Input Verification
    while(codeLen != 4 && codeLen != 6 && codeLen != 8){
        cout << "Invalid choice! Please enter 4, 6, or 8: ";
        cin>>codeLen;
    }
	
	//Allow Duplicates or not
    cout<<"Allow duplicate numbers? (Y/N): ";
    cin>>duplcte;
    duplcte=static_cast<char>(toupper(static_cast<unsigned char>(duplcte)));
    allowDup=(duplcte == 'Y');
	
	//Vectors
    vector<int> code=genCode(codeLen, SIZE, allowDup);
    vector<vector<int>> guesses;
    vector<int> plcment;
    vector<int> colors;

    cout<<"\nGuess the "<<codeLen<<"-digit code (numbers 1–"<<SIZE<< ")\n"<<endl;

    //Game loop
    for(int attempt=1;attempt<=ATTMPTS;++attempt){
        vector<int> guess(codeLen);
        cout<<"Enter one # Per line, Attempt "<< attempt<< ": ";
        for(int i=0;i < codeLen; ++i)
            cin>>guess[i];

        int posCrct=0, 		//Numbers in the correct position
			clrCrct=0; 		//Numbers correct but in the wrong position
        fdback(code, guess, SIZE, posCrct, clrCrct);

        guesses.push_back(guess);
        plcment.push_back(posCrct);
        colors.push_back(clrCrct);
		//Displays Updated Game Board
        board(guesses, plcment, colors);
		//If the code is solved, output this message
        if (posCrct==codeLen){
            cout << "Congratulations, You cracked the code!" << endl;
            return;
        }
    }
	//If 10 attempts are reached, output this message and the correct code.
    cout <<"\nSorry, you ran out of tries. The correct code was: ";
    for(int n:code) cout << n << " ";
    cout<<endl;
}

//---------------------------------------------
// Random Code Generation
//---------------------------------------------
vector<int> genCode(int length, int maxValue, bool allowDup) {
    vector<int> code(length);

    if (allowDup){
        for (int i=0; i<length; ++i)
            code[i] = rand() % maxValue + 1;
    } else{
        vector<int> pool;
        pool.reserve(maxValue);
        for (int i = 1; i <= maxValue; ++i)
            pool.push_back(i);

        static mt19937 rng(static_cast<uint32_t>(time(nullptr)));
        shuffle(pool.begin(), pool.end(), rng);

        for (int i =0;i<length; ++i)
            code[i]=pool[i];
    }

    return code;
}

//---------------------------------------------
// Feedback After each attempt
//---------------------------------------------
void fdback(const vector<int> &code, const vector<int> &guess, int maxValue,int &posCrct, int &clrCrct){
    posCrct=0;
    vector<int> codeLft;
    vector<int> guesLft;
    codeLft.reserve(code.size());
    guesLft.reserve(guess.size());

    //Exact Matches (Position and Number)
    for (size_t i=0; i<code.size(); ++i) {
        if (guess[i]==code[i]) {
            ++posCrct;
        } else {
            codeLft.push_back(code[i]);
            guesLft.push_back(guess[i]);
        }
    }

    //Color-only matches
    vector<int> frqCode(maxValue + 1, 0);
    vector<int> frqGess(maxValue + 1, 0);

    for (int v : codeLft)  ++frqCode[v];
    for (int v : guesLft) ++frqGess[v];

    int clrMtchs=0;
    for (int val=1;val<=maxValue;++val)
        clrMtchs+=min(frqCode[val], frqGess[val]);
    clrCrct=clrMtchs;
}

//---------------------------------------------
// Displays the Game Board after each attempt
//---------------------------------------------
void board(const vector<vector<int>> &guesses,const vector<int> &plcment,const vector<int> &colors) {
    cout << "\n------------------------------------------------------------------------------------\n";
    cout << "Turn | Guess                 | #'s & Position Correct | #'s Correct, Wrong Placement\n";
    cout << "-------------------------------------------------------------------------------------\n";

    for (int i=0; i <guesses.size(); ++i) {
        cout<<setw(4)<<i + 1<< " | ";
        for (int n:guesses[i])
            cout<<n <<" ";
        cout<< "              |      " << setw(3) << plcment[i] << "               | " << setw(3)<<colors[i] << endl;
    }

    cout<<"--------------------------------------------------------------------------------------\n\n";
}
