#include <stdio.h>
#include <stdlib.h>

/*
 * Project: Restoring and Non-Restoring Division Simulator
 * Course: CSE211 (Section 242 D4), Green University of Bangladesh
 * Team: Team10 | Submitted by: Usshas Sarker Antor (ID: 213002121)
 * Submitted to: Md. Sabbir Hosen Mamun, Lecturer, GUB
 *
 * Notes:
 * - Divides unsigned integers using n-bit Q (dividend/quotient) and
 *   (n+1)-bit A (accumulator with sign bit) and M (divisor).
 * - Uses unsigned arithmetic with explicit masks so shifts and 2's complement
 *   wrap cleanly without undefined behavior.
 */

static void print_binary(unsigned int value, int bits) {
    for (int i = bits - 1; i >= 0; i--) {
        putchar(((value >> i) & 1u) ? '1' : '0');
    }
}

static void print_q_with_blank(unsigned int q, int bits, int has_blank) {
    if (!has_blank) {
        print_binary(q, bits);
        return;
    }
    for (int i = bits - 1; i >= 1; i--) {
        putchar(((q >> i) & 1u) ? '1' : '0');
    }
    putchar('_');
}

static int is_negative(unsigned int a, int n) {
    return ((a >> n) & 1u) != 0u;
}

static int compute_bit_width(unsigned int dividend, unsigned int divisor) {
    unsigned int max_val = (dividend > divisor) ? dividend : divisor;
    int bits = 0;
    while (max_val > 0u) {
        bits++;
        max_val >>= 1;
    }
    return (bits < 4) ? 4 : bits;
}

static void print_banner(const char *title, unsigned int dividend, unsigned int divisor, int n, unsigned int mask_a) {
    unsigned int m = divisor & mask_a;
    printf("\n====================================================================\n");
    printf("  %s\n", title);
    printf("  Dividend (Q) = %u, Divisor (M) = %u, Bit-width (n) = %d\n", dividend, divisor, n);
    printf("  Init A = ");
    print_binary(0u, n + 1);
    printf(" | Q = ");
    print_binary(dividend, n);
    printf(" | M = ");
    print_binary(m, n + 1);
    printf("\n====================================================================\n");
    printf("%-6s %-28s %-10s %-10s %-16s\n", "Step", "Operation", "A", "Q", "Note");
    printf("--------------------------------------------------------------------\n");
}

static void simulate_restoring(unsigned int dividend, unsigned int divisor, int n, int pause_steps) {
    unsigned int mask_q = (n == 32) ? 0xFFFFFFFFu : ((1u << n) - 1u);
    unsigned int mask_a = ((1u << (n + 1)) - 1u);

    unsigned int A = 0u;
    unsigned int Q = dividend & mask_q;
    unsigned int M = divisor & mask_a;

    int sub_ops = 0;
    int add_ops = 0;

    print_banner("RESTORING DIVISION SIMULATION", dividend, divisor, n, mask_a);
    printf("%-6s %-28s ", "Init", "Initialize registers");
    print_binary(A, n + 1);
    printf("   ");
    print_binary(Q, n);
    printf("   n=%d\n", n);

    for (int step = 1; step <= n; step++) {
        unsigned int q_msb = (Q >> (n - 1)) & 1u;
        A = ((A << 1) | q_msb) & mask_a;
        Q = (Q << 1) & mask_q;

        printf("%-6d %-28s ", step, "Shift Left (A, Q)");
        print_binary(A, n + 1);
        printf("   ");
        print_q_with_blank(Q, n, 1);
        printf("   MSB Q=%u\n", q_msb);

        A = (A - M) & mask_a;
        sub_ops++;

        printf("%-6d %-28s ", step, "A = A - M (2's comp)");
        print_binary(A, n + 1);
        printf("   ");
        print_q_with_blank(Q, n, 1);
        printf("   %s\n", is_negative(A, n) ? "MSB=1 (A<0)" : "MSB=0 (A>=0)");

        if (is_negative(A, n)) {
            Q &= ~1u;
            A = (A + M) & mask_a;
            add_ops++;
            printf("%-6d %-28s ", step, "Restore A = A + M");
            print_binary(A, n + 1);
            printf("   ");
            print_binary(Q, n);
            printf("   Q0=0\n");
        } else {
            Q |= 1u;
            printf("%-6d %-28s ", step, "No Restore");
            print_binary(A, n + 1);
            printf("   ");
            print_binary(Q, n);
            printf("   Q0=1\n");
        }

        if (pause_steps) {
            printf("   [Press Enter for next step...]");
            fflush(stdout);
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
        }
    }

    printf("--------------------------------------------------------------------\n");
    printf("Final Result -> Quotient (Q) = %u (", Q);
    print_binary(Q, n);
    printf("), Remainder (A) = %u (", A);
    print_binary(A, n + 1);
    printf(")\n");
    printf("Ops Count    -> Subtractions: %d, Additions (Restores): %d, Total: %d\n",
           sub_ops, add_ops, sub_ops + add_ops);
}

