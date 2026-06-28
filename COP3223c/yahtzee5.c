/* Tatiana Madeam
Yahtzee: Assignment 5
Professor Karin Markle
COP3223C
04 Aug 2024 */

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
#define FALSE 0
#define TRUE 1
#define COLS 2
#define ROLLS 3
#define DICE 5
#define CATEGORY 13
#define NAME 20
#define FULLHOUSE 25
#define SMALLSTR 30
#define BONUS 35
#define LARGESTR 40
#define YAHTZEE 50
#define ISBONUS 63

// structures before prototypes but after macros
typedef struct player {
    int playerNum;
    char playerName[NAME];
    int scoreCard[CATEGORY][COLS];
} Player;

// Enumerations declared outside of function
enum scores {one, two, three, four, five, six,
             threekind, fourkind, fullhouse,
             smstr, lgstr, yahtzee, chance};

// Function prototypes
void welcomeScreen();
void playGame();
void displayEmptyCard();
//void displayDice();           the hardcoded die no longer used
//void displayRandomDice();     replace with initDice
int  rollDie();
void initDice(); //exclude parameter references bc code would not run otherwise
void rollDice();
int selectDice();
void displayRoll();
int isValid();
void trimTrailing();
void initScorecard();
int selectCategory();
void updateScores();
void displayScoreCard();
void scoreUpper();
void scoreLowerKind();
void scoreFullHouse();
void scoreStraight();
void scoreYahtzee();
void scoreChance();
int compare();
int upperTotal();
int upperBonus();
int lowerTotal();
int grandTotal();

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
    struct player playerOne;
    struct player playerTwo;
    int currentPlayer = ONE;
    int loop = ZERO;
    int dice[DICE];
    int keep[DICE];

    // ask player 1 to write name and store in playerOne array
    printf("\nPlayer One, enter your name\n");
    scanf("%s", playerOne.playerName);

    // flush the buffer
    trimTrailing(playerOne);
    while (getchar() != '\n')
    {
        fflush(stdin);
    }

    // ask player 2 to write name and store in playerTwo array
    printf("Player Two, enter your name\n");
    scanf("%s", playerTwo.playerName);

    // flush the buffer
    trimTrailing(playerTwo);
    while (getchar() != '\n')
    {
        fflush(stdin);
    }

    // Set value for playerNum to the associated macros
    playerOne.playerNum = ONE;

    // Set value for playerNum to associated macros
    playerTwo.playerNum = TWO;

    // initialize both scorecards
    initScorecard(playerOne.scoreCard);
    initScorecard(playerTwo.scoreCard);

    // prompt players to play game
    printf("%s and %s let's play Yahtzee!\n",
           playerOne.playerName, playerTwo.playerName);

    while (loop < 26)
    {
        if (currentPlayer == playerOne.playerNum)
        {
            // prompt player that its their turn
            printf("%s it is your turn\n", playerOne.playerName);

            // call function displayEmptyCard
            //displayEmptyCard();
            // replace above with call to displayScorecard
            displayScoreCard(playerOne.scoreCard);

            // call initDice
            initDice(dice);
            initDice(keep);

            // call function rollDice
            rollDice(dice, keep);

            // initialize category to function call
            int category = selectCategory();

            // update scores
            updateScores(dice, playerOne.scoreCard, category);

            // call displayScorecard again
            displayScoreCard(playerOne.scoreCard);

            // switch players
            currentPlayer = playerTwo.playerNum;
        }
        else if (currentPlayer == playerTwo.playerNum)
        {
            // prompt player that its their turn
            printf("\n%s it is your turn\n", playerTwo.playerName);

            // call function displayEmptyCard
            //displayEmptyCard();
            // replace above with call to displayScorecard
            displayScoreCard(playerTwo.scoreCard);

            // call initDice
            initDice(dice);
            initDice(keep);

            // call function rollDice
            rollDice(dice, keep);

            // initialize category to function call
            int category = selectCategory();

            // update scores
            updateScores(dice, playerTwo.scoreCard, category);

            // call displayScorecard again
            displayScoreCard(playerTwo.scoreCard);

            // switch players
            currentPlayer = playerOne.playerNum;
        }
        // INCREMENT LOOPING VARIABLE
        loop++;
    }
}

