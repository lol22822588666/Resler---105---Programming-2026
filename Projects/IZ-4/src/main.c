#include "app.h"

int main() {

    char* words[] = {
        "Kirpitsch",
        "Cement",
        "Scheben'"
    };

    int count = sizeof(words) / sizeof(words[0]);
    printf("Words:\n");
    for (int i = 0; i < count; i++) {
        printf("%s (%zu)\n", words[i], strlen(words[i]));
    }

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (strlen(words[j]) > strlen(words[j + 1])) {
                char* temp = words[j];
                words[j] = words[j + 1];
                words[j + 1] = temp;
            }
        }
    }

    printf("\nSorted by length:\n");

    for (int i = 0; i < count; i++) {
        printf("%s (%zu)\n", words[i], strlen(words[i]));
    }

    return 0;
}