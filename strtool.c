#include <stdio.h>
#include "strlib.h"

void do_str_length(void); 
void do_str_copy(void);
void do_str_compare(void);
void do_str_reverse(void);
void do_str_count_char(void);
void do_str_to_upper(void);
void do_array_stats(void);
void do_array_find(void);

int get_validated_int(int min, int max, const char *prompt, const char *err);

int main(void) {
    int choice;
    
    do {
        printf("= String & Array Toolkit =\n");
        printf("1. String length\n");
        printf("2. String copy (with truncation demo)\n");
        printf("3. String compare\n");
        printf("4. Reverse a string\n");
        printf("5. Count a character\n");
        printf("6. Convert to uppercase\n");
        printf("7. Array stats (min/max/avg)\n");
        printf("8. Find value in array\n");
        printf("9. Quit\n");

        choice = get_validated_int(1, 9, "Enter choice (1-9): ", "Invalid choice. Try again.");
    
        switch (choice) {
            case 1: do_str_length(); break;
            case 2: do_str_copy();    break;
            case 3: do_str_compare();      break;
            case 4: do_str_reverse();       break;
            case 5: do_str_count_char(); break;
            case 6: do_str_to_upper(); break;
            case 7: do_array_stats(); break;
            case 8: do_array_find(); break;
            case 9: printf("Goodbye!\n");  break;
        }
    } while (choice != 9);

    return 0;
}

void do_str_length(void) {
    char s[256];
    printf("Enter string: ");
    if (fscanf(stdin, "%255[^\n]", s) != 1) {
    s[0] = '\0';
    }

    getchar();  
    printf("Length: %d\n\n", str_length(s));
}

void do_str_copy(void) {
    char src[256];
    char dst[8];
    printf("Enter string: ");
    fscanf(stdin, " %[^\n]", src);
    str_copy(dst, src, sizeof(dst));
    printf("Copied: %s\n\n", dst);
}

void do_str_compare(void) {
    char a[256], b[256];
    printf("Enter first string: ");
    fscanf(stdin, " %[^\n]", a);
    printf("Enter second string: ");
    fscanf(stdin, " %[^\n]", b);
    int res = str_compare(a, b);
    if (res < 0)
        printf("%s comes before %s\n\n", a, b);
    else if (res == 0)
        printf("%s equals %s\n\n", a, b);
    else
        printf("%s comes after %s\n\n", a, b);
}

void do_str_reverse(void) {
    char s[256];
    printf("Enter string: ");
    fscanf(stdin, " %[^\n]", s);
    str_reverse(s);
    printf("Reversed: %s\n\n", s);
}

void do_str_count_char(void) {
    char s[256];
    char c;
    printf("Enter string: ");
    fscanf(stdin, " %[^\n]", s);
    printf("Enter character: ");
    fscanf(stdin, " %c", &c);
    printf("Count: %d\n\n", str_count_char(s, c));
}

void do_str_to_upper(void) {
    char s[256];
    printf("Enter string: ");
    fscanf(stdin, " %[^\n]", s);
    str_to_upper(s);
    printf("Upper: %s\n\n", s);
}

void do_array_stats(void) {
    int n;
    printf("Enter count then values: ");
    fscanf(stdin, "%d", &n);
    int arr[n];
    for (int i = 0; i < n; i++)
        fscanf(stdin, "%d", &arr[i]);
    int min, max;
    double avg;
    array_stats(arr, n, &min, &max, &avg);
    printf("min=%d max=%d avg=%.2f\n\n", min, max, avg);
}

void do_array_find(void) {
    int n;
    printf("Enter count then values: ");
    fscanf(stdin, "%d", &n);
    int arr[n];
    for (int i = 0; i < n; i++)
        fscanf(stdin, "%d", &arr[i]);
    int target;
    printf("Enter target: ");
    fscanf(stdin, "%d", &target);
    int idx = array_find(arr, n, target);
    if (idx != -1)
        printf("Found at index %d.\n\n", idx);
    else
        printf("Not found.\n\n");
}

int get_validated_int(int min, int max, const char *prompt, const char *err) {
    int value;
    do {
        printf("%s", prompt);
        fscanf(stdin, "%d", &value);

        getchar();

        if (value < min || value > max) {
            printf("%s\n", err);
        }

    } while (value < min || value > max);
    return value;
}