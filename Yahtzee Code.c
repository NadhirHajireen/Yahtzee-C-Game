#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROUNDS 13
#define NUM_DICE 5

/* Function to display dice values */
void showDice(int dice[]) {
    printf("Current dice values: ");
    for (int i = 0; i < NUM_DICE; i++) {
        printf("%d ", dice[i]);
    }
    printf("\n");
}

/* Function to count occurrences of each dice face */
void tallyDiceValues(int dice[], int count[]) {
    for (int i = 0; i < 6; i++) {
        count[i] = 0;
    }
    for (int i = 0; i < NUM_DICE; i++) {
        count[dice[i] - 1]++;
    }
}

/* Scoring functions for each category */
int sumOfValue(int dice[], int value) {
    int total = 0;
    for (int i = 0; i < NUM_DICE; i++) {
        if (dice[i] == value) {
            total += value;
        }
    }
    return total;
}

int checkThreeOfAKind(int count[]) {
    for (int i = 0; i < 6; i++) {
        if (count[i] >= 3) {
            return 1;
        }
    }
    return 0;
}

int checkFourOfAKind(int count[]) {
    for (int i = 0; i < 6; i++) {
        if (count[i] >= 4) {
            return 1;
        }
    }
    return 0;
}

int checkFullHouse(int count[]) {
    int threeFound = 0, twoFound = 0;
    for (int i = 0; i < 6; i++) {
        if (count[i] == 3) threeFound = 1;
        if (count[i] == 2) twoFound = 1;
    }
    return (threeFound && twoFound) ? 25 : 0;
}

int checkSmallStraight(int count[]) {
    if ((count[0] && count[1] && count[2] && count[3]) ||
        (count[1] && count[2] && count[3] && count[4]) ||
        (count[2] && count[3] && count[4] && count[5])) {
        return 30;
    }
    return 0;
}

int checkLargeStraight(int count[]) {
    if ((count[0] == 1 && count[1] == 1 && count[2] == 1 && count[3] == 1 && count[4] == 1) ||
        (count[1] == 1 && count[2] == 1 && count[3] == 1 && count[4] == 1 && count[5] == 1)) {
        return 40;
    }
    return 0;
}

int checkYahtzee(int count[]) {
    for (int i = 0; i < 6; i++) {
        if (count[i] == 5) {
            return 50;
        }
    }
    return 0;
}

int calculateChance(int dice[]) {
    int sum = 0;
    for (int i = 0; i < NUM_DICE; i++) {
        sum += dice[i];
    }
    return sum;
}

/* Roll the dice with reroll options */
void rollDiceWithOptions(int dice[], int reroll[]) {
    for (int i = 0; i < NUM_DICE; i++) {
        if (reroll[i]) {
            dice[i] = (rand() % 6) + 1;
        }
    }
}

/* Player's turn with up to 3 rolls */
void playerPlay(int dice[]) {
    int reroll[NUM_DICE] = {1, 1, 1, 1, 1}; /* Reroll all dice initially */

    for (int roll = 0; roll < 3; roll++) {
        rollDiceWithOptions(dice, reroll);
        showDice(dice);

        if (roll < 2) {  /* Allow rerolling for the first two rolls */
            printf("Enter 1 to reroll a die, 0 to keep:\n");
            for (int i = 0; i < NUM_DICE; i++) {
                printf("Die %d: ", i + 1);
                scanf("%d", &reroll[i]);
            }
        }
    }
}

/* AI's turn with simple reroll strategy */
void aiPlay(int dice[]) {
    int reroll[NUM_DICE] = {1, 1, 1, 1, 1};
    int count[6];

    for (int roll = 0; roll < 3; roll++) {
        rollDiceWithOptions(dice, reroll);
        showDice(dice);

        tallyDiceValues(dice, count);

        /* Keep dice that appear at least 3 times */
        for (int i = 0; i < NUM_DICE; i++) {
            reroll[i] = (count[dice[i] - 1] < 3);
        }

        if (roll == 2) break;
    }
}

/* Select best scoring category for AI */
int selectBestScore(int dice[], int count[]) {
    if (checkYahtzee(count)) return checkYahtzee(count);
    if (checkLargeStraight(count)) return checkLargeStraight(count);
    if (checkSmallStraight(count)) return checkSmallStraight(count);
    if (checkFullHouse(count)) return checkFullHouse(count);
    if (checkFourOfAKind(count)) return calculateChance(dice);
    if (checkThreeOfAKind(count)) return calculateChance(dice);
    return calculateChance(dice);
}

