/*
 * NUMBER QUEST - A beginner-friendly console game in C
 * Programming Fundamentals project
 *
 * Student: Muhammad Arsal
 * Roll No: 26FA-024-CS
 * Program: BS Computer Science, Semester 1
 *
 * How to compile:
 *   gcc game.c -o number_quest
 *
 * How to run:
 *   ./number_quest        (Linux / macOS)
 *   number_quest.exe      (Windows, from Command Prompt or terminal)
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* Reads a whole number and keeps asking if the input is not an integer. */
int getInteger(const char *prompt)
{
    char input[100];
    int number;
    char extraCharacter;

    while (1)
    {
        printf("%s", prompt);

        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            printf("\nInput ended. Goodbye!\n");
            exit(0);
        }

        /* The extra character check rejects input such as 12abc. */
        if (sscanf(input, "%d %c", &number, &extraCharacter) == 1)
        {
            return number;
        }

        printf("Please enter a valid whole number.\n");
    }
}

/* Displays the main menu. */
void showMenu(void)
{
    printf("\n====================================\n");
    printf("          NUMBER QUEST\n");
    printf("====================================\n");
    printf("1. Start Game\n");
    printf("2. How to Play\n");
    printf("3. Exit\n");
    printf("------------------------------------\n");
}

/* Explains the rules before the player starts. */
void showInstructions(void)
{
    printf("\n------------- HOW TO PLAY -------------\n");
    printf("The computer selects a secret number.\n");
    printf("Your task is to guess that number.\n");
    printf("After each guess, you get a hint:\n");
    printf("  - Too low: try a higher number.\n");
    printf("  - Too high: try a lower number.\n");
    printf("You have a limited number of attempts.\n");
    printf("Correct guesses earn points. Fewer guesses\n");
    printf("used means a higher score.\n");
    printf("---------------------------------------\n");
}

/* Sets the number range and attempts according to the chosen difficulty. */
void setDifficulty(int level, int *maxNumber, int *maxAttempts)
{
    switch (level)
    {
        case 1:
            *maxNumber = 50;
            *maxAttempts = 10;
            break;

        case 2:
            *maxNumber = 100;
            *maxAttempts = 7;
            break;

        case 3:
            *maxNumber = 200;
            *maxAttempts = 6;
            break;
    }
}

/* Runs one round of the game. bestScore is updated through a pointer. */
void playGame(int *bestScore)
{
    int level;
    int maxNumber;
    int maxAttempts;
    int secretNumber;
    int guess;
    int attemptsUsed = 0;
    int points;

    printf("\n------------- SELECT DIFFICULTY -------------\n");
    printf("1. Easy   (1 to 50, 10 attempts)\n");
    printf("2. Medium (1 to 100, 7 attempts)\n");
    printf("3. Hard   (1 to 200, 6 attempts)\n");

    do
    {
        level = getInteger("Choose a level (1-3): ");
        if (level < 1 || level > 3)
        {
            printf("Please choose 1, 2, or 3.\n");
        }
    } while (level < 1 || level > 3);

    setDifficulty(level, &maxNumber, &maxAttempts);

    /* rand() generates a value from 0 to maxNumber - 1. */
    secretNumber = rand() % maxNumber + 1;

    printf("\nI have selected a number between 1 and %d.\n", maxNumber);
    printf("You have %d attempts. Good luck!\n", maxAttempts);

    while (attemptsUsed < maxAttempts)
    {
        printf("\nAttempts remaining: %d\n", maxAttempts - attemptsUsed);
        guess = getInteger("Enter your guess: ");

        /* An out-of-range guess does not use an attempt. */
        if (guess < 1 || guess > maxNumber)
        {
            printf("Your guess must be between 1 and %d. Try again.\n", maxNumber);
            continue;
        }

        attemptsUsed++;

        if (guess == secretNumber)
        {
            points = (maxAttempts - attemptsUsed + 1) * 10;

            printf("\n*** Correct! You found the secret number. ***\n");
            printf("Number of guesses used: %d\n", attemptsUsed);
            printf("Points earned: %d\n", points);

            if (points > *bestScore)
            {
                *bestScore = points;
                printf("New best score!\n");
            }

            return;
        }
        else if (guess < secretNumber)
        {
            printf("Too low! Try a higher number.\n");
        }
        else
        {
            printf("Too high! Try a lower number.\n");
        }
    }

    printf("\nGame over! You have used all your attempts.\n");
    printf("The secret number was %d.\n", secretNumber);
}

int main(void)
{
    int choice;
    int bestScore = 0;

    /* Seeding makes the secret number different between game runs. */
    srand((unsigned int)time(NULL));

    printf("\nWelcome to NUMBER QUEST!\n");
    printf("A simple number guessing game made in C.\n");

    while (1)
    {
        showMenu();
        choice = getInteger("Enter your choice: ");

        switch (choice)
        {
            case 1:
                playGame(&bestScore);
                printf("\nYour best score this session: %d\n", bestScore);
                break;

            case 2:
                showInstructions();
                break;

            case 3:
                printf("\nThanks for playing NUMBER QUEST!\n");
                printf("Final best score: %d\n", bestScore);
                printf("Goodbye!\n");
                return 0;

            default:
                printf("Invalid menu choice. Please select 1, 2, or 3.\n");
        }
    }
}
