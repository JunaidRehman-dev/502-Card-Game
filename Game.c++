#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <iomanip>
#include <fstream>
#include <windows.h>



using namespace std;

const int PLAYERS = 2; 																																										// the game always has 2 players
const int DECK_SIZE = 52; 											   																													    // cards in one deck
const int START_CARDS = 7; 																																									// cards dealt to each player
const int MAX_HAND = 52; 																																									// the most cards one hand can hold
const int LIMIT = 502; 																																										// 502 or more loses the game
const int MAX_SCORES = 10;																																									// records kept in highscores.txt

const int SPADES = 0, HEARTS = 1, DIAMONDS = 2, CLUBS = 3; 																																	// suits
const int ACE = 0, TWO = 1, SEVEN = 6, EIGHT = 7, JACK = 10;		  																													    // values
const int ACE_OF_SPADES = 0, SEVEN_OF_HEARTS = 19; 																																			// special cards

const int NO_DEMAND = -1; 																																									// no Jack demand is waiting
const int DRAW = 0; 																																										// 0 = draw / accept a penalty or skip

// Console colours (same numbers as the Card Printing example)
const int BLACK = 0, WHITE = 7, GREY = 8, LIGHT_GREEN = 10, LIGHT_RED = 12;
const int BLUE = 9, CYAN = 11, MAGENTA = 13, YELLOW = 14, BRIGHT_WHITE = 15;

//-------------------Helper-Function-Prototypes---------------------------

// Set the console text and background colors using Windows color numbers 0-15.
void setColor(int textColor, int bgColor);

// Clear the console window using the Windows CLS command.
void clearScreen();

// Each card is an integer from 0 to 51: suit * 13 + value.
int getSuit(int card);

// Values run from 0 (Ace) to 12 (King); 9 represents a 10.
int getValue(int card);

// Print the card's visible rank instead of its internal number.
void printValue(int card);

// Print the suit using the classic Windows console character symbols.
void printSuit(int card);

// Keep card borders aligned; 10 already occupies two characters.
void printPadding(int card);

// Print one card. borderColor is used for the border and rank:
// BRIGHT_WHITE for a normal card, LIGHT_GREEN for a card that can be played.
// Hearts and diamonds symbols are always red.
void printCard(int card, int borderColor);




                       //Function Prototypes

//---------------------------Student-1-------------------------------------

// Put the cards 0 to 51 into the deck
void createDeck(int deck[], int &deckSize);

// Mix the cards into a random order
void shuffleDeck(int deck[], int deckSize);

// Take the top card; refill from the discard pile if empty
int drawCard(int deck[], int &deckSize, int discardPile[], int &discardSize);

// Return true if the card can be played now
bool isLegalCard(int card, int topCard, int demandSuit, int pendingDraw, bool pendingSkip); 

// Update the waiting effects after a card is played
void applyCardEffect(int card, int chosenSuit, int &pendingDraw, bool &pendingSkip, int &demandSuit);

// Return the penalty points of one card
int getCardPoints(int card);

// Pick a legal card (7♥ first, then the most points); return its position, or 0 to draw
int chooseComputerCard(int hand[], int handSize, int topCard, int demandSuit, int pendingDraw, bool pendingSkip);

// Return the suit the computer holds the most
int chooseComputerSuit(int hand[], int handSize);

//---------------------------Student-2-------------------------------------

// Read a number between low and high (ask again if wrong)
int readChoice(int low, int high);

// Show the rules of the game
void showInstructions();

// Read the names and colours of both players
void setupPlayers(string names[], int colors[], bool isComputer[], bool vsComputer);

// Show the round number, totals and card counts
void showScoreboard(string names[], int colors[], int totals[], int handSize[], int roundNumber, int currentPlayer);

// Show the draw pile count, top card and waiting effects
void showTopCard(int topCard, int deckSize, int pendingDraw, bool pendingSkip, int demandSuit);

// Print the hand side by side (green = canplay, grey = cannot)
void printHand(int hand[], int handSize, bool legal[]);

// Read highscores.txt and show the top 10
void showLeaderboard();

// Add a winner to highscores.txt (sorted, top 10 only)
void saveWinner(string winnerName, int winnerScore);

//---------------------------Shared----------------------------------------
void playGame(bool vsComputer);