/* Display scoring category explanations */
void displayCategoryExplanations() {
    printf("\nScoring Categories:\n");
    printf("1. Ones - Sum of all dice showing '1'.\n");
    printf("2. Twos - Sum of all dice showing '2'.\n");
    printf("3. Threes - Sum of all dice showing '3'.\n");
    printf("4. Fours - Sum of all dice showing '4'.\n");
    printf("5. Fives - Sum of all dice showing '5'.\n");
    printf("6. Sixes - Sum of all dice showing '6'.\n");
    printf("7. Three of a Kind - Score total of all dice if at least 3 are the same.\n");
    printf("8. Four of a Kind - Score total of all dice if at least 4 are the same.\n");
    printf("9. Full House - 3 of one number and 2 of another. Scores 25 points.\n");
    printf("10. Small Straight - Sequence of four consecutive numbers.\n");
    printf("11. Large Straight - Sequence of five consecutive numbers.\n");
    printf("12. Yahtzee - All five dice are the same number. Scores 50 points.\n");
    printf("13. Chance - Sum of all dice, no special rules.\n");

    printf("\nWarning: If you select an inappropriate category, your score will become 0 for that category.\n");
}

/* Main game loop */
int main() {
    srand(time(0));

    char playerName[50];
    int dice[NUM_DICE], count[6];
    int playerTotalScore = 0, aiTotalScore = 0;
    int usedCategories[13] = {0};  // Track used categories

    // Greeting and player name input
    printf("Welcome to Yahtzee! Please enter your name: ");
    scanf("%s", playerName);
    printf("\nHello, %s! Let's play Yahtzee!\n", playerName);

    // Display game rules and category explanations
    printf("\nGame Rules and Scoring Categories:\n");
    displayCategoryExplanations();

    for (int round = 1; round <= NUM_ROUNDS; round++) {
        printf("\n=== Round %d ===\n", round);

        printf("Your turn:\n");
        playerPlay(dice);
        tallyDiceValues(dice, count);

        printf("Choose a category to score:\n");
        printf("1. Ones 2. Twos 3. Threes 4. Fours 5. Fives 6. Sixes\n");
        printf("7. Three of a Kind 8. Four of a Kind 9. Full House\n");
        printf("10. Small Straight 11. Large Straight 12. Yahtzee 13. Chance\n");

        int categoryChoice;
        do {
            scanf("%d", &categoryChoice);
            if (categoryChoice < 1 || categoryChoice > 13 || usedCategories[categoryChoice - 1]) {
                printf("Invalid or already used category. Choose another.\n");
            }
        } while (categoryChoice < 1 || categoryChoice > 13 || usedCategories[categoryChoice - 1]);

        usedCategories[categoryChoice - 1] = 1;

        // Score based on chosen category
        switch (categoryChoice) {
            case 1: playerTotalScore += sumOfValue(dice, 1); break;
            case 2: playerTotalScore += sumOfValue(dice, 2); break;
            case 3: playerTotalScore += sumOfValue(dice, 3); break;
            case 4: playerTotalScore += sumOfValue(dice, 4); break;
            case 5: playerTotalScore += sumOfValue(dice, 5); break;
            case 6: playerTotalScore += sumOfValue(dice, 6); break;
            case 7: playerTotalScore += checkThreeOfAKind(count) ? calculateChance(dice) : 0; break;
            case 8: playerTotalScore += checkFourOfAKind(count) ? calculateChance(dice) : 0; break;
            case 9: playerTotalScore += checkFullHouse(count); break;
            case 10: playerTotalScore += checkSmallStraight(count); break;
            case 11: playerTotalScore += checkLargeStraight(count); break;
            case 12: playerTotalScore += checkYahtzee(count); break;
            case 13: playerTotalScore += calculateChance(dice); break;
        }

        printf("AI's turn:\n");
        aiPlay(dice);
        tallyDiceValues(dice, count);
        aiTotalScore += selectBestScore(dice, count);

        printf("End of Round %d: Your Score: %d, AI's Score: %d\n\n", round, playerTotalScore, aiTotalScore);
    }

    printf("Final Scores:\n");
    printf("Your Total Score: %d\n", playerTotalScore);
    printf("AI's Total Score: %d\n", aiTotalScore);

    if (playerTotalScore > aiTotalScore) {
        printf("You win!\n");
    } else if (aiTotalScore > playerTotalScore) {
        printf("AI wins!\n");
    } else {
        printf("It's a tie!\n");
    }

    return 0;
}