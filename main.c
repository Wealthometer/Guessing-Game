#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Game statistics structure
typedef struct {
    int games_played;
    int games_won;
    int total_guesses;
    int best_score;
    char difficulty_name[20];
} GameStats;

// Function prototypes
void display_menu();
void play_game();
void view_statistics();
void reset_statistics();
void display_rules();
int get_difficulty();
void give_hint(int secret, int guess, int attempt);
int validate_input(int min, int max);
void display_game_header();
void celebrate_win(int attempts, int max_attempts);

// Global statistics
GameStats stats = {0, 0, 0, 999, "None"};

int main() {
    srand(time(NULL)); // Initialize random seed

    int choice;

    printf("\n");
    printf("===========================================================\n");
    printf("|                   NUMBER GUESSING GAME                  |\n");
    printf("|                     Welcome, Player!                    |\n");
    printf("===========================================================\n");

    do {
        display_menu();
        printf("\nEnter your choice (1-5): ");
        choice = validate_input(1, 5);

        switch(choice) {
            case 1:
                play_game();
                break;
            case 2:
                view_statistics();
                break;
            case 3:
                display_rules();
                break;
            case 4:
                reset_statistics();
                break;
            case 5:
                printf("\n🎮 Thanks for playing! See you next time! 🎮\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while(choice != 5);

    return 0;
}

void display_menu() {
    printf("\n");
    printf("-----------------------------------------------------------\n");
    printf("|                        MAIN MENU                        |\n");
    printf("|---------------------------------------------------------|\n");
    printf("|  1.  Play Game                                        |\n");
    printf("|  2.  View Statistics                                  |\n");
    printf("|  3.  Game Rules                                       |\n");
    printf("|  4.  Reset Statistics                                 |\n");
    printf("|  5.  Exit Game                                        |\n");
    printf("|---------------------------------------------------------|\n");
}

void play_game() {
    int difficulty = get_difficulty();
    int min_range, max_range, max_attempts;
    char diff_name[20];

    // Set game parameters based on difficulty
    switch(difficulty) {
        case 1: // Easy
            min_range = 1; max_range = 50; max_attempts = 10;
            strcpy(diff_name, "Easy");
            break;
        case 2: // Medium
            min_range = 1; max_range = 100; max_attempts = 8;
            strcpy(diff_name, "Medium");
            break;
        case 3: // Hard
            min_range = 1; max_range = 200; max_attempts = 6;
            strcpy(diff_name, "Hard");
            break;
        case 4: // Expert
            min_range = 1; max_range = 500; max_attempts = 5;
            strcpy(diff_name, "Expert");
            break;
    }

    int secret_number = rand() % (max_range - min_range + 1) + min_range;
    int guess, attempts = 0;
    int won = 0;

    display_game_header();
    printf(" Difficulty: %s\n", diff_name);
    printf(" Range: %d - %d\n", min_range, max_range);
    printf(" Maximum Attempts: %d\n", max_attempts);
    printf(" Let's start!\n");
    printf("=====================================================\n");

    while(attempts < max_attempts) {
        attempts++;
        printf("\n Attempt %d/%d - Enter your guess (%d-%d): ",
               attempts, max_attempts, min_range, max_range);

        guess = validate_input(min_range, max_range);

        if(guess == secret_number) {
            celebrate_win(attempts, max_attempts);
            won = 1;
            break;
        } else {
            printf(" Wrong guess! ");
            if(guess < secret_number) {
                printf(" Try a HIGHER number!\n");
            } else {
                printf(" Try a LOWER number!\n");
            }

            // Give hints based on how close the guess is
            give_hint(secret_number, guess, attempts);
2
            // Show remaining attempts
            if(attempts < max_attempts) {
                printf(" Attempts remaining: %d\n", max_attempts - attempts);
            }
        }
    }

    if(!won) {
        printf("\n");
        printf("==========================================================|\n");
        printf("|                      GAME OVER!                       |\n");
        printf("|              The secret number was: %-3d                |\n", secret_number);
        printf("|                Better luck next time!                   |\n");
        printf("==========================================================|\n");
    }

    // Update statistics
    stats.games_played++;
    stats.total_guesses += attempts;
    strcpy(stats.difficulty_name, diff_name);

    if(won) {
        stats.games_won++;
        if(attempts < stats.best_score) {
            stats.best_score = attempts;
            printf(" NEW BEST SCORE! You guessed it in just %d attempts!\n", attempts);
        }
    }

    // Ask if player wants to play again
    printf("\nWould you like to play again? (1 for Yes, 0 for No): ");
    int play_again = validate_input(0, 1);
    if(play_again) {
        play_game();
    }
}

int get_difficulty() {
    printf("\n");
    printf("----------------------------------------------------------\n");
    printf("|                   SELECT DIFFICULTY                    |\n");
    printf("|--------------------------------------------------------|\n");
    printf("|  2.  Medium (1-100,  8 attempts)                       |\n");
    printf("|  1.  Easy   (1-50,   10 attempts)                      |\n");
    printf("|  3.  Hard   (1-200,  6 attempts)                       |\n");
    printf("|  4.  Expert (1-500,  5 attempts)                       |\n");
    printf("|--------------------------------------------------------|\n");
    printf("Choose difficulty (1-4): ");

    return validate_input(1, 4);
}

void give_hint(int secret, int guess, int attempt) {
    int difference = abs(secret - guess);

    if(attempt >= 3) { // Give hints after 3rd attempt
        if(difference <= 5) {
            printf(" You're VERY close! Within 5 numbers!\n");
        } else if(difference <= 15) {
            printf("️  You're getting warm! Within 15 numbers!\n");
        } else if(difference <= 30) {
            printf("️  You're cold... more than 30 numbers away.\n");
        } else {
            printf(" You're freezing! Way off target!\n");
        }
    }

    // Special hint for expert mode
    if(attempt >= 4 && difference > 100) {
        printf("💡 EXPERT HINT: The number is %s\n",
               (secret % 2 == 0) ? "EVEN" : "ODD");
    }
}

void celebrate_win(int attempts, int max_attempts) {
    printf("\n");
    printf("============================================================\n");
    printf("|                     CONGRATULATIONS!                   |\n");
    printf("|                     YOU WON THE GAME!                   |\n");
    printf("|                                                          |\n");
    printf("|                Attempts used: %-2d/%-2d                |\n", attempts, max_attempts);

    // Performance rating
    if(attempts == 1) {
        printf("|                  ⭐ INCREDIBLE! FIRST TRY! ⭐             |\n");
    } else if(attempts <= max_attempts / 3) {
        printf("|                    ⭐ EXCELLENT! ⭐                      |\n");
    } else if(attempts <= max_attempts / 2) {
        printf("|                     ⭐ GREAT! ⭐                         |\n");
    } else if(attempts <= (max_attempts * 2) / 3) {
        printf("|                     ⭐ GOOD! ⭐                          |\n");
    } else {
        printf("|                   ⭐ NICE TRY! ⭐                        |\n");
    }

    printf("=============================================================\n");
}

void view_statistics() {
    printf("\n");
    printf("============================================================\n");
    printf("|                      GAME STATISTICS                   |\n");
    printf("|==========================================================|\n");
    printf("|  Games Played:        %-6d                           |\n", stats.games_played);
    printf("|  Games Won:           %-6d                           |\n", stats.games_won);
    printf("|  Games Lost:          %-6d                           |\n", stats.games_played - stats.games_won);

    if(stats.games_played > 0) {
        double win_rate = (double)stats.games_won / stats.games_played * 100;
        double avg_guesses = (double)stats.total_guesses / stats.games_played;

        printf("|  Win Rate:            %.1f%%                          |\n", win_rate);
        printf("|  Average Guesses:     %.1f                           |\n", avg_guesses);
        printf("|  Best Score:          %-6d attempts                 |\n",
               (stats.best_score == 999) ? 0 : stats.best_score);
        printf("|  Last Difficulty:     %-10s                      |\n", stats.difficulty_name);
    } else {
        printf("|                   No games played yet!                  |\n");
    }

    printf("===============================================================\n");
}

void display_rules() {
    printf("\n");
    printf("=============================================================\n");
    printf("|                       GAME RULES                        |\n");
    printf("|==========================================================|\n");
    printf("|                                                          |\n");
    printf("|  🎯 OBJECTIVE:                                           |\n");
    printf("|     Guess the secret number within the given attempts!   |\n");
    printf("|                                                          |\n");
    printf("|  🎮 HOW TO PLAY:                                         |\n");
    printf("|     1. Choose your difficulty level                      |\n");
    printf("|     2. Enter numbers within the specified range          |\n");
    printf("|     3. Use the hints to narrow down your guesses         |\n");
    printf("|     4. Win by guessing correctly before attempts run out |\n");
    printf("|                                                          |\n");
    printf("|  💡 HINTS SYSTEM:                                        |\n");
    printf("|     • Higher/Lower direction hints                       |\n");
    printf("|     • Temperature hints (Hot/Warm/Cold/Freezing)         |\n");
    printf("|     • Special hints for expert mode                      |\n");
    printf("|                                                          |\n");
    printf("|  🏆 SCORING:                                             |\n");
    printf("|     • Fewer attempts = Better score                      |\n");
    printf("|     • Track your statistics and improve!                 |\n");
    printf("|                                                          |\n");
    printf("|==========================================================|\n");
}

void reset_statistics() {
    printf("\nAre you sure you want to reset all statistics? (1 for Yes, 0 for No): ");
    int confirm = validate_input(0, 1);

    if(confirm) {
        stats.games_played = 0;
        stats.games_won = 0;
        stats.total_guesses = 0;
        stats.best_score = 999;
        strcpy(stats.difficulty_name, "None");
        printf(" Statistics have been reset successfully!\n");
    } else {
        printf(" Reset cancelled.\n");
    }
}

int validate_input(int min, int max) {
    int input;
    char buffer[100];

    while(1) {
        if(fgets(buffer, sizeof(buffer), stdin) != NULL) {
            if(sscanf(buffer, "%d", &input) == 1) {
                if(input >= min && input <= max) {
                    return input;
                } else {
                    printf(" Please enter a number between %d and %d: ", min, max);
                }
            } else {
                printf(" Invalid input! Please enter a valid number: ");
            }
        }
    }
}

void display_game_header() {
    printf("\n");
    printf("============================================================\n");
    printf("|                      GAME STARTED!                     |\n");
    printf("============================================================\n");
}