int main()
{
	srand(time(0));

	int menuChoice{0};
	do
	{
		clearScreen();
		cout << "========================================" << endl;
		cout << setw(33) << "WELCOME TO 502 CARD GAME" << endl;
		cout << "========================================" << endl;
		cout << "\n";
		cout << setw(25) << "MAIN MENU" << endl;
		cout << "----------------------------------------" << endl;
		cout << "1. Start New Game" << endl;
		cout << "2. Instructions" << endl;
		cout << "3. View Leaderboard" << endl;
		cout << "4. Exit" << endl;
		cout << "----------------------------------------" << endl;

		menuChoice = readChoice(1, 4);

		if (menuChoice == 1)
		{
			clearScreen();
			cout << "1. Vs Player" << endl;
			cout << "2. Vs Computer" << endl;
			int modeChoice = readChoice(1, 2);
			bool vsComputer{false};
			if (modeChoice == 2)
			{
				vsComputer = true;
			}
			playGame(vsComputer);
		}
		else if (menuChoice == 2)
		{
			clearScreen();
			showInstructions();
		}
		else if (menuChoice == 3)
		{
			clearScreen();
			showLeaderboard();
		}
		else if (menuChoice == 4)
		{
			cout << "Thank you for playing 502!" << endl;
		}
	} while (menuChoice != 4);

	return 0;
}


//---------------------------Functions----------------------------------------

//---------------------------Student-1-------------------------------------


void createDeck(int deck[], int &deckSize)       	// remember you cannot give constants  to a (&) by-reference parameter in funcions so be aware 😊
{	 
	for (int i=0;i<DECK_SIZE;i++)                    // filling the deck from 0 index to 51 index because it was menioned in instructions that ace = 0
	{
		deck[i] = i;
	}
	deckSize = DECK_SIZE;                           // setting the deck sie to 52 (global constant ) bcause the instructions say that cards start from ace = 0
}

void shuffleDeck(int deck[], int deckSize)
{
	int temp{};                                     //initializing it in the function becasue dosent read variables initialized or declared outside theri scope
	int swap_with_number_index{};                   // setting the variable which will store the random index of the number to which our current number is going to be changed with 
	
	for (int i=0 ; i<deckSize ; i++)
	{	
		swap_with_number_index = (rand() % deckSize);      // random number generated for index 
		
		temp = deck[i];                                      // swapping the numbers
		deck[i] = deck[swap_with_number_index];
		deck[swap_with_number_index] = temp;		
    }	
}

int drawCard(int deck[], int &deckSize, int discardPile[], int &discardSize)
{
	
	
	if (deckSize == 0)                     //only going to refill if the deck is empty
	{
		if (discardSize > 1 )              // can only refill if the discard pile has cards greater than 1 because the card on top will be in the play and you cant use t for refilling
		{
			for (int i=0 ; i < discardSize - 1 ; i++)       //giving all cards of discard pile deck to main deck leaving the top one out.
			{
				
				deck[i] = discardPile[i];
				deckSize = deckSize + 1;
				
			}
			
			discardPile[0] = discardPile[discardSize - 1];        // when all the cards of the dicard pile have been copied to main deck , we will shift the the playing card (top card ) to first index of discard pile because we will remove the cards which were used for refilling.
			discardSize = 1;                                        // setting discard pile size = 1;
			
			shuffleDeck(deck, deckSize);
    	}
    	
    	else
    	{
    		return -1;                                                // if the discard pile has less or equal to one then we will return "-1" so that the program knows that there was nothing to be re filled with 
		}
		
	}
		
	if (deckSize != 0)                                                // if deck size of our main deck was not equal to zero then there is no need for refilling , just draw the card and concentrate on winning
	{
		deckSize = deckSize - 1;
		return deck[deckSize];
		
	}
	
	return -1;
	
}
bool isLegalCard(int card, int topCard, int demandSuit, int pendingDraw, bool pendingSkip)
{	
    
	if (pendingDraw > 0)
	{
		if (topCard % 13 == TWO)                       //checking if the top card of the discard pile is 2 , if yes then checking if your card that you want to play is a 2 too so that you can counter it .
		{
			if (card % 13 == TWO)
			{
				return true;                          //if both true then the card is legal.
			}
		}
		
		if (topCard % 13 == ACE )                      //checking if the top card of the discard pile is Ace , if yes then checking if your card that you want to play is a ace too so that you can counter it .
		{
		
			if (card % 13 == ACE)
			{
				return true;                          //if both true then the card is valid
			}
		     	                                           
        }
        
        return false;                                //if you were given a card to draw some cards then they must be 2 or ace , and if you dont have a 2 or ace you cannot counter it just draw cards.
    }
	
    
    if (pendingSkip == true)                          //if oppponent played a skip card (8) then checking if you too have a  skip card (8) then counter it and then the turn returns back to the oppponent .
    {
    	if (card % 13 == EIGHT)
    	{
    		return true;                              // the player has a skip card (8)
		}
		
		else
		{
			return false;                              // the player does not have  a skip card (8)
		}
	}
	
	
	if (demandSuit != NO_DEMAND )
	{
		
		if (card / 13 == demandSuit || card % 13 == JACK || card == SEVEN_OF_HEARTS )         //first dondition = checking if the card that the player wants to play is of same demanded suit. 
		{                                                                                    //second condition = we are seeing if the card is jack so that we can counter the previous jack effect .
			return true;                                                                     //third condition =  we are seeing if the card is 7 of hearts 💓 to win the round immediatley.
		}
		
		else
		{
			return false;
		}
	}
	
	if (card / 13 == topCard / 13 || card % 13 == topCard % 13 || card % 13 == JACK || card == SEVEN_OF_HEARTS)     //first dondition = checking if the card that the player wants to play is of same  suit.
	{                                            
	    return true;                                                                                                //second condition = checking if the card that the player wants to play is of same  rank..
	}
	                                                                                                                //third condition =  checking if the card is 7 of hearts 💓 to win the round immediatley..
	
	else 
	{
		return false;
	}
		
}


