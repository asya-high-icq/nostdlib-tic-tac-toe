extern void exit(void);
extern void print_str(char* buf, unsigned long count);
extern long read_input(char* buf, unsigned long count);

#define ANSI_RED "\e[0;31m"
#define ANSI_BLUE "\e[0;34m"
#define ANSI_GRAY "\e[0;2m"
#define ANSI_RESET "\e[0m"

// use only for inline strings
#define print_inline_str(s) print_str((s), sizeof(s) - 1)

typedef enum {
    X,
    O,
    E // empty
} GridItem;

GridItem turn = X;
GridItem grid[3][3] = {{E, E, E}, {E, E, E}, {E, E, E}};

int ascii_to_digit(char c) {
    return (int)(c - 48);
}

char digit_to_ascii(unsigned int n) {
    return (char)(n + 48);
}

void draw_grid_item(GridItem item, unsigned int item_num) {
    switch (item) {
    case X:
        print_inline_str(ANSI_RED);
        print_inline_str("X");
        break;
    case O:
        print_inline_str(ANSI_BLUE);
        print_inline_str("O");
        break;
    case E: {
        print_inline_str(ANSI_GRAY);
        char n = digit_to_ascii(item_num);
        print_str(&n, 1);
        break;
    }
    default:
        break;
    }

    print_inline_str(ANSI_RESET);
}

void print_grid_row_line(void) {
    for (int i = 0; i < 13; i++) {
        print_inline_str("-");
    }

    print_inline_str("\n");
}

void draw_grid(void) {
    unsigned int n = 1;

    for (int row = 0; row < 3; row++) {
        print_grid_row_line();

        for (int col = 0; col < 3; col++) {
            print_inline_str("| ");
            draw_grid_item(grid[row][col], n);
            print_inline_str(" ");
            n++;
        }

        print_inline_str("|\n");
    }

    print_grid_row_line();
}

void display_winner_and_exit(GridItem winner) {
    draw_grid_item(winner, 0);
    print_inline_str(" won!\n");
    exit();
}

void check_win(void) {
    int empty_cells = 0;

    for (int i = 0; i < 3; i++) {
        // horizontal win
        if (grid[i][0] != E && grid[i][1] == grid[i][0] && grid[i][2] == grid[i][1]) {
            display_winner_and_exit(grid[i][0]);
        }

        // vertical win
        if (grid[0][i] != E && grid[1][i] == grid[0][i] && grid[2][i] == grid[1][i]) {
            display_winner_and_exit(grid[0][i]);
        }

        for (int j = 0; j < 3; j++) {
            if (grid[i][j] == E) {
                empty_cells++;
            }
        }
    }

    // diagonal win 1
    if (grid[0][0] != E && grid[1][1] == grid[0][0] && grid[2][2] == grid[1][1]) {
        display_winner_and_exit(grid[0][0]);
    }

    // diagonal win 2
    if (grid[0][2] != E && grid[1][1] == grid[0][2] && grid[2][0] == grid[1][1]) {
        display_winner_and_exit(grid[0][2]);
    }

    if (empty_cells == 0) {
        print_inline_str("Tie!\n");
        exit();
    }
}

void _start(void) {
    print_inline_str("Hello, welcome to tic-tac-toe\n");

    char input[32];

    draw_grid();

    for (;;) {
        draw_grid_item(turn, 0);
        print_inline_str("'s move.\nEnter a number of a grid cell to place: ");
        long bytes = read_input(input, sizeof(input));
        print_inline_str("\n");

        char c = input[0];

        if (bytes != 2 || c < '1' || c > '9') {
            print_inline_str(ANSI_RED);
            print_inline_str("Invalid cell number\nPlease enter a digit in 1-9 range\n");
            print_inline_str(ANSI_RESET);
            continue;
        }

        int n = ascii_to_digit(c);

        int row = (n - 1) / 3;
        int col = (n - 1) % 3;

        if (grid[row][col] != E) {
            print_inline_str(ANSI_RED);
            print_inline_str("Cell ");
            print_str(&c, 1);
            print_inline_str(" is occupied. Please choose another cell.\n");
            print_inline_str(ANSI_RESET);
            continue;
        }

        grid[row][col] = turn;

        turn = turn == X ? O : X;

        draw_grid();
        check_win();
    }
}