// function displayEmptyCard shows a hardcoded version of yahtzee card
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
    int dieValue = (rand() % SIX) + ONE;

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
        if (face == FOUR) {
            printf("| %d |\n", dice[face]);
        } else {
            printf("| %d | ", dice[face]);
        }
    }
    // output bottom of dice
    printf("+---+ +---+ +---+ +---+ +---+\n");
    printf(" (1)   (2)   (3)   (4)   (5) \n");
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

// initScorecard function codes initial scorecard
void initScorecard(int card[CATEGORY][COLS])
{
    for (int row = 0; row < CATEGORY; row++)
    {
        for (int col = 0; col < COLS; col++)
        {
            // FIRST col should be set to range 0-12
            // use looping variable as value for array element
            if (col == ZERO)
            {
                card[row][col] = row;
            }
            // else set it to zero
            else
            {
                card[row][col] = ZERO;
            }
        }
    }
}

// selectCategory shows user a menu of options
int selectCategory()
{
    int select = ZERO;
    int valid = FALSE;

    // while valid is false
    while (!valid)
    {
        printf("\n\tSelect category for dice\n");
        printf("%d. Ones\n", one);
        printf("%d. Twos\n", two);
        printf("%d. Threes\n", three);
        printf("%d. Fours\n", four);
        printf("%d. Fives\n", five);
        printf("%d. Sixes\n", six);
        printf("%d. Three of a kind\n", threekind);
        printf("%d. Four of a kind\n", fourkind);
        printf("%d. Full house\n", fullhouse);
        printf("%d. Small straight\n", smstr);
        printf("%d. Large straight\n", lgstr);
        printf("%d. Yahtzee\n", yahtzee);
        printf("%d. Chance\n", chance);

        //store user menu selection in variable
        scanf("%d", &select);
        //clear buffer
        while (getchar() != '\n')
        {
            fflush(stdin);
        }

        // checking validity of selection
        if (select >= one && select <= chance)
        {
            valid = TRUE;
        }
        else
        {
            printf("Selection is invalid, enter value from %d to %d\n",
                   one, chance);
            valid = FALSE;
        }
    }
    return select;
}

// update score cards
void updateScores( int dice[DICE], int scoreCard[CATEGORY][COLS], int category )
{
    switch (category)
    {
    case one:
        printf("Scoring Ones...\n");
        scoreUpper(dice, scoreCard, category);
        break;

    case two:
        printf("Scoring Twos...\n");
        scoreUpper(dice, scoreCard, category);
        break;

    case three:
        printf("Scoring Threes...\n");
        scoreUpper(dice, scoreCard, category);
        break;

    case four:
        printf("Scoring Fours...\n");
        scoreUpper(dice, scoreCard, category);
        break;

    case five:
        printf("Scoring Fives...\n");
        scoreUpper(dice, scoreCard, category);
        break;

    case six:
        printf("Scoring Sixes...\n");
        scoreUpper(dice, scoreCard, category);
        break;

    case threekind:
        printf("Scoring Three of a kind...\n");
        scoreLowerKind(dice, scoreCard, category);
        break;

    case fourkind:
        printf("Scoring Four of a kind...\n");
        scoreLowerKind(dice, scoreCard, category);
        break;

    case fullhouse:
        printf("Scoring Full house...\n");
        scoreFullHouse(dice, scoreCard, category);
        break;

    case smstr:
        printf("Scoring Small Straight...\n");
        scoreStraight(dice, scoreCard, category);
        break;

    case lgstr:
        printf("Scoring Large Straight...\n");
        scoreStraight(dice, scoreCard, category);
        break;

    case yahtzee:
        printf("Scoring Yahtzee...\n");
        scoreYahtzee(dice, scoreCard, category);
        break;

    case chance:
        printf("Scoring Chance...\n");
        scoreChance(dice, scoreCard, category);
        break;
    }
}