void applyCardEffect(int card, int chosenSuit, int &pendingDraw, bool &pendingSkip, int &demandSuit)
{ 
	demandSuit = NO_DEMAND;                                                                                            //resetting the demand suit to -1 because its effect has already been propagated
	
	if (card % 13 == JACK)
	{
		demandSuit = chosenSuit;                                                                                       //applying the effect of jack card to choose a new suit if the played card was a jack
	}
	
	if (pendingSkip == true)                                                                                            //Because all the effects have been propagated we will reset the pendingskip to false because now there is no pendingskip effect to be done.
	{
		pendingSkip = false;                                                                                            
	}
	
	if (card % 13 == EIGHT)
	{
		pendingSkip = true;                                                                                            //restting the pendingskp effect to be true because the played card was a 8.
	}
	
	if (card % 13 == TWO)
	{
		pendingDraw = pendingDraw + 2;                                                                                 //Adding 2 cards to the pendingDraw because of the effect of the played card (2).
	}
	
	if (card == ACE_OF_SPADES)
	{
		pendingDraw =  5;                                                                                             //setting  pendingDraw equals to 5  because of the effect of the played card ACE_OF_SPADES  .
	}                                                                                                                 //we are not usign compund sum here as we did in pendingDraw for card (2) because the special effect is only for ace of spades it does not apply to all aces.Other aces are just for passing or countering.
}

int getCardPoints(int card)
{
    int points{0};
	
	if (card == SEVEN_OF_HEARTS || card == ACE_OF_SPADES)                                                            // 0 = Ace, 1 = Two ... 9 = Ten, 10 = Jack, 11 = Queen, 12 = King
	{
		points = points + 100;                                                                                       // 7💖 and Ace of spade = 100 points                                                                                                                                   
	}                                                                                                                // jack and 8 and 2    = 30  points
	                                                                                                                 //other aces           = 20  points
	else if (card % 13 == JACK || card % 13 == EIGHT || card % 13 == TWO)                                            //2,3,4,5,6,8          = 5   points                                  
	{                                                                                                                //k,J,Q                = 10  points
		points = points + 30;
	}
	
	else if (card  != ACE_OF_SPADES)
	{
		if (card % 13 == ACE)
		{
			points = points + 20;
		}
	}
	
	else if (card % 13 == 11 || card % 13 == 12 || card % 13 == 9 )
	{
		points = points + 10;
	}
	
	else 
	{
		points = points + 5;
	}
	
	return points;
}

int chooseComputerCard(int hand[], int handSize, int topCard, int demandSuit, int pendingDraw, bool pendingSkip)
{
	int best_index{-1};
	int best_points{-1};
	int current_points{0};

	for (int i{0}; i < handSize; i++)
	{
		if (isLegalCard(hand[i], topCard, demandSuit, pendingDraw, pendingSkip))
		{
			if (hand[i] == SEVEN_OF_HEARTS)
			{
				return i;
			}

			current_points = getCardPoints(hand[i]);

			if (current_points > best_points)
			{
				best_points = current_points;
				best_index = i;
			}
		}
	}

	if (best_index == -1)
	{
		return DRAW;
	}

	return best_index;
}
	
