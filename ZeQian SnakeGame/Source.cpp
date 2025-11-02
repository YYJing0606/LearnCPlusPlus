#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <stdio.h>
#include <time.h>
#include <windows.h>
#include <stdlib.h>
#include <conio.h>
#include <graphics.h>
#include <string>
#define MY_BUFSIZE 1024 //The buffer size of the title of the console window
#define INITIALTIME 200
using namespace std;

// The state of the snake (up, down, left, right)
#define U 1 
#define D 2 
#define L 3 
#define R 4 

typedef struct Snake
{
	int x;							//Node x coordinates
	int y;							//Node y coordinates
	struct Snake* next;				//The next node of the snake body
}snake;

int score = 0, add = 0;				//Total scores and scores of food each time
int HighScore = 0;					//The highest score
int status;							//Snake's forward state
int sleeptime = INITIALTIME;		//The time interval of snake
int endgamestatus = 0;				//The end of the game: hit the wall, bite yourself, and take the initiative to exit the game

HANDLE hOut;						//Console sentence handle
snake* head, * food;				//Snake Head pointer, food pointer
snake* q;							//Poor pointer used when traversing snakes

void gotoxy(int x, int y);			//Set the cursor location
void color(int col);				//Change text color
void printsnake();					//Character painting, snake
void welcometogame();				//Start interface
void createMap();					//Draw a map
void scoreandtips();				//The score and tips on the right side of the game
void initsnake();					//Initialize the snake body (draw the snake body)
void createfood();					//Creating and attacking food randomly
bool biteself();					//Judging whether to bite yourself
void cantcrosswall();				//Determine whether to hit the wall
void speedup();						//Accelerate
void speeddown();					//Slow down
void snakemove();					//Control the direction of the snake
void keyboardControl();				//Control the keyboard button
void Lostdraw();					//The game end the interface
void endgame();						//The game ends
void choose();						//The choice after the game fails
void File_out();					//Read the highest score from the file
void File_in();						//Stock the highest score into the file
void explanation();					//Game description
HWND GetConsoleHwnd();				//Get the current handle

int main(void)
{
	// Set the window
	system("mode con cols=100 lines=30");
	SetWindowLongPtr(GetConsoleHwnd(), GWL_STYLE, WS_VISIBLE | WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_MAXIMIZEBOX);

	printsnake();
	welcometogame();
	File_out();
	keyboardControl();
	endgame();
}

// Set color
void color(int col)
{
	//Call the API to change the color of the control table
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), col);
}

//Change the font position
void gotoxy(int x, int y)
{
	COORD Position;
	Position.X = x;
	Position.Y = y;
	//Call the API to change the font position
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), Position);
}

// character painting, snake
void printsnake()
{
	color(6);								//Font color setting to yellow 

	gotoxy(32, 3);
	cout << "~~~~=_=~~~~\\\\ <------------What is it? SNAKE..";

	gotoxy(44, 4);
	cout << "\\\\";

	gotoxy(45, 5);
	cout << "\\\\";

	gotoxy(46, 6);
	cout << "\\\\";

	gotoxy(47, 7);
	cout << "\\\\";

	gotoxy(48, 8);
	cout << "===============================";

	gotoxy(49, 26);
	return;
}

//Start interface
void welcometogame()
{
	int choice;
	int x, y;
	int count1 = 0, count2 = 0;
	gotoxy(44, 15);
	color(11);
	cout << "SNAKE GAME";

	for (x = 20; x < 80; x++)
	{
		count2++;
		for (y = 17; y < 26; y++)
		{
			count1++;
			if (x == 20 || x == 79)
			{
				if (count1 % 2 == 0)
					color(9);
				else
					color(13);

				gotoxy(x, y);
				cout << "|";
			}

			if (y == 17 || y == 25)
			{

				if (count2 % 2 == 0)
					color(9);
				else
					color(13);

				gotoxy(x, y);
				cout << "-";
			}
		}
	}

	gotoxy(28, 19);
	color(13);
	cout << "1:Start Game";

	gotoxy(54, 19);
	cout << "2:Game Description";

	gotoxy(28, 23);
	cout << "3:Exit Game";

	gotoxy(38, 26);
	cout << "Please select[1 2 3]:[ ]\b\b";
	std::cin >> choice;

	switch (choice)
	{
	case 1:
		system("cls");
		createMap();
		initsnake();
		createfood();
		keyboardControl();
		break;

	case 2:
		explanation();
		break;

	case 3:  exit(0);          break;

	default:
		gotoxy(27, 28);
		color(12);
		cout << "Input error, please enter the number of 1 ~3!";
		_getch();
		system("cls");
		printsnake();
		welcometogame();
		break;
	};
	return;
}