// shows the yahtzee card with the scores
void displayScoreCard( int scoreCard[CATEGORY][COLS])
{
    printf ("|--------------------------------------|\n");
    printf ("|  UPPER SECTION   |   LOWER SECTION   |\n");
    printf ("|--------------------------------------|\n");
    printf ("|--------------------------------------|\n");
    printf ("| Aces   |   %3d   | 3 Kind  |   %3d   |\n",
            scoreCard[one][ONE], scoreCard[threekind][ONE]);
    printf ("|--------------------------------------|\n");
    printf ("| Twos   |   %3d   | 4 Kind  |   %3d   |\n",
            scoreCard[two][ONE], scoreCard[fourkind][ONE]);
    printf ("|--------------------------------------|\n");
    printf ("| Three  |   %3d   | Full Hs |   %3d   |\n",
            scoreCard[three][ONE], scoreCard[fullhouse][ONE]);
    printf ("|--------------------------------------|\n");
    printf ("| Fours  |   %3d   | Sm Str  |   %3d   |\n",
            scoreCard[four][ONE], scoreCard[smstr][ONE]);
    printf ("|--------------------------------------|\n");
    printf ("| Fives  |   %3d   | Lg Str  |   %3d   |\n",
            scoreCard[five][ONE], scoreCard[lgstr][ONE]);
    printf ("|--------------------------------------|\n");
    printf ("| Sixes  |   %3d   | Yahtzee |   %3d   |\n",
            scoreCard[six][ONE], scoreCard[yahtzee][ONE]);
    printf ("|--------------------------------------|\n");
    printf ("| Total  |   %3d   | Chance  |   %3d   |\n",
            upperTotal(scores), scoreCard[chance][ONE]);
    printf ("|--------------------------------------|\n");
    printf ("| Bonus  |   %3d   | Total   |   %3d   |\n",
            upperBonus(scores), lowerTotal(scores));
    printf ("|--------------------------------------|\n");
    printf ("|--------------------------------------|\n");
    printf ("|               Game Total   |   %3d   |\n",
            grandTotal(scores));
    printf ("|--------------------------------------|\n");
    printf ("\n");
}

// scored calculation -- scoreUpper
void scoreUpper(int dice[DICE], int scoreCard[CATEGORY][COLS], int category)
{
    int score = 0;

    // iterate through dice array to determine score
    for (int i=0; i<DICE; i++)
    {
        if ( dice[i] == (category + 1) )
        {
            score += dice[i];
        }
    }

    // updating score in official scoreCard array
    scoreCard[category][ONE] = score;
}

// scoring 3 and 4 kind
void scoreLowerKind(int dice[DICE], int scoreCard[CATEGORY][COLS], int category)
{
    // establishing locals
    int counts[6] = {0};
    int score = 0;

    // count how many of each die value are in dice array
    for (int d = 1; d <= SIX; d++)
    {
        counts[dice[d] - 1]++;
    }

    // sum up dice values
    for (int i=0; i<DICE; i++)
    {
        score += dice[i];
    }

    // iterate through each face of the die
    for (int face=0; face<SIX; face++)
    {
        if ((category == threekind) && (counts[face] >= THREE))
        {
            scoreCard[category][ONE] = score;
        }
        else if ((category == fourkind) && (counts[face] >= FOUR))
        {
            scoreCard[category][ONE] = score;
        }
    }
}

// scoring FULL HOUSE
void scoreFullHouse(int dice[DICE], int scoreCard[CATEGORY][COLS], int category)
{
    // establishing locals
    int triple = 0;
    int pair = 0;
    int counts[6] = {0};

    // count how many of each die value are in dice array
    for (int d = 1; d <= SIX; d++)
    {
        counts[dice[d] - 1]++;
    }

    // iterate through each face of the die
    for (int face=0; face<SIX; face++)
    {
        if (counts[face] == 3)
        {
            triple = TRUE;
        }

        // separate if statements
        if (counts[face] == 2)
        {
            pair = TRUE;
        }
    }

    if ((triple == TRUE) && (pair == TRUE))
    {
        scoreCard[category][ONE] = FULLHOUSE;
    }
}