static void simulate_non_restoring(unsigned int dividend, unsigned int divisor, int n, int pause_steps) {
    unsigned int mask_q = (n == 32) ? 0xFFFFFFFFu : ((1u << n) - 1u);
    unsigned int mask_a = ((1u << (n + 1)) - 1u);

    unsigned int A = 0u;
    unsigned int Q = dividend & mask_q;
    unsigned int M = divisor & mask_a;

    int sub_ops = 0;
    int add_ops = 0;

    print_banner("NON-RESTORING DIVISION SIMULATION", dividend, divisor, n, mask_a);
    printf("%-6s %-28s ", "Init", "Initialize registers");
    print_binary(A, n + 1);
    printf("   ");
    print_binary(Q, n);
    printf("   n=%d\n", n);

    for (int step = 1; step <= n; step++) {
        int a_was_neg = is_negative(A, n);
        unsigned int q_msb = (Q >> (n - 1)) & 1u;

        A = ((A << 1) | q_msb) & mask_a;
        Q = (Q << 1) & mask_q;

        if (a_was_neg) {
            A = (A + M) & mask_a;
            add_ops++;
        } else {
            A = (A - M) & mask_a;
            sub_ops++;
        }

        if (is_negative(A, n)) {
            Q &= ~1u;
        } else {
            Q |= 1u;
        }

        printf("%-6d %-28s ", step, a_was_neg ? "A<0: Shift Left, A=A+M" : "A>=0: Shift Left, A=A-M");
        print_binary(A, n + 1);
        printf("   ");
        print_binary(Q, n);
        printf("   %s\n", is_negative(A, n) ? "New A<0->Q0=0" : "New A>=0->Q0=1");

        if (pause_steps) {
            printf("   [Press Enter for next step...]");
            fflush(stdout);
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
        }
    }

    if (is_negative(A, n)) {
        A = (A + M) & mask_a;
        add_ops++;
        printf("%-6s %-28s ", "End", "Final Correction A=A+M");
        print_binary(A, n + 1);
        printf("   ");
        print_binary(Q, n);
        printf("   Final A<0 fix\n");
    }

    printf("--------------------------------------------------------------------\n");
    printf("Final Result -> Quotient (Q) = %u (", Q);
    print_binary(Q, n);
    printf("), Remainder (A) = %u (", A);
    print_binary(A, n + 1);
    printf(")\n");
    printf("Ops Count    -> Subtractions: %d, Additions: %d, Total: %d\n",
           sub_ops, add_ops, sub_ops + add_ops);
}

static void clear_stdin(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

int main(void) {
    int choice = 0;

    while (1) {
        unsigned int dividend = 0, divisor = 0;
        int n = 4;
        int step_mode = 0;

        printf("\n====================================================================\n");
        printf("  Restoring & Non-Restoring Division Simulator (Team10 - CSE211)\n");
        printf("====================================================================\n");
        printf("1. Run Demo Example (7 / 3, 4-bit)\n");
        printf("2. Run Custom Input Simulation\n");
        printf("3. Exit\n");
        printf("Select option: ");

        if (scanf("%d", &choice) != 1) {
            clear_stdin();
            printf("Invalid input. Please enter 1, 2, or 3.\n");
            continue;
        }
        clear_stdin();

        if (choice == 3) {
            printf("Exiting simulator.\n");
            break;
        }

        if (choice == 1) {
            dividend = 7u;
            divisor = 3u;
            n = 4;
        } else if (choice == 2) {
            printf("Enter Dividend (unsigned integer >= 0): ");
            if (scanf("%u", &dividend) != 1) {
                clear_stdin();
                printf("Invalid dividend.\n");
                continue;
            }
            printf("Enter Divisor  (unsigned integer > 0):  ");
            if (scanf("%u", &divisor) != 1 || divisor == 0u) {
                clear_stdin();
                printf("Error: Divisor must be greater than 0.\n");
                continue;
            }
            clear_stdin();
            n = compute_bit_width(dividend, divisor);
            printf("Auto bit-width n = %d (change? 0=keep, custom 4..16): ", n);
            int custom_n = 0;
            if (scanf("%d", &custom_n) == 1 && custom_n >= 4 && custom_n <= 16) {
                n = custom_n;
            }
            clear_stdin();
        } else {
            printf("Invalid choice.\n");
            continue;
        }

        printf("Step-by-step pause mode? (0 = Full table at once, 1 = Pause per step): ");
        if (scanf("%d", &step_mode) != 1) {
            step_mode = 0;
        }
        clear_stdin();

        simulate_restoring(dividend, divisor, n, step_mode);
        simulate_non_restoring(dividend, divisor, n, step_mode);
    }

    return 0;
}
