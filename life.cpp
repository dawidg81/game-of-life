#include <windows.h>
#include <iostream>
#include <cstdlib>

using namespace std;

const int size = 40;

void display(int tab[size][size])
{
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            if (tab[i][j] == 0)
            {
                cout << ".";
            }
            else
            {
                cout << "#";
            }
        }
        cout << endl;
    }
}

int count_neighbors(int tab[size][size], int i, int j)
{
    int neighbors = 0;

    int top;
    int middleRow;
    int bottom;

    int left;
    int middleColumn;
    int right;

    // first row
    if (i == 0)
    {
        top = size - 1;
        middleRow = 0;
        bottom = 1;
    }

    // last row
    else if (i == size - 1)
    {
        top = size - 2;
        middleRow = size - 1;
        bottom = 0;
    }

    else
    {
        top = i - 1;
        middleRow = i;
        bottom = i + 1;
    }

    // first column
    if (j == 0)
    {
        left = size - 1;
        middleColumn = 0;
        right = 1;
    }

    // last column
    else if (j == size - 1)
    {
        left = size - 2;
        middleColumn = size - 1;
        right = 0;
    }

    else
    {
        left = j - 1;
        middleColumn = j;
        right = j + 1;
    }

    neighbors += tab[top][left];
    neighbors += tab[middleRow][left];
    neighbors += tab[bottom][left];
    neighbors += tab[top][middleColumn];
    neighbors += tab[bottom][middleColumn];
    neighbors += tab[top][right];
    neighbors += tab[middleRow][right];
    neighbors += tab[bottom][right];

    return neighbors;
}

void generation(int tab[size][size])
{
    int new_tab[size][size] = {0};

    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            int neighbors = count_neighbors(tab, i, j);

            if (tab[i][j] == 1 && neighbors < 2)
            {
                new_tab[i][j] = 0;
            }
            else if (tab[i][j] == 1 && neighbors > 3)
            {
                new_tab[i][j] = 0;
            }
            else if (tab[i][j] == 1)
            {
                new_tab[i][j] = 1;
            }
            else if (tab[i][j] == 0 && neighbors == 3)
            {
                new_tab[i][j] = 1;
            }
        }
    }

    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            tab[i][j] = new_tab[i][j];
        }
    }
}

int count_generation(int tab[size][size])
{
    int populationSize = 0;
    for(int i = 0; i < size; i++){
        for(int j = 0; j < size; j++){
            populationSize += tab[i][j];
        }
    }
    return populationSize;
}

int change_color(int color){
	if(color == 0){
		system("Color 71");
	} else if(color == 1){
		system("Color 72");
	} else if(color == 2){
		system("Color 73");
	} else if(color == 3){
		system("Color 70");
	}
}

void addPopulation(int tab[size][size], int amount){
	for(int i = 0; i < amount; i++){
		tab[rand() % size][rand() % size] = 1;
	}
}

void play_sound(int populationSize){
	Beep(populationSize, 500);
}

int main()
{
    int board[size][size] = {0};
    int populationNum = 0;
    int generationNum = 0;
    int choice;

    board[9][8] = 1;
    board[9][10] = 1;
    board[10][10] = 1;
    board[10][9] = 1;
    board[11][9] = 1;

    /*
    cout << count_neighbors(board, 9, 8) << endl;
    cout << count_neighbors(board, 9, 10) << endl;
    cout << count_neighbors(board, 10, 10) << endl;
    cout << count_neighbors(board, 10, 9) << endl;
    cout << count_neighbors(board, 11, 9) << endl;
    */

    while(true)
    {
        // printf("\033[H\033[J");
	bool error;

        system("cls");
        
	generationNum++;
        populationNum = count_generation(board);

        cout << "Generacja: " << generationNum << " " << "Populacja: " << populationNum << endl;
        
	display(board);
        
	cout << endl << endl;
        cout << "Menu\n";
        cout << "[1] Kolejne pokolenie ";
	cout << "[2] Zakoncz symulacje ";
	cout << "[3] Zmien kolor ";
	cout << "[4] Dodaj populacje ";
	cout << "[5] Odtworz dzwiek ";
	cout << "[6] Automatyczny rozwoj ";

	if(error){
		cout << "Nieznane polecenie.\n";
	}
        
	// generation(board);
        // cout << "ENTER" << endl;
        // getchar();

	cout << "\nWybor: ";
	cin >> choice;

	error = false;

	bool inLoop = true;
	int delay = 4;

	switch(choice){
		case 1:
			generation(board);
			break;
		case 2:
			system("Color 07");
			exit(0);
			break;
		case 3:
			change_color(rand() % 4);
			break;
		case 4:
			int amount;
			cout << "Ile dodac? ";
			cin >> amount;
			addPopulation(board, amount);
			break;
		case 5:
			play_sound(populationNum);
			break;
		case 6:	
			while(inLoop){
				system("cls");
				generationNum++;
				populationNum = count_generation(board);
				cout << "Gen: " << generationNum << " " << "Pop: " << populationNum << endl;
				display(board);
				generation(board);
				Sleep(delay);
			}
			break;
		default:
			error = true;
	}
    }

    return 0;
}
