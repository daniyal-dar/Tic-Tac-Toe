#include<iostream>
using namespace std;

// prototype
char** createGrid(int , int);
void initialize(char** , int , int);
void display(char** , int , int);
void plotingMark(char** , int, int, char);
void markToggel(char , char , char*);
char* shrink(char* , int);
void copy(char* , char*);
char* getPlayerName(char* , int);
char checkWin(char** , int , int , char , char);

int main()
{
	//-------------------------game setup-------------------------
	
	// players name and score declaration
	char mark1 = 'X' , mark2 = 'O' , mark = mark1;
	short score1 = 0 , score2 = 0 , draw = 0, initialSize = 20 , tableSize = 3;
	char* player1 = new char[initialSize];
	char* player2 = new char[initialSize];
	
	cout<<"Enter Player 1's name: ";
	player1 = getPlayerName(player1 , initialSize);
	cout<<"Enter Player 2's name: ";
	player2 = getPlayerName(player2 , initialSize);
	cout<<"Enter table size (e.g., 3 for 3*3): ";
	cin>>tableSize;
	system("cls");
	
	// creating game table
	const int rows = tableSize,  columns = tableSize;
	char** table = createGrid(rows , columns);
	// initialize table
	initialize(table , rows , columns);
	
	//-------------------------game loop-------------------------
	while(true)
	{	
		system("cls");
	
		// displaying info
		cout<<"Player 1: " <<player1 
			<<"\t Score " <<score1 <<":" <<draw <<":" <<score2 
			<< "\t Player 2: " <<player2 <<endl <<endl;
		// players turn indication
		if(mark == mark1)
			cout<<player1 <<"'s turn!" <<endl <<endl;
		else
			cout<<player2 <<"'s turn!" <<endl <<endl;
		// display table
		display(table , rows , columns);
		
		plotingMark(table, rows, columns, mark);
		markToggel(mark1 , mark2 , &mark);

		char result = checkWin(table , rows , columns , mark1 , mark2);
		if(result == mark1)
		{
			cout<<endl<<player1<<" wins!"<<endl<<endl;
			score1++;
			initialize(table , rows , columns);
			mark = mark1;
			system("pause");
		}
		else if(result == mark2)
		{
			cout<<endl<<player2<<" wins!"<<endl<<endl;
			score2++;
			initialize(table , rows , columns);
			mark = mark2;
			system("pause");
		}
		else if(result == 'D')
		{
			cout<<endl<<" Match Draw!"<<endl<<endl;
			draw++;
			initialize(table , rows , columns);
			system("pause");
		}
	}
		
		
	//--------------------------------------------------
	delete[] player1;
	delete[] player2;
	for(int r=0 ; r<rows ; r++)
		delete[] table[r];
	delete[]table;
	
	system("pause");
	return 0;
}

//	creating 2D array
char** createGrid(int rows , int columns)
{
	char** table = new char*[rows];
	for(int r=0 ; r<rows ; r++)
		table[r] = new char[columns];
	return table;	
}

//	intilazing 2D array with numbers
void initialize(char** table, int rows, int columns)
{
	char count = '1';
	for(int r=0 ; r<rows ; r++)
	{
		for(int c=0 ; c<columns ; c++)
		{
			table[r][c] = count;
			count++;
		}
	}
}

//	displaying 2D array
void display(char** table, int rows, int columns)
{
	for(int r=0 ; r<rows ; r++)
	{
		for(int c=0 ; c<columns ; c++)
		{
			if(c<columns && c>0)
				cout<<" | ";
			cout<<table[r][c];
		}
		cout<<endl;
		if(r<rows-1)
		{
			for(int i=0 ; i<columns ; i++)
				cout<<"---";
			cout<<endl;
		}
			
				
	}
	cout<<endl;
}

//	marking on 2D array
void plotingMark(char** table, int rows, int columns, char mark)
{
	char address = 0;
	bool ploted = false;
	
	while(!ploted)
	{
		cout<<"Choose a square number to place your mark: ";
		cin>>address;
		
		for(int r=0 ; r<rows ; r++)
		{
			for(int c=0 ; c<columns ; c++)
			{
				if(table[r][c] == address)
				{
					table[r][c] = mark;
					ploted = true;
				}		
			}
		}
		if(!ploted)
		{
			cout<<"Input error: Position occupied or out of range" <<endl;
			cin.clear();
			cin.ignore(1000, '\n');
		}
	}
	
}

//	sign/mark toggle
void markToggel(char mark1 , char mark2 , char* mark)
{
	if(*mark == mark1)
		*mark = mark2;
	else
		*mark = mark1;
}

//	copying array
void copy(char* oldArr , char* newArr)
{
	for(int i=0 ; oldArr[i]!='\0' ; i++)
	{
		newArr[i] = oldArr[i];
	}
}

//	shrinking array
char* shrink(char* Arr , int size)
{
	int arrLen = 0;
	for(int i=0 ; Arr[i]!='\0' ; i++)
		arrLen++;
	arrLen++; // for null
	
	char* newArr = new char[arrLen];
	copy(Arr , newArr);
	newArr[arrLen-1] = '\0';
	
	delete[]Arr;
	return newArr;
}

//	getting player names
char* getPlayerName(char* playerName, int size)
{
	while(true)
	{
		if(cin.getline(playerName , size))
			break;
		else
		{
			cout<<"Name too long or invalid input! \n\nEnter player name: ";
			cin.clear();
			cin.ignore(1000,'\n');
			
		}
	}
	playerName = shrink(playerName , size);
	return playerName;
}

// cheching weather any player wins or draw the match
char checkWin(char** table , int rows , int columns , char mark1 , char mark2)
{
    int rowsCheck[rows] = {0}, colsCheck[columns] = {0};
    int diag = 0, anti = 0;
    bool draw = true;  // assume draw until proven otherwise

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < columns; j++)
        {
            char c = table[i][j];
            if (c != mark1 && c != mark2)
			{
                // Found an empty or invalid cell, can't be a draw yet
                draw = false;
                continue;
            }

            int val = (c == mark1 ? +1 : -1);
            rowsCheck[i] += val;
            colsCheck[j] += val;
            if (i == j) diag += val;
            if (i + j == columns - 1)
				anti += val;
        }
    }

    // Check rows, columns, and diagonals for a win
    for (int i = 0; i < rows; i++)
	{
        if (rowsCheck[i] == columns || colsCheck[i] == rows)
            return mark1;
        if (rowsCheck[i] == -columns || colsCheck[i] == -rows)
            return mark2;
    }
    if (diag == rows || anti == rows)
        return mark1;
    if (diag == -rows || anti == -rows)
        return mark2;

    if (draw)
        return 'D';  // Board is full (no empty cells) and no one won

    return '\0';     // Game is still in progress
}
