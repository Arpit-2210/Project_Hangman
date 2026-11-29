#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_WRONG 6
#define MAX_GUESSES 26

const char *easyWords[] = {"apple", "tiger", "chair", "plant", "bread"};
const char *mediumWords[] = {"planet", "guitar", "school", "castle", "silver"};
const char *hardWords[] = {"keyboard", "elephant", "mountain", "computer", "triangle"};

void showInstructions(void);
void drawHangman(int wrong);
void playGame(int *gamesPlayed, int *gamesWon);
int chooseDifficulty(void);
const char *chooseWord(int difficulty);
int alreadyGuessed(const char guessed[], int count, char letter);
int revealLetter(const char secret[], char hidden[], char guess);
int isWordComplete(const char hidden[]);
void showResult(const char secret[], int won, int wrong, int score);

int main(void)
{
    int choice = 0;
    int gamesPlayed = 0, gamesWon = 0;
    srand((unsigned int)time(NULL));

    do
    {
        printf("\n========== HANGMAN CHALLENGE ==========\n");
        printf("1. Start Game\n2. Instructions\n3. Session Statistics\n4. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) { }
            printf("Please enter a number from 1 to 4.\n");
            choice = 0;
            continue;
        }

        switch (choice)
        {
            case 1: playGame(&gamesPlayed, &gamesWon); break;
            case 2: showInstructions(); break;
            case 3:
                printf("\nGames played: %d\nGames won: %d\nGames lost: %d\n",
                       gamesPlayed, gamesWon, gamesPlayed - gamesWon);
                break;
            case 4: printf("\nThanks for playing!\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 4);

    return 0;
}

void showInstructions(void)
{
    printf("\nGuess the secret word one letter at a time.\n");
    printf("You have six incorrect guesses before the game ends.\n");
    printf("Repeated guesses do not use a chance. Good luck!\n");
}

int chooseDifficulty(void)
{
    int level;
    printf("\n1. Easy\n2. Medium\n3. Hard\nChoose difficulty: ");
    if (scanf("%d", &level) != 1)
    {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) { }
        return 0;
    }
    return level;
}

const char *chooseWord(int difficulty)
{
    int index = rand() % 5;
    if (difficulty == 1) return easyWords[index];
    if (difficulty == 2) return mediumWords[index];
    return hardWords[index];
}

int alreadyGuessed(const char guessed[], int count, char letter)
{
    for (int i = 0; i < count; i++)
        if (guessed[i] == letter) return 1;
    return 0;
}

int revealLetter(const char secret[], char hidden[], char guess)
{
    int found = 0;
    for (int i = 0; secret[i] != '\0'; i++)
    {
        if (secret[i] == guess)
        {
            hidden[i] = guess;
            found = 1;
        }
    }
    return found;
}

int isWordComplete(const char hidden[])
{
    for (int i = 0; hidden[i] != '\0'; i++)
        if (hidden[i] == '_') return 0;
    return 1;
}

void drawHangman(int wrong)
{
    printf("\n  +---+\n  |   |\n");
    printf("  %c   |\n", wrong >= 1 ? 'O' : ' ');
    printf(" %c%c%c  |\n", wrong >= 3 ? '/' : ' ',
           wrong >= 2 ? '|' : ' ', wrong >= 4 ? '\\' : ' ');
    printf(" %c %c  |\n", wrong >= 5 ? '/' : ' ',
           wrong >= 6 ? '\\' : ' ');
    printf("      |\n=========\n");
}

void showResult(const char secret[], int won, int wrong, int score)
{
    if (won)
        printf("\nYou won! The word was %s. Score: %d\n", secret, score);
    else
        printf("\nGame over! The word was %s. Score: 0\n", secret);
    printf("Incorrect guesses: %d\n", wrong);
}

void playGame(int *gamesPlayed, int *gamesWon)
{
    const char *secret;
    char hidden[40], guessed[MAX_GUESSES], guess;
    int difficulty = chooseDifficulty();
    int length, guessedCount = 0, wrong = 0, won, score = 0;

    if (difficulty < 1 || difficulty > 3)
    {
        printf("Invalid difficulty. Returning to menu.\n");
        return;
    }

    secret = chooseWord(difficulty);
    length = (int)strlen(secret);

    for (int i = 0; i < length; i++) hidden[i] = '_';
    hidden[length] = '\0';

    while (wrong < MAX_WRONG && !isWordComplete(hidden))
    {
        printf("\nWord: ");
        for (int i = 0; hidden[i] != '\0'; i++) printf("%c ", hidden[i]);

        printf("\nWrong guesses remaining: %d\n", MAX_WRONG - wrong);
        printf("Guessed letters: ");
        for (int i = 0; i < guessedCount; i++) printf("%c ", guessed[i]);

        printf("\nEnter a letter: ");
        if (scanf(" %c", &guess) != 1) continue;
        guess = (char)tolower((unsigned char)guess);

        if (!isalpha((unsigned char)guess))
        {
            printf("Please enter an alphabet letter.\n");
            continue;
        }
        if (alreadyGuessed(guessed, guessedCount, guess))
        {
            printf("You already guessed that letter.\n");
            continue;
        }

        guessed[guessedCount++] = guess;

        if (revealLetter(secret, hidden, guess))
            printf("Correct guess!\n");
        else
        {
            wrong++;
            printf("Wrong guess!\n");
        }
        drawHangman(wrong);
    }

    won = isWordComplete(hidden);
    if (won)
    {
        score = difficulty * 100 + (MAX_WRONG - wrong) * 20;
        (*gamesWon)++;
    }
    (*gamesPlayed)++;
    showResult(secret, won, wrong, score);
}