int chooseComputerSuit(int hand[], int handSize)
{
	int spades_count{0};
	int hearts_count{0};
	int diamonds_count{0};
	int clubs_count{0};
	int current_suit{0};
	int best_suit{SPADES};
	int highest_count{-1};

	for (int i = 0; i < handSize; i++)
	{
		current_suit = hand[i] / 13;

		if (current_suit == SPADES)
		{
			spades_count = spades_count + 1;
		}
		else if (current_suit == HEARTS)
		{
			hearts_count = hearts_count + 1;
		}
		else if (current_suit == DIAMONDS)
		{
			
			diamonds_count = diamonds_count + 1;
		}
		else if (current_suit == CLUBS)
		{
			clubs_count = clubs_count + 1;
		}
	}

	if (spades_count > highest_count)
	{
		highest_count = spades_count;
		best_suit = SPADES;
	}

	if (hearts_count > highest_count)
	{
		highest_count = hearts_count;
		best_suit = HEARTS;
	}

	if (diamonds_count > highest_count)
	{
		highest_count = diamonds_count;
		best_suit = DIAMONDS;
	}

	if (clubs_count > highest_count)
	{
		highest_count = clubs_count;
		best_suit = CLUBS;
	}

	return best_suit;
}

//---------------------------Helper-Function-Prototypes-------------------------------------

void setColor(int textColor, int bgColor)
{
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE); 							// Get the active console.
    SetConsoleTextAttribute(console, (bgColor << 4) | textColor); 					// Apply colors.
}

void clearScreen()
{
    system("CLS");
}

int getSuit(int card) 
{
    return card / 13;
}

int getValue(int card) 
{
    return card % 13;
}

void printValue(int card) 
{
    int value = getValue(card);

    if (value == 0)
        cout << "A"; // Value 0 represents an Ace.
    else if (value == 10)
        cout << "J"; // Value 10 represents a Jack.
    else if (value == 11)
        cout << "Q"; // Value 11 represents a Queen.
    else if (value == 12)
        cout << "K"; // Value 12 represents a King.
    else
        cout << value + 1; // Number cards are stored one lower than their face.
}

void printSuit(int card) 
{
    int suit = getSuit(card);

    if (suit == SPADES)
        cout << 'S';
    else if (suit == HEARTS)
        cout << 'H';
    else if (suit == DIAMONDS)
        cout << 'D';
    else
        cout << 'C'; // The remaining suit is Clubs.

    // If the symbols do not display, use S, H, D, and C instead.
}

void printPadding(int card) 
{
    if (getValue(card) == 9)
        cout << " |";
    else
        cout << "  |";
}

void printCard(int card, int borderColor) 
{
    setColor(borderColor, BLACK); // Use the border color for the border and rank.
    cout << "   +-----+\n   | ";

    printValue(card); // Print A, 2-10, J, Q, or K.

    // Switch to red before printing a heart or diamond symbol.
    if (getSuit(card) == HEARTS || getSuit(card) == DIAMONDS)
        setColor(LIGHT_RED, BLACK);
    printSuit(card);

    // Restore the border color, close the card, then reset the console color.
    setColor(borderColor, BLACK);
    printPadding(card);
    cout << "\n   +-----+\n";
    setColor(WHITE, BLACK);
}

//---------------------------Student-2-------------------------------------

int readChoice(int low, int high)
{
	
    int choice;

    cout<<"Enter your choice:";
    cin>> choice;
    
 
    while ( cin.fail() || choice<low || choice>high) 
    {
        cout<<"Invalid choice! Enter again:";
        cin.clear();
        cin.ignore(1000,'\n');

        cin>> choice;
    }

    return choice;
}
	
void showInstructions()
{

    cout<<"-------------------------------------------------"<<endl;
    cout<<setw(29)<<"INSTRUCTIONS"<<endl;
    cout<<"-------------------------------------------------"<<endl;
    
      setColor(LIGHT_RED, BLACK);
    cout<<"1. ";
      setColor(WHITE, BLACK);
    cout<<"Each player gets 7 cards. Empty your hand to win."<<endl;
      setColor(LIGHT_RED, BLACK);
    cout<<"2. ";
      setColor(WHITE, BLACK);
    cout<<"Match the top card by suit or value, or press 0 to draw."<<endl;
    setColor(LIGHT_RED, BLACK);
    cout<<"3. ";
     setColor(WHITE, BLACK);
    cout<<"J : play on any card and choose the next suit."<<endl;
     setColor(LIGHT_RED, BLACK);
    cout<<"4. ";
    setColor(WHITE, BLACK);
     cout<<"2 : next player draws 2 (answer with a 2)."<<endl;
     setColor(LIGHT_RED, BLACK);
    cout<<"5. ";
     setColor(WHITE, BLACK);
     cout<<"A : next player draws 5 (answer with any Ace)."<<endl;
     setColor(LIGHT_RED, BLACK);
    cout<<"6. ";
     setColor(WHITE, BLACK);
     cout<<"8 : next player is skipped (answer with an 8)."<<endl;
     setColor(LIGHT_RED, BLACK);
    cout<<"7. ";
     setColor(WHITE, BLACK);
     cout<<"7h : play it and you win the round at once!"<<endl;
     setColor(LIGHT_RED, BLACK);
    cout<<"8. ";
     setColor(WHITE, BLACK);
    cout<<"Cards left in your hand are added to your total."<<endl;
   
   setColor(WHITE, BLACK);
   cout<<"9. Reach 502 points and you lose the game."<<endl;
    cout<<"-------------------------------------------------"<<endl;
    cout<<"(Press Enter to return to the Main Menu...)"<<endl;
    cin.get();
    cin.get();
}