// Print the square in the map
void createMap()
{
	int i, j;
	int count = 0;
	for (i = 0; i < 58; i += 2)
	{
		color(13);					//
		gotoxy(i, 0);
		std::cout << static_cast<char>(254u);
		gotoxy(i, 26);
		std::cout << static_cast<char>(254u);
	}

	for (i = 1; i < 26; i++)
	{
		color(13);					//
		gotoxy(0, i);
		std::cout << static_cast<char>(254u);
		gotoxy(56, i);
		std::cout << static_cast<char>(254u);
	}

	color(13);
	for (j = 1; j < 26; j += 2)
	{
		for (i = 2; i < 56; i += 4)
		{
			gotoxy(i, j);
			std::cout << static_cast<char>(254u);
			Sleep(2);				//Add point delay effect
		}
	}

	color(10);
	for (i = 2; i < 56; i += 4)
	{
		for (j = 2; j < 26; j += 2)
		{
			gotoxy(i, j);
			std::cout << static_cast<char>(254u);
			Sleep(2);				//Add point delay effect
		}
	}

	/*Finish*/

	color(3);
	for (i = 2; i < 56; i += 2)
	{
		for (j = 1; j < 26; j++)
		{
			gotoxy(i, j);
			std::cout << static_cast<char>(254u);
		}
		Sleep(10);					//Add point delay effect
	}
	return;
}

// The score and tips on the right side of the game
void scoreandtips()
{
	int i;
	//File_out();						//Read the highest
	gotoxy(64, 4);
	color(11);
	printf("History is the highest divided into : %d ", 1);

	gotoxy(64, 8);
	color(14);
	printf("Score: %D", 2);

	gotoxy(73, 11);
	color(13);
	cout << "Small Tips";

	gotoxy(60, 13);						//The first line 
	color(9);
	cout << "* ";
	for (i = 63; i < 104; i++)
	{
		if (i % 2 == 0)
			color(9);
		else
			color(13);
		cout << "-";
		gotoxy(i, 13);
	}
	gotoxy(103, 13);
	color(9);
	cout << " *";


	/*The following is the content of the two lines*/

	color(3);
	gotoxy(64, 15);
	std::cout << "Each food score: " << add << " marks";
	gotoxy(64, 17);
	cout << "Can't hit wall and bite yourself.";
	gotoxy(64, 19);
	cout << "Use ↑ ↓ ← → control movement of snake";
	gotoxy(64, 21);
	cout << "F1: Acceleration, F2: Deceleration";
	gotoxy(64, 23);
	cout << "Spacebar: Pause the game";
	gotoxy(64, 25);
	cout << "Esc: Stop the game";


	gotoxy(60, 27);						//The second line 
	color(13);
	printf("* ");
	for (i = 63; i < 104; i++)
	{
		if (i % 2 == 0)
			color(9);
		else
			color(13);
		printf("-");
		gotoxy(i, 27);
	}
	gotoxy(103, 27);
	color(13);
	printf(" *");
	return;
}

//Read the highest score from the file
void File_out()
{
	FILE* fp = NULL;
	fp = fopen("snake.data", "r+");
	if (fp == NULL)						//Judging whether the file is opened successfully, failure is prompt and exit the game
	{
		MessageBoxA(NULL, "Data file read / write failure,Please press OK to exit", "Greedy_snake", MB_OK | MB_ICONERROR);
		exit(1);
	}
	fscanf(fp, "%d", &HighScore);		//Read data
	fclose(fp);							//Close the file
}

