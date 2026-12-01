
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#define MAX_INPUT 100

// Function to take valid integer input
int getInput(int min, int max)
{
    char input[MAX_INPUT];
    char *endptr;
    long number;

    while (1)
    {
        printf("Enter your choice: ");

        if (fgets(input, sizeof(input), stdin) == NULL)
            return -1;

        // Check whether the input line was too long
        if (strchr(input, '\n') == NULL)
        {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
                /* Clear remaining characters */
            }
        }

        errno = 0;
        number = strtol(input, &endptr, 10);

        while (isspace((unsigned char)*endptr))
            endptr++;

        if (endptr == input || *endptr != '\0' ||
            errno == ERANGE || number < min || number > max)
        {
            printf("Invalid input! Enter a number between %d and %d.\n",
                   min, max);
        }
        else
        {
            return (int)number;
        }
    }
}

// Display game title
void showTitle(void)
{
    printf("\n");
    printf("====================================\n");
    printf("            NUMBER QUEST            \n");
    printf("       GUESS THE SECRET NUMBER      \n");
    printf("====================================\n");
}

// Display instructions
void showInstructions(void)
{
    printf("\n========== HOW TO PLAY ==========\n");
    printf("1. The computer generates a secret number.\n");
    printf("2. Guess the secret number correctly.\n");
    printf("3. You will receive Higher or Lower hints.\n");
    printf("4. Guess within the allowed attempts.\n");

    printf("\nDIFFICULTY LEVELS:\n");
    printf("Easy   : 1 to 50   | 10 attempts\n");
    printf("Medium : 1 to 100  | 7 attempts\n");
    printf("Hard   : 1 to 500  | 8 attempts\n");
    printf("=================================\n");
}

// Select difficulty
int selectDifficulty(int *maxNumber, int *maxAttempts, int *baseScore)
{
    int choice;

    printf("\nSELECT DIFFICULTY\n");
    printf("1. Easy\n");
    printf("2. Medium\n");
    printf("3. Hard\n");

    choice = getInput(1, 3);

    if (choice == -1)
        return 0;

    switch (choice)
    {
        case 1:
            *maxNumber = 50;
            *maxAttempts = 10;
            *baseScore = 100;
            break;

        case 2:
            *maxNumber = 100;
            *maxAttempts = 7;
            *baseScore = 200;
            break;

        case 3:
            *maxNumber = 500;
            *maxAttempts = 8;
            *baseScore = 300;
            break;
    }

    return 1;
}

// Play one round of the game
int playGame(int *bestScore)
{
    int maxNumber, maxAttempts, baseScore;
    int secretNumber, guess;
    int attempts = 0;
    int score;

    if (!selectDifficulty(&maxNumber, &maxAttempts, &baseScore))
        return 0;

    secretNumber = rand() % maxNumber + 1;

    printf("\n========== GAME STARTED ==========\n");
    printf("Guess a number between 1 and %d.\n", maxNumber);
    printf("You have %d attempts.\n", maxAttempts);

    while (attempts < maxAttempts)
    {
        printf("\nAttempts remaining: %d\n", maxAttempts - attempts);

        guess = getInput(1, maxNumber);

        if (guess == -1)
            return 0;

        attempts++;

        if (guess == secretNumber)
        {
            score = baseScore + (maxAttempts - attempts) * 10;

            printf("\nCONGRATULATIONS! YOU WON!\n");
            printf("Correct number: %d\n", secretNumber);
            printf("Attempts used: %d\n", attempts);
            printf("Your score: %d\n", score);

            if (score > *bestScore)
            {
                *bestScore = score;
                printf("NEW BEST SCORE!\n");
            }

            return 1;
        }
        else if (guess < secretNumber)
        {
            printf("Too LOW! Try a HIGHER number.\n");
        }
        else
        {
            printf("Too HIGH! Try a LOWER number.\n");
        }
    }

    printf("\nGAME OVER! You used all your attempts.\n");
    printf("The secret number was: %d\n", secretNumber);
    printf("Your score: 0\n");

    return 1;
}

// Main function
int main(void)
{
    int choice;
    int bestScore = 0;
    int status;

    srand((unsigned int)time(NULL));

    while (1)
    {
        showTitle();

        printf("\nMAIN MENU\n");
        printf("1. Start Game\n");
        printf("2. Instructions\n");
        printf("3. Exit\n");

        choice = getInput(1, 3);

        if (choice == -1)
            break;

        switch (choice)
        {
            case 1:
                status = playGame(&bestScore);

                if (status == 0)
                {
                    printf("\nThank you for playing Number Quest!\n");
                    return 0;
                }

                printf("\nBest score: %d\n", bestScore);
                break;

            case 2:
                showInstructions();
                break;

            case 3:
                printf("\nThank you for playing Number Quest!\n");
                printf("See you again!\n");
                return 0;
        }
    }

    printf("\nThank you for playing Number Quest!\n");

    return 0;
}