void setupPlayers(string names[], int colors[], bool isComputer[], bool vsComputer)
{
    isComputer[0] = false;
    isComputer[1] = false;
    cout<<"Enter name for Player 1 (one word): ";
    cin>> names[0];

    cout<< "Choose a colour for " << names[0]<<":"<<endl;
    setColor(BLUE, BLACK);
    cout<<"1. Blue   ";

    setColor(CYAN, BLACK);
    cout<<"2. Cyan   ";

    setColor(MAGENTA, BLACK);
    cout<< "3. Magenta   ";

    setColor(YELLOW, BLACK);
    cout<< "4. Yellow" << endl;

    setColor(WHITE, BLACK);

    int choice;
    choice = readChoice(1, 4);
    if(choice == 1)
        colors[0] = BLUE;
    else if(choice== 2)
        colors[0] = CYAN;
    else if(choice== 3)
        colors[0] = MAGENTA;
    else
        colors[0] = YELLOW;


    if(vsComputer== false)
    {
        cout << endl;
        cout << "Enter name for Player 2 (one word): ";
        cin >> names[1];

        while(names[0]== names[1])
        {
            cout << "That name is already taken. Enter a different name: ";
            cin >> names[1];
        }

        cout<<"Choose a colour for " <<names[1] << ":"<<endl;

        setColor(BLUE, BLACK);
        cout << "1. Blue";
        if(colors[0] == BLUE)
            cout<< " (taken)";
        cout<< "   ";

        setColor(CYAN, BLACK);
        cout<< "2. Cyan";
        if(colors[0] == CYAN)
            cout << "(taken)";
        cout<< "   ";

        setColor(MAGENTA, BLACK);
        cout<< "3. Magenta";
        if(colors[0] == MAGENTA)
            cout<< "(taken)";
        cout<< "   ";

        setColor(YELLOW, BLACK);
        cout<< "4. Yellow";
        if(colors[0] == YELLOW)
            cout<<" (taken)";
        cout<< endl;

        setColor(WHITE, BLACK);

        choice = readChoice(1, 4);
        if(choice== 1)
            colors[1] = BLUE;
        else if(choice == 2)
            colors[1] = CYAN;
        else if(choice== 3)
            colors[1] = MAGENTA;
        else
            colors[1] = YELLOW;

        while(colors[0]== colors[1])
        {
            cout<<"That colour is already taken. Choose another (1-4): ";

            choice = readChoice(1, 4);
            if(choice== 1)
                colors[1] = BLUE;
            else if(choice== 2)
                colors[1] = CYAN;
            else if(choice== 3)
                colors[1] = MAGENTA;
            else
                colors[1] = YELLOW;
        }
    }
    else
    {
        names[1]="Computer";
        isComputer[1] = true;

        if(colors[0] != BLUE)
            colors[1] = BLUE;
        else if(colors[0] != CYAN)
            colors[1] = CYAN;
        else if(colors[0] != MAGENTA)
            colors[1]= MAGENTA;
        else
            colors[1]= YELLOW;
    }

    cout<<endl;
    cout<< "Players ready: ";

    setColor(colors[0], BLACK);
    cout<<names[0];

    setColor(WHITE, BLACK);
    cout<<" vs ";

    setColor(colors[1], BLACK);
    cout<< names[1];

    setColor(WHITE, BLACK);
    cout<< ". Press Enter to deal..." << endl;
    cin.ignore();
    cin.get();
}


void showScoreboard(string names[], int colors[], int totals[], int handSize[],int roundNumber,int currentPlayer)
{
   cout<<"=============================================="<<endl;
   cout<<left<<setw(35)<<"502 CARD GAME"<<right<<setw(6)<<"ROUND "<<roundNumber<<endl;
   cout<<"=============================================="<<endl;
  
   cout<<left<<setw(16)<<"Player"<<setw(12)<<"Total"<<setw(15)<<"Cards in Hand"<<endl;
	for(int i=0; i<PLAYERS; i++)
	{
        if(i==currentPlayer)
            cout<<">> ";
        else
            cout<<"   ";

        setColor(colors[i],BLACK);
        cout<<left<<setw(13)<<names[i];
        setColor(WHITE,BLACK);

        cout<<right<<setw(8)<<totals[i];
        cout<<setw(14)<<handSize[i]<<endl;
    }

    cout<<"=============================================="<<endl;
}