//Initialize snake body
void initsnake()
{
	snake* tail;
	int i;
	tail = (snake*)malloc(sizeof(snake));       //This is the snake tail starting from the snake tail (the last generation of the linked list), use the head to insert method, and set x, y to set the start position as the starting position.

	tail->x = 24;					//The initialization position is 24,5
	tail->y = 5;
	tail->next = NULL;

	for (i = 0; i <= 4; i++)		//Set the length of the snake body: 5
	{
		head = (snake*)malloc(sizeof(snake));
		head->next = tail;			//The next position of the snake head is the snake tail

		head->x = 24 + 2 * i;		//Set the location of the snake head
		head->y = 5;

		tail = head;				//The snake head becomes a snake tail, and then repeats the cycle (maybe a bit around, the painting is understood)
	}

	while (tail != NULL)
	{

		color(14);
		gotoxy(tail->x, tail->y);
		std::cout << static_cast<char>(254u);			//Snake body use ■ Represents
		tail = tail->next;			//Snake body output a little bit, and always output to the snake tail
	}
	return;
}

//Randomly generate food
void createfood()
{
	snake* food_1 = NULL;

	food_1 = (snake*)malloc(sizeof(snake));

	food_1->x = 1;
	food_1->y = 0;
	food_1->next = NULL;

	srand((unsigned)time(NULL));				//Initialize the random number 

	//food_1->x = rand() % 52 + 2;

	while ((food_1->x % 2) != 0)
	{
		food_1->x = rand() % 52 + 2;          //The X coordinate of food (52 is the X coordinate of the second column on the right side, +2 is because it prevents appearing on the border)
	}

	food_1->y = rand() % 24 + 1;               //The Y coordinate of food (why % 24 and +1 are the same as above)

	q = head;

	while (q->next == NULL)                    //!!!!!!!!!!!!!!!!!!!!!!!!!1
	{
		if (q->x == food_1->x && q->y == food_1->y)
		{
			free(food_1);				//If the snake and food are overlapping, the food pointer is released

			createfood();				//Create food again
		}
		q = q->next;
	}
	gotoxy(food_1->x, food_1->y);		//Set the food location

	food = food_1;
	color(12);
	cout << static_cast<char>(233u);						//Output food with red colour

	return;
}

//Judging whether to bite yourself
bool biteself()
{
	snake* self;					//Self is a node on the snake (node ​​except the snake body)
	self = head->next;

	while (self != NULL)			//Judging whether the snake head is the same as the snake body, the same is to bite yourself, and return to True if you bite yourself
	{
		if (self->x == head->x && self->y == head->y)
			return true;
		self = self->next;
	}
	return false;
}

//Judging whether to hit the wall
void cantcrosswall()
{
	if (head->x == 0 || head->x == 56 || head->y == 0 || head->y == 26)		//Decate whether to hit the wall
	{
		endgamestatus = 1;			//One situation of the game, endgamestatus is equal to 1 as a failure interface
		endgame();
	}
}

//Accelerate
void speedup()
{
	if (sleeptime >= 50)			//If the time is greater than or equal to 50 execution, the code below
	{
		sleeptime += 10;			//Time interval reduction 10
		add += 2;					//The score of the food you eat is plus 2
	}
}

//Slow down
void speeddown()
{
	if (sleeptime < 350)			//If the time is greater than or equal to 50 execution, the code below
	{
		sleeptime += 30;			//Time interval reduces 10
		add += 2;					//The score of the food you eat is plus 2
		if (sleeptime == 350)
		{
			add = 1;				//Guaranteed the minimum points to 1 point
		}
	}
}