// scoring straights
void scoreStraight(int dice[DICE], int scoreCard[CATEGORY][COLS], int category)
{
    // sorting array parameter
    qsort(dice, DICE, sizeof(int), compare);

    // declare some locals
    int unique[FIVE];
    int uniqueSize = 0;

    // remove duplicate values
    for (int i=0; i=DICE; i++)
    {
        if ((uniqueSize == 0) || (unique[uniqueSize-1] != dice[i]))
        {
            unique[uniqueSize++] = dice[i];
        }
    }

    // check for smstr
    if (category == smstr)
    {
        // traverse unique to test for smstr
        for (int die=0; die<(uniqueSize-4); die++)
        {
            if (unique[die] == ONE)
            {
                if ((unique[die+1] == TWO) &&
                    (unique[die+2] == THREE) &&
                    (unique[die+4] == FOUR))
                {
                    scoreCard[category][ONE] = SMALLSTR;
                }
                else
                {
                    continue;
                }
            }
            else if (unique[die] == 2)
            {
                if ((unique[die+1] == THREE) &&
                    (unique[die+2] == FOUR) &&
                    (unique[die+4] == FIVE))
                {
                    scoreCard[category][ONE] = SMALLSTR;
                }
                else
                {
                    continue;
                }
            }
            else if (unique[die] == 3)
            {
                if ((unique[die+1] == FOUR) &&
                    (unique[die+2] == FIVE) &&
                    (unique[die+4] == SIX))
                {
                    scoreCard[category][ONE] = SMALLSTR;
                }
                else
                {
                    continue;
                }
            }
        }
    }

    // test for lgstr
    if (category == lgstr)
    {
        if ((unique[ZERO] == ONE) && (unique[ONE] == TWO) &&
            (unique[TWO] == THREE) && (unique[THREE] == FOUR) &&
            (unique[FOUR] == FIVE))
        {
            scoreCard[category][ONE] = LARGESTR;
        }
        else if ((unique[ZERO] == TWO) && (unique[ONE] == THREE) &&
                 (unique[TWO] == FOUR) && (unique[THREE] == FIVE) &&
                 (unique[FOUR] == SIX))
        {
            scoreCard[category][ONE] = LARGESTR;
        }
    }
}

// scoring yahtzee
void scoreYahtzee(int dice[DICE], int scoreCard[CATEGORY][COLS], int category)
{
    // local variables
    int isYahtzee = TRUE;

    // go through array to verify yahtzee
    for (int die=1; die<DICE; die++)
    {
        if (dice[die] != dice[ZERO])
        {
            isYahtzee = FALSE;
        }
    }

    if (isYahtzee)
    {
        scoreCard[category][ONE] = YAHTZEE;
    }
}

// scoring chance
void scoreChance(int dice[DICE], int scoreCard[CATEGORY][COLS], int category)
{
    // needed locals
    int score = 0;

    for (int i=0; i<DICE; i++)
    {
        score += dice[i];
    }

    scoreCard[category][ONE] = score;
}

// total in upper section
int upperTotal(int scoreCard[CATEGORY][COLS])
{
    int total = 0;

    // iterate through first 6 categories
    for (int i=0; i<=SIX; i++)
    {
        total += scoreCard[i][ONE];
    }
    return total;
}

// total up the lower section
int lowerTotal(int scoreCard[CATEGORY][COLS])
{
    int total = 0;

    // iterate through last 7 categories
    for (int i=6; i<CATEGORY; i++)
    {
        total += scoreCard[i][ONE];
    }
    return total;
}

// calculate the upper bonus
int upperBonus(int scoreCard[CATEGORY][COLS])
{
    int total = 0;

    if ( upperTotal(scoreCard) >= ISBONUS )
    {
        total = BONUS;
    }
    return total;
}

// grand total
int grandTotal(int scoreCard[CATEGORY][COLS])
{
    int total = (upperTotal(scoreCard) + upperBonus(scoreCard) + lowerTotal(scoreCard));

    return total;
}

// Function to compare two integers for qsort
int compare(const void *a, const void *b)
{
    return (*(int *)a - *(int *)b);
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