void showTopCard(int topCard, int deckSize, int pendingDraw, bool pendingSkip, int demandSuit)
{
  
    cout<<"Draw pile: "<<deckSize<<" cards"<<setw(22)<<"Top card:"<<endl;
	
    printCard(topCard, BRIGHT_WHITE);

    if(pendingDraw > 0)
    {
      if(pendingDraw== 5)
        cout<<"PENALTY: Play an Ace to pass it on, or press 0 to draw 5 cards."<<endl;
      else
        cout<<"PENALTY: Play a 2 to pass it on, or press 0 to draw "<<pendingDraw<<" cards."<<endl;
	}


    if(pendingSkip== true)
	{
    cout<<"SKIP: Play an 8 to pass it on, or press 0 to accept the skip."<<endl;
	}
	if ( demandSuit!= -1)
	{
		if(demandSuit== HEARTS)
		{
        cout<<"JACK DEMAND: Play a Heart, a Jack or 7";
        setColor(LIGHT_RED,BLACK);
        cout<<'H';
          setColor(WHITE,BLACK);
            cout<<", or press 0 to draw."<<endl;
          }
	   else     if(demandSuit== SPADES)
	    {
        cout<<"JACK DEMAND: Play a Spade, a Jack or 7"<<'S'<<", or press 0 to draw."<<endl;
		}
       else if(demandSuit== DIAMONDS)
       {
         cout<<"JACK DEMAND: Play a Diamond, a Jack or 7";
         setColor(LIGHT_RED,BLACK);
         cout<<'D';
          setColor(WHITE,BLACK);
            cout<<", or press 0 to draw."<<endl;
		}       
       else if(demandSuit== CLUBS)
	    {
        cout<<"JACK DEMAND: Play a Club, a Jack or 7"<<'C'<<", or press 0 to draw."<<endl;
		}
    }
}

void printHand(int hand[], int handSize, bool legal[])
{
	for(int start= 0; start< handSize; start+= 10)
	{
		
		
		int end;
        end=start+ 10;

        if(end> handSize)
        end= handSize;

        for(int i= start; i< end;i++)
        {
            if(legal[i]== true)
                setColor(LIGHT_GREEN,BLACK);
            else
                setColor(GREY, BLACK);

            cout<<" +-----+ ";
        }
        cout<<endl;

        for(int i= start; i< end;i++)
        {
            if(legal[i]== true)
                setColor(LIGHT_GREEN,BLACK);
            else
                setColor(GREY,BLACK);

            cout<<" | ";

            printValue(hand[i]);
            
            if (getSuit(hand[i])== HEARTS ||getSuit(hand[i])== DIAMONDS)
                setColor(LIGHT_RED, BLACK);

            printSuit(hand[i]);
            
            if (legal[i]== true)
                setColor(LIGHT_GREEN,BLACK);
            else
                setColor(GREY,BLACK);

            printPadding(hand[i]);

            cout<<" ";
        }

        cout<<endl;

        for(int i= start; i< end; i++)
        {
            if(legal[i]== true)
                setColor(LIGHT_GREEN,BLACK);
            else
                setColor(GREY,BLACK);
            cout<<" +-----+ ";
        }
        cout<<endl;

        setColor(WHITE, BLACK);

        for(int i= start; i< end;i++)
        {
            if(i + 1 < 10)
                cout<<"   ["<<i +1<<"]   ";
            else
                cout<<"  ["<<i +1<<"]   ";
        }

        cout<<endl;
	}
}

void showLeaderboard()
{
 cout<<"========================================"<<endl;
 cout<<"  "<<"LEADERBOARD"<<"   "<<"(lowest total is best)"<<endl;
 cout<<"========================================"<<endl;

 ifstream file("highscores.txt");
 if ( !file){
  cout<<"No scores yet."<<endl;
  cout<<"Press enter to return to main menu... "<<endl;
  cin.ignore(1000, '\n');
  cin.get();
  return;
 }
 
 cout<<left<<setw(10)<<"Rank"<<setw(15)<<"Name"<<"   "<<"Score"<<endl;
 cout<<left<<setw(10)<<"----"<<setw(15)<<"--------------"<<"   "<<"-----"<<endl;
 
 int rank=1;
 string name;
 int score;
 
 while ( rank<=10)
 {
 	
 	file>>name>>score;
 	
 if(file.fail())
    break;	
    
    cout<<setw(10)<<rank<<setw(15)<<name<<"   "<<score<<endl;
    
 	rank++;
    }

    if (rank == 1)
    {
        cout<<"No scores yet."<<endl;
    }
    
    file.close();
    cout<<"Press enter to return to main menu... "<<endl;
    cin.ignore(1000, '\n');
    cin.get();
}
    