//The direction of the snake's movement
void snakemove()
{
	snake* nexthead;

	cantcrosswall();
	nexthead = (snake*)malloc(sizeof(snake));

	if (status == U)			//Move upward
	{
		nexthead->x = head->x;
		nexthead->y = head->y - 1;

		nexthead->next = head;
		head = nexthead;
		q = head;				//Point to the linked list and prepare to traverse the linked list

		if (nexthead->x == food->x && nexthead->y == food->y)		//If you encounter food
		{
			color(14);
			while (q != NULL)			//Print the snake body
			{
				gotoxy(q->x, q->y);
				std::cout << static_cast<char>(254u);
				q = q->next;
			}
			score += add;				//Add points after eating food
			speedup();					//And increase speed
			createfood();				//Create one after eating food
		}
		else           //If you don't encounter food
		{
			color(14);
			while (q->next->next != NULL)		//Add one to the front after moving forward, and then reduce the post-movement n-1 grid in front of the snake. 
			{
				gotoxy(q->x, q->y);
				std::cout << static_cast<char>(254u);
				q = q->next;
			}
			color(3);
			gotoxy(q->x, q->y);
			std::cout << static_cast<char>(254u);		//Draw the last snake body grid
			free(q->next);								//Release the original last snake body grid
			q->next = NULL;
		}
	}

	if (status == D)		//Move downward
	{
		nexthead->x = head->x;
		nexthead->y = head->y + 1;

		nexthead->next = head;
		head = nexthead;
		q = head;				//Point to the linked list and prepare to traverse the linked list

		if (nexthead->x == food->x && nexthead->y == food->y)		//If you encounter food
		{
			color(14);
			while (q != NULL)			//Print the snake body
			{
				gotoxy(q->x, q->y);
				std::cout << static_cast<char>(254u);
				q = q->next;
			}
			score += add;				//Add points after eating food
			speedup();					//And increase speed
			createfood();				//Create one after eating food
		}
		else           //If you don't encounter food
		{
			color(14);
			while (q->next->next != NULL)		//Add one to the front after moving forward, and then reduce the post-movement n-1 grid in front of the snake. 
			{
				gotoxy(q->x, q->y);
				std::cout << static_cast<char>(254u);
				q = q->next;
			}
			color(3);
			gotoxy(q->x, q->y);
			std::cout << static_cast<char>(254u);		//Draw the last snake body grid
			free(q->next);								//Release the original last snake body grid
			q->next = NULL;
		}
	}

	if (status == L)		//Move left
	{
		nexthead->x = head->x - 2;
		nexthead->y = head->y;

		nexthead->next = head;
		head = nexthead;
		q = head;				//Point to the linked list and prepare to traverse the linked list

		if (nexthead->x == food->x && nexthead->y == food->y)		//If you encounter food
		{
			color(14);
			while (q != NULL)			//Print the snake body
			{
				gotoxy(q->x, q->y);
				std::cout << static_cast<char>(254u);
				q = q->next;
			}
			score += add;				//Add points after eating food
			speedup();					//And increase speed
			createfood();				//Create one after eating food
		}
		else           //If you don't encounter food
		{
			color(14);
			while (q->next->next != NULL)		//Add one to the front after moving forward, and then reduce the post-movement n-1 grid in front of the snake. 
			{
				gotoxy(q->x, q->y);
				std::cout << static_cast<char>(254u);
				q = q->next;
			}
			color(3);
			gotoxy(q->x, q->y);
			std::cout << static_cast<char>(254u);		//Draw the last snake body grid
			free(q->next);								//Release the original last snake body grid
			q->next = NULL;
		}
	}

	if (status == R)		//Move right
	{
		nexthead->x = head->x + 2;
		nexthead->y = head->y;

		nexthead->next = head;
		head = nexthead;
		q = head;				//Point to the linked list and prepare to traverse the linked list

		if (nexthead->x == food->x && nexthead->y == food->y)		//If you encounter food
		{
			color(14);
			while (q != NULL)			//Print the snake body
			{
				gotoxy(q->x, q->y);
				std::cout << static_cast<char>(254u);
				q = q->next;
			}
			score += add;				//Add points after eating food
			speedup();					//And increase speed
			createfood();				//Create one after eating food
		}
		else           //If you don't encounter food
		{
			color(14);
			while (q->next->next != NULL)		//Add one to the front after moving forward, and then reduce the post-movement n-1 grid in front of the snake. 
			{
				gotoxy(q->x, q->y);
				std::cout << static_cast<char>(254u);
				q = q->next;
			}
			color(3);
			gotoxy(q->x, q->y);
			std::cout << static_cast<char>(254u);		//Draw the last snake body grid
			free(q->next);								//Release the original last snake body grid
			q->next = NULL;
		}
	}

	if (biteself() == true)			//Determine whether to bite yourself
	{
		endgamestatus = 2;
		endgame();
	}
	return;
}

