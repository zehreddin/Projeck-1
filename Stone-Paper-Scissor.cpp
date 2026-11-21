#include<iostream>
#include<ctime>
using namespace std;

enum enGameResult
{
    win = 1,
    lose = 2,
    draw = 3
};

enum enGameChoice
{
    stone = 1,
    paper = 2,
    scissors = 3
};

struct stRoundInfo
{
    short RoundNumber;
    short RoundWinner;
    short ComputerChoice;
    short PlayerChoice;
};

struct stCountsAndInf
{
    short RoundsNumber = 0;
    short WinnerCount = 0;
    short LoseCount = 0;
    short DrawCount = 0;
    stRoundInfo RoundInfo[10];
};

int RandomNumber(int From, int To)
{
    return rand() % (To - From + 1) + From;
}

int ReadNumber(string Message, int From, int To)
{
    int Number;

    do
    {
        cout << Message << endl;
        cin >> Number;

    } while (Number < From || Number > To);

    return Number;
}

enGameChoice ConvertNumberToChoice(short Number)
{
    switch (Number)
    {
    case 1:
        return stone;

    case 2:
        return paper;

    case 3:
        return scissors;

    default:
        return stone;
    }
}

enGameResult GameConcepts(short ComputerChoice, short PlayerChoice)
{
    if (ComputerChoice == PlayerChoice)
        return draw;

    if (ConvertNumberToChoice(ComputerChoice) == stone &&
        ConvertNumberToChoice(PlayerChoice) == paper)
        return win;

    else if (ConvertNumberToChoice(ComputerChoice) == paper &&
        ConvertNumberToChoice(PlayerChoice) == scissors)
        return win;

    else if (ConvertNumberToChoice(ComputerChoice) == scissors &&
        ConvertNumberToChoice(PlayerChoice) == stone)
        return win;

    else
        return lose;
}

void UpdateGameCounts(stCountsAndInf& CountsAndInf, short RoundWinner)
{
    switch (RoundWinner)
    {
    case win:
        CountsAndInf.WinnerCount++;
        break;

    case lose:
        CountsAndInf.LoseCount++;
        break;

    case draw:
        CountsAndInf.DrawCount++;
        break;
    }
}

void PrintColorAndRoundResult(short RoundWinner)
{
    switch (RoundWinner)
    {
    case draw:
        cout << "No winner\n";
        system("color 6F");
        break;

    case win:
        cout << "Player\n";
        system("color 2F");
        break;

    case lose:
        cout << "Computer\n";
        system("color 4F");
        break;
    }
}

void PrintChoice(short PlayerOrComp)
{
    switch (PlayerOrComp)
    {
    case 1:
        cout << " Stone ";
        break;

    case 2:
        cout << " Paper ";
        break;

    case 3:
        cout << " Scissors ";
        break;
    }
}

void CalculateAndSaveRounds(stCountsAndInf& CountsAndInf, short RoundNumber)
{
    CountsAndInf.RoundInfo[RoundNumber].PlayerChoice =
        ReadNumber("Enter your choice: Stone(1), Paper(2), Scissors(3)", 1, 3);

    CountsAndInf.RoundInfo[RoundNumber].ComputerChoice =
        RandomNumber(1, 3);

    CountsAndInf.RoundInfo[RoundNumber].RoundNumber = RoundNumber + 1;

    CountsAndInf.RoundInfo[RoundNumber].RoundWinner =
        GameConcepts(
            CountsAndInf.RoundInfo[RoundNumber].ComputerChoice,
            CountsAndInf.RoundInfo[RoundNumber].PlayerChoice
        );

    UpdateGameCounts(
        CountsAndInf,
        CountsAndInf.RoundInfo[RoundNumber].RoundWinner
    );
}

void PrintRound(const stCountsAndInf& CountsAndInf, short RoundNumber)
{
    cout << "\n---------- Round "
        << CountsAndInf.RoundInfo[RoundNumber].RoundNumber
        << " ----------\n";

    cout << "\nPlayer choice   : ";
    PrintChoice(CountsAndInf.RoundInfo[RoundNumber].PlayerChoice);

    cout << "\nComputer choice : ";
    PrintChoice(CountsAndInf.RoundInfo[RoundNumber].ComputerChoice);

    cout << "\nRound winner    : ";

    PrintColorAndRoundResult(
        CountsAndInf.RoundInfo[RoundNumber].RoundWinner
    );

    cout << "\n------------------------------\n";
}

void StartAllRounds(stCountsAndInf& CountsAndInf)
{
    CountsAndInf.RoundsNumber =
        ReadNumber("How many rounds do you want? (1 - 10)", 1, 10);

    for (int i = 0; i < CountsAndInf.RoundsNumber; i++)
    {
        CalculateAndSaveRounds(CountsAndInf, i);
        PrintRound(CountsAndInf, i);
    }
}

void FinalWin(const stCountsAndInf& CountsAndInf)
{
    if (CountsAndInf.WinnerCount > CountsAndInf.LoseCount)
        cout << "Player winner\n";

    else if (CountsAndInf.WinnerCount < CountsAndInf.LoseCount)
        cout << "Computer winner\n";

    else
        cout << "No winner\n";
}

void GameOver(const stCountsAndInf& CountsAndInf)
{
    cout << "\n------------------------------------------------------------\n";
    cout << "\t\t+++ G a m e  O v e r +++\n";
    cout << "\n------------------------------------------------------------\n";

    cout << "\n-----------------------[Game Results]-----------------------\n";

    cout << "Game rounds          : " << CountsAndInf.RoundsNumber << endl;
    cout << "Player won time(s)   : " << CountsAndInf.WinnerCount << endl;
    cout << "Computer won time(s) : " << CountsAndInf.LoseCount << endl;
    cout << "Draw time(s)         : " << CountsAndInf.DrawCount << endl;

    cout << "Final winner         : ";
    FinalWin(CountsAndInf);

    cout << "\n------------------------------------------------------------\n";
}

void StartGame(stCountsAndInf& CountsAndInf)
{
    StartAllRounds(CountsAndInf);
}

void ClearScreen()
{
    system("cls");
    system("color 07");
}

void SearchForRound(const stCountsAndInf& CountsAndInf)
{
    int NumberToSearch = ReadNumber(
        "Enter the round number to search, or enter (0) to skip.",
        0,
        CountsAndInf.RoundsNumber
    );

    if (NumberToSearch == 0)
        return;

    PrintRound(CountsAndInf, NumberToSearch - 1);
}

bool AskToPlayAgain()
{
    char Answer;

    cout << "\nDo you want to play again? (Y/N)? ";
    cin >> Answer;

    return (Answer == 'Y' || Answer == 'y');
}

int main()
{
    srand((unsigned)time(NULL));

    do
    {
        ClearScreen();

        stCountsAndInf CountsAndInf;

        StartGame(CountsAndInf);

        GameOver(CountsAndInf);

        SearchForRound(CountsAndInf);

    } while (AskToPlayAgain());

    return 0;
}