void saveWinner( string winnerName, int winnerScore)
{
	int count=0;
	string names[11];
	int scores[11];
	
	 ifstream file("highscores.txt");
	 
	 while( count<10){
	 	file>>names[count]>>scores[count];
	 	
	 	if ( file.fail())
	 	 break;
	 	 
	 	 count++;
	 }
	 file.close();
	 
	 names[count]=winnerName;
	 scores[count]=winnerScore;
	 count++;
	 
	 for(int i=0;i<count-1;i++){

		    for(int j=i+1;j<count;j++){
		
              if(scores[i]>scores[j]){
	
    			int temp=scores[i];
				scores[i]=scores[j];
				scores[j]=temp;
				
				string tempnam=names[i];
				names[i]=names[j];
				names[j]=tempnam;
        		}
			  }
    	}
    ofstream savefile ("highscores.txt");
    if(!savefile.is_open())
      return;

      int total=count;

    if(total>10)
      total=10;

     for(int i=0;i<total;i++){
    savefile<<names[i]<<" "<<scores[i]<<endl;
	}
     savefile.close();
}

//---------------------------Play Game Function-------------------------------------

void playGame(bool vsComputer)
{
	string names[PLAYERS] = {};
	int colors[PLAYERS] = {};
	bool isComputer[PLAYERS] = {};
	int totals[PLAYERS] = {0, 0};                       // total points across rounds; 502 or more loses
	int roundNumber{1};
	int currentPlayer{0};
	bool matchOver{false};

	clearScreen();
	setupPlayers(names, colors, isComputer, vsComputer); // ask for player names, colors, and mode setup

	while (matchOver == false)
	{
		int deck[DECK_SIZE] = {};
		int deckSize{0};
		int discardPile[DECK_SIZE] = {};
		int discardSize{0};
		int hands[PLAYERS][MAX_HAND] = {};
		int handSize[PLAYERS] = {0, 0};                   // number of cards currently in each player's hand
		int pendingDraw{0};                              // extra cards to draw from a 2 or Ace of Spades
		bool pendingSkip{false};                         // true when an 8 skips the next player's turn
		int demandSuit{NO_DEMAND};                       // suit picked when a Jack is played, or -1 if none
		bool roundOver{false};

		createDeck(deck, deckSize);                      // put cards 0 to 51 into deck
		shuffleDeck(deck, deckSize);                     // shuffle the deck before dealing

		for (int card_number{0}; card_number < START_CARDS; card_number++) // deal 7 cards to each player one by one
		{
			for (int player_index{0}; player_index < PLAYERS; player_index++)
			{
				int dealt_card = drawCard(deck, deckSize, discardPile, discardSize);
				if (dealt_card != -1)
				{
					hands[player_index][handSize[player_index]] = dealt_card;
					handSize[player_index] = handSize[player_index] + 1;
				}
			}
		}

		int topCard = drawCard(deck, deckSize, discardPile, discardSize); // draw first card to start the table
		if (topCard != -1)
		{
			discardPile[discardSize] = topCard;
			discardSize = discardSize + 1;
		}

		currentPlayer = (roundNumber - 1) % PLAYERS;   // switch who starts each new round

		while (roundOver == false)
		{
			bool legal[MAX_HAND] = {};                   // true for cards in hand that can legally be played now
			for (int i{0}; i < handSize[currentPlayer]; i++)
			{
				legal[i] = isLegalCard(hands[currentPlayer][i], topCard, demandSuit, pendingDraw, pendingSkip);
			}

			clearScreen();
			showScoreboard(names, colors, totals, handSize, roundNumber, currentPlayer);
			showTopCard(topCard, deckSize, pendingDraw, pendingSkip, demandSuit);

			int chosen_move{0};                          // 0 means draw or accept; 1..handSize plays a card

			if (isComputer[currentPlayer] == true)
			{
				chosen_move = chooseComputerCard(hands[currentPlayer], handSize[currentPlayer], topCard, demandSuit, pendingDraw, pendingSkip);
				cout << names[currentPlayer] << " is taking a turn..." << endl;
				system("pause");
			}
			else
			{
				printHand(hands[currentPlayer], handSize[currentPlayer], legal);
				cout << "Enter 0 to draw/accept, or 1-" << handSize[currentPlayer] << " to play a card: ";
				cin >> chosen_move;

				while (cin.fail() || chosen_move < 0 || chosen_move > handSize[currentPlayer] || (chosen_move > 0 && legal[chosen_move - 1] == false))
				{
					if (cin.fail())
					{
						cin.clear();                     // reset cin after non-number input
						cin.ignore(1000, '\n');       // clear the rest of the bad input line
					}
					cout << "Invalid move. Enter 0 or a valid green card number: ";
					cin >> chosen_move;
				}
			}

			if (chosen_move == DRAW)
			{
				int cards_to_draw{1};                    // draw 1 card by default when there is no draw penalty
				if (pendingDraw > 0)
				{
					cards_to_draw = pendingDraw;         // draw all pending penalty cards if not countered
				}

				for (int draw_count{0}; draw_count < cards_to_draw; draw_count++)
				{
					if (handSize[currentPlayer] < MAX_HAND)
					{
						int drawn_card = drawCard(deck, deckSize, discardPile, discardSize);
						if (drawn_card != -1)
						{
							hands[currentPlayer][handSize[currentPlayer]] = drawn_card;
							handSize[currentPlayer] = handSize[currentPlayer] + 1;
						}
					}
				}

				pendingDraw = 0;                         // clear draw penalty after drawing
				pendingSkip = false;                     // clear skip after accepting it
				demandSuit = NO_DEMAND;                  // clear suit demand after drawing
				currentPlayer = (currentPlayer + 1) % PLAYERS; // move turn to the other player
			}
			else
			{
				int card_index = chosen_move - 1;        // convert 1-based choice to 0-based array index
				int played_card = hands[currentPlayer][card_index];

				for (int shift_index{card_index}; shift_index < handSize[currentPlayer] - 1; shift_index++) // shift cards left so there is no empty slot
				{
					hands[currentPlayer][shift_index] = hands[currentPlayer][shift_index + 1];
				}
				handSize[currentPlayer] = handSize[currentPlayer] - 1;

				topCard = played_card;                   // update top card to the card just played
				if (discardSize < DECK_SIZE)
				{
					discardPile[discardSize] = played_card;
					discardSize = discardSize + 1;
				}

				int chosen_suit{NO_DEMAND};
				if (played_card % 13 == JACK)            // playing a Jack lets the player choose the next suit
				{
					if (isComputer[currentPlayer] == true)
					{
						chosen_suit = chooseComputerSuit(hands[currentPlayer], handSize[currentPlayer]);
					}
					else
					{
						cout << "Choose suit (1=Spades, 2=Hearts, 3=Diamonds, 4=Clubs): ";
						int suit_choice = readChoice(1, 4);
						if (suit_choice == 1)
						{
							chosen_suit = SPADES;
						}
						else if (suit_choice == 2)
						{
							chosen_suit = HEARTS;
						}
						else if (suit_choice == 3)
						{
							chosen_suit = DIAMONDS;
						}
						else
						{
							chosen_suit = CLUBS;
						}
					}
				}

				applyCardEffect(played_card, chosen_suit, pendingDraw, pendingSkip, demandSuit); // apply special card effects

				if (handSize[currentPlayer] == 0 || played_card == SEVEN_OF_HEARTS) // no cards left or 7 of Hearts ends the round
				{
					roundOver = true;
				}
				else
				{
					currentPlayer = (currentPlayer + 1) % PLAYERS; // move turn to the next player
				}
			}
		}

		for (int player_index{0}; player_index < PLAYERS; player_index++) // add points from leftover cards to each player's total
		{
			int round_points{0};
			for (int card_index{0}; card_index < handSize[player_index]; card_index++)
			{
				round_points = round_points + getCardPoints(hands[player_index][card_index]);
			}
			totals[player_index] = totals[player_index] + round_points;
		}

		clearScreen();
		cout << "Round " << roundNumber << " finished!" << endl;
		for (int player_index{0}; player_index < PLAYERS; player_index++)
		{
			cout << names[player_index] << " total points: " << totals[player_index] << endl;
		}
		system("pause");

		if (totals[0] >= LIMIT || totals[1] >= LIMIT)    // end match once any player reaches 502 or more
		{
			matchOver = true;
		}
		else
		{
			roundNumber = roundNumber + 1;
		}
	}

	int winner_index{0};                                 // player with lower total wins when match ends
	if (totals[1] < totals[0])
	{
		winner_index = 1;
	}

	clearScreen();
	cout << "Match Over!" << endl;
	cout << "Winner: " << names[winner_index] << " with " << totals[winner_index] << " points." << endl;

	if (isComputer[winner_index] == false)               // save human winners to the leaderboard file
	{
		saveWinner(names[winner_index], totals[winner_index]);
	}

	system("pause");
}