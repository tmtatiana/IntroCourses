/* Tatiana Madeam
Yahtzee: Assignment 3
Professor Karin Markle
COP3223C
30 June 2024 */

// Include C libraries
#include <stdio.h>
#include <stdlib.h>     // needed for random function
#include <time.h>
#include <string.h>

// Create MACRO global constants with the define directive
//  to avoid compiler issues
#define ZERO 0
#define ONE 1
#define TWO 2
#define THREE 3
#define FOUR 4
#define FIVE 5
#define SIX 6
#define NAME 20
#define DICE 5
#define ROLLS 3
#define FALSE 0
#define TRUE 1

// Enumerations declared outside of function
enum scores {one, two, three, four, five, six,
             threekind, fourkind, fullhouse,
             smstr, lgstr, yahtzee, chance};

// Function prototypes
void welcomeScreen();
void playGame();
void displayEmptyCard();
//void displayDice();       the hardcoded die no longer used
//void displayRandomDice();   replace with initDice
int  rollDie();
void initDice();
void rollDice();
int selectDice();
void displayRoll();
int isValid();
void trimTrailing();

// Main function
int main()
{
    // call welcomeScreen
    welcomeScreen();

    // initialize random number generator prior to playGame
    // seed the random function
    srand((unsigned int) time(NULL));

    // call playGame
    playGame();

    // indicate successful run
    return 0;
}

// WelcomeScreen function
void welcomeScreen()
{
    // YAHTZEE banner
    printf ("\tY   Y    A    H   H TTTTT ZZZZZ EEEEE EEEEE\n");
    printf ("\t Y Y    A A   H   H   T      Z  E     E    \n");
    printf ("\t  Y    A   A  HHHHH   T     Z   EEE   EEE  \n");
    printf ("\t  Y   A  A  A H   H   T    Z    E     E    \n");
    printf ("\t  Y   A     A H   H   T   ZZZZZ EEEEE EEEEE\n");
    printf ("\n");

    // game rules
    printf ("YAHTZEE GAME RULES\n");
    printf ("\n");
    printf ("\t 1. Five six-sided dice.\n");
    printf ("\t 2. Players roll all five dice.\n");
    printf ("\t 3. Players can roll selected dice three times per turn.\n");
    printf ("\t 4. Player must score one of the 13 categories per turn.\n");
    printf ("\t 5. Players alternate turns.\n");
    printf ("\t 6. Game ends when all players score 13 categories.\n");
    printf ("\t 7. Player with the highest score wins!\n");
    printf ("\n");
}

// PlayGame Function
void playGame()
{
    // declare local variables
    // arrays inherently are pointers to index 0 of the array
    // character array is the same as a string for C
    char playerOne[NAME];
    char playerTwo[NAME];
    int currentPlayer = ONE;
    int loop = ZERO;
    int dice[DICE];
    int keep[DICE];

    // ask player 1 to write name and store in playerOne array
    printf("\nPlayer One, enter your name\n");
    scanf("%s", playerOne);

    // flush the buffer
    trimTrailing(playerOne);
    while (getchar() != '\n')
    {
        fflush(stdin);
    }

    // ask player 2 to write name and store in playerTwo array
    printf("Player Two, enter your name\n");
    scanf("%s", playerTwo);

    // flush the buffer
    trimTrailing(playerTwo);
    while (getchar() != '\n')
    {
        fflush(stdin);
    }

    // prompt players to play game
    printf("%s and %s let's play Yahtzee!\n", playerOne, playerTwo);

    while (loop < 2)
    {
        if (currentPlayer == ONE)
        {
            // prompt player that its their turn
            printf("%s it is your turn\n", playerOne);

            // call function displayEmptyCard
            displayEmptyCard();

            // call initDice
            initDice(dice);
            initDice(keep);

            // call function rollDice
            rollDice(dice, keep);

            // switch players
            currentPlayer = TWO;
        }
        else if (currentPlayer == TWO)
        {
            // prompt player that its their turn
            printf("\n%s it is your turn\n", playerTwo);

            // call function displayEmptyCard
            displayEmptyCard();

            // call initDice
            initDice(dice);
            initDice(keep);

            // call function rollDice
            rollDice(dice, keep);

            // switch players
            currentPlayer = ONE;
        }
        // INCREMENT LOOPING VARIABLE
        loop ++;
    }
}

// function displayEmptyCard shows a hardcoded version of a yahtzee card
void displayEmptyCard()
{
    printf ("|----------------------------------|\n");
    printf ("| UPPER SECTION  |  LOWER SECTION  |\n");
    printf ("|----------------------------------|\n");
    printf ("|----------------------------------|\n");
    printf ("| Aces   |       | 3 Kind  |       |\n");
    printf ("|----------------------------------|\n");
    printf ("| Twos   |       | 4 Kind  |       |\n");
    printf ("|----------------------------------|\n");
    printf ("| Three  |       | Full Hs |       |\n");
    printf ("|----------------------------------|\n");
    printf ("| Fours  |       | Sm Str  |       |\n");
    printf ("|----------------------------------|\n");
    printf ("| Fives  |       | Lg Str  |       |\n");
    printf ("|----------------------------------|\n");
    printf ("| Sixes  |       | Yahtzee |       |\n");
    printf ("|----------------------------------|\n");
    printf ("| Total  |       | Chance  |       |\n");
    printf ("|----------------------------------|\n");
    printf ("| Bonus  |       | Total   |       |\n");
    printf ("|----------------------------------|\n");
    printf ("|----------------------------------|\n");
    printf ("|             Game Total   |       |\n");
    printf ("|----------------------------------|\n");
    printf ("\n");
}

