#include "app.h"

void build_path_near_source(char *dest, size_t size, const char *filename) {
    const char *src_path = __FILE__;
    const char *slash1 = strrchr(src_path, '/');
    const char *slash2 = strrchr(src_path, '\\');
    const char *last_slash = slash1 > slash2 ? slash1 : slash2;
    if (last_slash == NULL) {
        snprintf(dest, size, "%s", filename);
        return;
    }
    size_t dir_len = (size_t)(last_slash - src_path);
    char dir[512];
    if (dir_len >= sizeof(dir)) {
        dir_len = sizeof(dir) - 1;
    }
    memcpy(dir, src_path, dir_len);
    dir[dir_len] = '\0';
    const char *parent1 = strrchr(dir, '/');
    const char *parent2 = strrchr(dir, '\\');
    const char *last_parent = parent1 > parent2 ? parent1 : parent2;
    if (last_parent != NULL) {
        size_t parent_len = (size_t)(last_parent - dir);
        snprintf(dest, size, "%.*s%c%s", (int)parent_len, dir, *last_parent, filename);
    } else {
        snprintf(dest, size, "%s%c%s", dir, *last_slash, filename);
    }
}

int main() {
    char in_path[512];
    char out_path[512];
    build_path_near_source(in_path, sizeof(in_path), "input.txt");
    build_path_near_source(out_path, sizeof(out_path), "output.txt");
    FILE *in = fopen(in_path, "r");
    if (in == NULL) {
        printf("Failed to open input file: %s\n", in_path);
        return 1;
    }
    FILE *out = fopen(out_path, "w");
    if (out == NULL) {
        printf("Failed to create output file: %s\n", out_path);
        fclose(in);
        return 1;
    }
    int ch;
    while ((ch = fgetc(in)) != EOF) {
        unsigned char uch = (unsigned char)ch;
        if (isupper(uch)) {
            ch = tolower(uch);
        } else if (islower(uch)) {
            ch = toupper(uch);
        }
        if (fputc(ch, out) == EOF) {
            printf("Failed to write to output file: %s\n", out_path);
            fclose(in);
            fclose(out);
            return 1;
        }
    }
    if (ferror(in)) {
        printf("Error occurred while reading input file: %s\n", in_path);
        fclose(in);
        fclose(out);
        return 1;
    }
    fclose(in);
    fclose(out);
    printf("File processed successfully.\n");
    return 0;
}