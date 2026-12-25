#include <iostream>
#include <cstring>

int main() {
    char a[20];
    char b[20] = "Hello";

    strcpy(a, b);
    sprintf(a, "%s", b);
    gets(a);

    strncpy(a, b, 19);
    snprintf(a, sizeof(a), "%s", b);
    fgets(a, sizeof(a), stdin);

    return 0;
}