// Function rollDie
int rollDie()
{
    // initialize dieValue with random value from 1-6
    // scaling factor 6 shifted 1
    int dieValue = (rand() % 6) + 1;

    // return int dieValue and store in local variable in displayRandomDice
    return dieValue;
}

// initDice function
void initDice(int dice[DICE])
{
    int i;
    for (i=0; i<DICE; i++)
    {
        dice[i] = ZERO;
    }
}

// rollDice function
void rollDice(int dice[DICE], int keep[DICE])
{
    // initialize locals
    int roll = ZERO;
    int i;

    while (roll < ROLLS + 1)
    {
        if (roll == 0)
        {
            roll++;
            continue;
        }
        // output roll number
        printf("Roll %d\n", roll);

        // determine which dice are rerolled
        for (i=0; i<DICE; i++)
        {
            if (keep[i] == FALSE)
            {
                dice[i] = rollDie();
            }
        }
        //call displayRoll
        displayRoll(dice);

        // invalid dice output
        if (selectDice(dice, keep) == FALSE)
        {
            printf("Selected dice invalid, try again\n");
        }
        else
        {
            roll++;
        }
    }
}

// selectDice Function
int selectDice(int dice[DICE], int keep[DICE])
{
    char input [NAME];  // stores selected dice
    char data [NAME];   // stores copy of selected dice
    char * value;       // stores each “token” of user’s input
    int valid = FALSE;  // loop variable

    // prompt user to select which dice to keep
    printf("Select dice to keep, enter values %d", ONE);
    printf(" through %d with spaces between numbers\n", DICE);

    // store input with fgets
    fgets(input, NAME, stdin);

    // Remove any trailing spaces with trimTrailing
    trimTrailing(input);

    // copy string input into string data
    strcpy(data, input);

    // validate data array
    valid = isValid(data);
    if (valid == FALSE)
    {
        return FALSE;
    }
    // reset keep with each roll
    initDice(keep);

    // priming read
    // space separates the tokens
    value = strtok(input, " ");

    while (value != NULL)
    {
        // atoi ~> ascii to integer
        int number = atoi(value);

        // is number a selected die
        if (number > ZERO && number < SIX)
        {
            // update keep w user selected dice
            keep[number - 1] = TRUE;
            valid = TRUE;
        }
        // REEVALUATE VALUE
        // following strtok uses NULL to reference same argument
        value = strtok(NULL, " ");
    }
    return valid;
}

//trimTrailing function
void trimTrailing(char * str)
{
    // Set default index to invalid number
    int index = -1;

    // loop control variable
    int i = 0;

    // Find last index of non-white space character
    while(str[i] != '\0')
    {
        if(str[i] != ' ' && str[i] != '\t' && str[i] != '\n')
        {
            index = i;
        }
        i++;
    }
    // Mark next character to last non-white space character as NULL
    str[index + 1] = '\0';
}

// displayRoll function
void displayRoll(int dice[DICE])
{
    int face;
    // top of dice
    printf("+---+ +---+ +---+ +---+ +---+\n");

    // for loop outputting dice value from parameter array
    for (face = 0; face < DICE; face++)
    {
        if (face == 4) {
            printf("| %d |\n", dice[face]);
        } else {
            printf("| %d | ", dice[face]);
        }
    }
    // output bottom of dice
    printf("+---+ +---+ +---+ +---+ +---+\n");
}

// isValid function
int isValid(char data[NAME])
{
    // pointer to store "token" of users input
    char * value;
    // loop control variable
    int valid = FALSE;

    value = strtok(data, " ");

    while (value != NULL)
    {
        int number = atoi(value);

        // number determines valid's value
        if (number >= ONE && number <= FIVE)
        {
            valid = TRUE;
        } else
        {
            valid = FALSE;
            break;
        }
        value = strtok(NULL, " ");
    }
    return valid;
}

/*
Commenting out functions because they no longer fit
rubric requirements.

// Function displayDice shows five hardcoded dice
void displayDice()
{
    printf ("+---+ +---+ +---+ +---+ +---+\n");
    printf ("| 6 | | 3 | | 5 | | 2 | | 4 |\n");
    printf ("+---+ +---+ +---+ +---+ +---+\n");
}

// Function displayRandomDice
void displayRandomDice()
{
    // declare variables needed in function
    int roll;
    int die1;
    int die2;
    int die3;
    int die4;
    int die5;

    // for loop iterates per each roll
    for (roll = ZERO ; roll < ROLLS ; roll++)
    {
        // header denoting roll
        printf("Roll %d\n", roll+1);
        // rolling dice function calls
        die1 = rollDie();
        die2 = rollDie();
        die3 = rollDie();
        die4 = rollDie();
        die5 = rollDie();
        // outputting the dice results
        printf ("+---+ +---+ +---+ +---+ +---+\n");
        printf ("| %d | | %d | | %d | | %d | | %d |\n",
                  die1,  die2,  die3,  die4,  die5);
        printf ("+---+ +---+ +---+ +---+ +---+\n");
    }
}   */