//Control the keyboard button
void keyboardControl()
{
	status = R;			//move right

	while (1)
	{
		scoreandtips();			//Small prompts and scores on the right of the game

		//GetasynckeyState function is used to determine the state of specified the false key when calling

		if (GetAsyncKeyState(VK_UP) && status != D)			//If you press the key other than the down key, move up
			status = U;
		else if (GetAsyncKeyState(VK_DOWN) && status != U)	//If you press the key other than the up key, move down
			status = D;
		else if (GetAsyncKeyState(VK_LEFT) && status != R)	//If you press something other than the right key, move to the left
			status = L;
		else if (GetAsyncKeyState(VK_RIGHT) && status != L)	//If you press something other than the left button, move to the right
			status = R;

		if (GetAsyncKeyState(VK_SPACE))			//Press space bar to pause
		{
			while (1)
			{
				Sleep(300);
				if (GetAsyncKeyState(VK_SPACE))		//Press space bar to continue
					break;
			}
		}
		else if (GetAsyncKeyState(VK_ESCAPE))		//Press the ESC key to turn to the end interface
		{
			endgamestatus = 3;
			break;
		}
		else if (GetAsyncKeyState(VK_F1))			//F1 Acceleration
			speedup();
		else if (GetAsyncKeyState(VK_F2))			//F2 Slow down
			speeddown();

		Sleep(sleeptime);            //Moving speed
		snakemove();                 //Continue to move when not pressing these keys
	}
	return;
}

//Failure interface
void Lostdraw()
{
	int i;
	system("cls");

	//five-pointed star on four corners
	color(13);
	gotoxy(4, 6);
	cout << "*";
	gotoxy(96, 6);
	cout << "*";
	gotoxy(4, 29);
	cout << "*";
	gotoxy(96, 29);
	cout << "*";

	//Print the four sides of the border
	for (i = 6; i < 96; i++)
	{
		if (i % 2 == 0)
			color(3);
		else
			color(13);

		gotoxy(i, 6);
		cout << "-";
		gotoxy(i, 29);
		cout << "-";
	}

	for (i = 7; i < 29; i++)
	{
		if (i % 2 == 0)
			color(3);
		else
			color(13);
		gotoxy(4, i);
		cout << "|";
		gotoxy(97, i);
		cout << "|";
	}

	//Decoration on the printing border
	color(14);
	gotoxy(30, 6);
	cout << "o00o";
	gotoxy(71, 6);
	cout << "o00o";

	gotoxy(48, 5);
	color(14);
	cout << "< @ @ >";

	gotoxy(50, 6);
	color(3);
	cout << "《_》";

	gotoxy(47, 29);
	color(13);
	cout << "******";
	return;
}

//End the game
void endgame()
{
	system("cls");
	if (endgamestatus == 1)
	{
		Lostdraw();
		gotoxy(32.5, 9);
		color(12);
		cout << "Sorry, you hit the wall, the game is over!";
	}
	else if (endgamestatus == 2)
	{
		Lostdraw();
		gotoxy(32.5, 9);
		color(14);
		cout << "Sorry, you bite yourself, the game is over!";
	}
	else if (endgamestatus == 3)
	{
		Lostdraw();
		gotoxy(40, 9);
		color(14);
		cout << "You have ended the game.";
	}

	gotoxy(42, 12);
	color(13);
	printf("Your score is: %d", score);
	if (score >= HighScore)
	{
		color(10);
		gotoxy(14, 16);
		cout << "A new record! The highest score has been refreshed by you, it is awesome!";
		File_in();
	}
	else
	{
		color(10);
		gotoxy(14, 16);
		cout << "Keep up the hard work, you are only " << HighScore - score << " away from the highest score~";
	}
	choose();
	return;
}

