#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define size 10
#define treasures 5
#define traps 6

int main() {
    char grid[size][size];
    int i, j;
    int px = 0, py = 0;
    int treasures_collected = 0;
    int health = 100;
    int moves = 0;
    char move;
    int game_over = 0;
    int difficulty = 1;
    int score = 0;
    int bonus = 0;
    int trap_damage = 20;
    int extra_treasures = 2;
    int extra_traps = 2;
    int max_moves = 150;
    int level = 1;
    int temp_health = 0;
    int x1, y1;

    srand(time(0));

    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            grid[i][j] = '.';
        }
    }

    grid[px][py] = 'p';

    for (i = 0; i < treasures; i++) {
        x1 = rand() % size;
        y1 = rand() % size;
        if (grid[x1][y1] == '.' && !(x1 == 0 && y1 == 0))
            grid[x1][y1] = 't';
        else
            i--;
    }

    for (i = 0; i < traps; i++) {
        x1 = rand() % size;
        y1 = rand() % size;
        if (grid[x1][y1] == '.' && !(x1 == 0 && y1 == 0))
            grid[x1][y1] = 'x';
        else
            i--;
    }

    printf("=== maze treasure hunt ===\n");
    printf("move with w/a/s/d. collect all treasures (t), avoid traps (x)\n");

    while (!game_over) {
        printf("\nlevel: %d | health: %d | treasures: %d/%d | moves: %d | score: %d\n", level, health, treasures_collected, treasures, moves, score);

        for (i = 0; i < size; i++) {
            for (j = 0; j < size; j++) {
                printf("%c ", grid[i][j]);
            }
            printf("\n");
        }

        printf("enter move: ");
        scanf(" %c", &move);

        int new_x = px;
        int new_y = py;

        if (move == 'w') new_x--;
        else if (move == 's') new_x++;
        else if (move == 'a') new_y--;
        else if (move == 'd') new_y++;
        else {
            printf("invalid move\n");
            continue;
        }

        if (new_x < 0 || new_x >= size || new_y < 0 || new_y >= size) {
            printf("you hit a wall -5 health\n");
            health -= 5;
            if (health <= 0) {
                printf("you died\n");
                game_over = 1;
            }
            continue;
        }

        grid[px][py] = '.';
        px = new_x;
        py = new_y;
        moves++;

        if (grid[px][py] == 't') {
            treasures_collected++;
            score += 10;
            health += 5;
            if (health > 100) health = 100;
            printf("found a treasure +10 score +5 health\n");
        } else if (grid[px][py] == 'x') {
            health -= trap_damage;
            score -= 5;
            printf("stepped on a trap -%d health -5 score\n", trap_damage);
            if (health <= 0) {
                printf("you died\n");
                game_over = 1;
            }
        }

        grid[px][py] = 'p';

        if (treasures_collected == treasures) {
            printf("level %d cleared\n", level);
            level++;
            difficulty++;
            treasures_collected = 0;
            moves = 0;
            score += 50 + difficulty * 10;
            trap_damage += 5;
            max_moves += 20;
            for (i = 0; i < size; i++) {
                for (j = 0; j < size; j++) {
                    grid[i][j] = '.';
                }
            }
            px = py = 0;
            grid[px][py] = 'p';
            for (i = 0; i < treasures + extra_treasures; i++) {
                x1 = rand() % size;
                y1 = rand() % size;
                if (grid[x1][y1] == '.' && !(x1 == 0 && y1 == 0))
                    grid[x1][y1] = 't';
                else
                    i--;
            }
            for (i = 0; i < traps + extra_traps; i++) {
                x1 = rand() % size;
                y1 = rand() % size;
                if (grid[x1][y1] == '.' && !(x1 == 0 && y1 == 0))
                    grid[x1][y1] = 'x';
                else
                    i--;
            }
            printf("new level started\n");
        }

        if (moves > max_moves) {
            printf("time over - maze collapses\n");
            game_over = 1;
        }

        if (health <= 0) {
            printf("health depleted\n");
            game_over = 1;
        }

        if (level > 3) {
            printf("congratulations you completed all levels\n");
            game_over = 1;
        }

        bonus++;
        if (bonus % 5 == 0) {
            health += 2;
            if (health > 100) health = 100;
            printf("bonus health +2\n");
        }

        temp_health = health;
        if (temp_health % 2 == 0) {
            score += 1;
        } else {
            score -= 1;
        }

        if (score < 0) score = 0;

        if (moves % 7 == 0) {
            int ox = rand() % size;
            int oy = rand() % size;
            if (grid[ox][oy] == '.')
                grid[ox][oy] = 'x';
        }

        if (moves % 10 == 0) {
            int tx = rand() % size;
            int ty = rand() % size;
            if (grid[tx][ty] == '.')
                grid[tx][ty] = 't';
        }
    }

    printf("\nfinal summary:\n");
    printf("level reached: %d\n", level);
    printf("score: %d\n", score);
    printf("health: %d\n", health);
    printf("moves: %d\n", moves);
    printf("thank you for playing\n");

    return 0;
}