//Write the highest score into the file
void File_in()
{
	FILE* fp;
	fp = fopen("snake.data", "w+");		//Open file for writing only
	fprintf(fp, "%d", score);			//Read the highest score from the file and write it into score
	fclose(fp);							//Close file
}

//The option under the border
void choose()
{
	int n;
	gotoxy(37.5, 22);
	color(10);
	printf("I want to play again------1");
	gotoxy(36.5, 24);
	printf("No more playing, quit------2");

label:
	gotoxy(46, 26);
	color(13);
	printf("Select：[ ]\b\b\b");
	scanf("%d", &n);
	switch (n)
	{
	case 1:
		system("cls");
		score = 0;						//The score is initialized to 0
		sleeptime = INITIALTIME;		//The speed is initialized to 0
		add = 10;						//Food score is initialized to 10
		printsnake();					//Return to the welcome interface
		welcometogame();

	case 2:
		exit(0);
		break;
	default:
		gotoxy(35, 28);
		color(12);
		printf("※※You entered incorrectly, please re-enter※※");
		system("pause > nul");
		endgame();
		choose();						//Branch options under the border
		goto label;
		break;
	}
	return;
}

//Game description
void explanation()
{
	int i, j = 1;
	system("cls");
	gotoxy(52, 4);
	cout << "Game Description";
	color(2);
	for (i = 6; i <= 26; i++)
	{
		for (j = 20; j <= 98; j++)
		{
			gotoxy(j, i);
			if (i == 6 || i == 26)
			{
				if (i % 2 == 0)
					color(3);
				else
					color(13);
				cout << "=";
			}
			else if (j == 20 || j == 98)
			{
				if (i % 2 == 0)
					color(3);
				else
					color(13);
				cout << "||";
			}
		}
	}

	color(13);
	gotoxy(20, 6);
	cout << "**";
	gotoxy(20, 26);
	cout << "**";

	color(13);
	gotoxy(98, 6);
	cout << "**";
	gotoxy(98, 26);
	cout << "**";

	color(3);
	gotoxy(30, 8);
	cout << "Tips 1: Don't hit wall, don't bite yourself";

	color(10);
	gotoxy(30, 11);
	cout << "Tips 2: Use ↑, ↓, ←, → control movement of snake separately";

	color(13);
	gotoxy(30, 14);
	cout << "Tips 3: F1 is acceleration, F2 is a slowdown";

	color(14);
	gotoxy(30, 17);
	cout << "Tips 4: Press the space bar to pause the game\n\t\t\t\t      Press again to continue the game";

	color(4);
	gotoxy(30, 21);
	cout << "Tips 5: ESC key exit the game";

	color(1);
	gotoxy(30, 24);
	cout << "Tips 6: You need to clean up your own waste";

	_getch();				//Press any key to return to the main interface

	system("cls");
	printsnake();
	welcometogame();
}

HWND GetConsoleHwnd()			//Get the window handle
{
	HWND hwndFound;							//The last handle obtained
	WCHAR pszNewWindowTitle[MY_BUFSIZE];	//Window title
	WCHAR pszOldWindowTitle[MY_BUFSIZE];	//The old handle


	//Get the current window title.

	GetConsoleTitle(pszOldWindowTitle, MY_BUFSIZE);

	//Set the unique window name.

	char szStr[MY_BUFSIZE];

	sprintf(szStr, "%d%d", GetTickCount(), GetCurrentProcessId());		//Used here for compatibility with the following MessagrBox

	memset(pszNewWindowTitle, 0, sizeof(pszNewWindowTitle));
	MultiByteToWideChar(CP_ACP, 0, szStr, strlen(szStr) + 1, pszNewWindowTitle, sizeof(pszNewWindowTitle) / sizeof(pszNewWindowTitle[0]));

	//Change the current window title
	SetConsoleTitle(pszNewWindowTitle);

	//Make sure the title of the window is updated
	Sleep(40);

	//Find the new window title
	hwndFound = FindWindow(NULL, pszNewWindowTitle);

	//Restore the original window title
	SetConsoleTitle(pszOldWindowTitle);

	return(hwndFound);			//Return the handle
}