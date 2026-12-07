#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TITLE_LEN 100
#define ARTIST_LEN 100

typedef struct Song {
    char title[TITLE_LEN];
    char artist[ARTIST_LEN];
    struct Song *prev;
    struct Song *next;
} Song;

typedef enum { REPEAT_OFF, REPEAT_ONE, REPEAT_ALL } RepeatMode;

Song *head = NULL;
Song *current = NULL;
RepeatMode repeatMode = REPEAT_ALL;

void readLine(const char *prompt, char *buffer, size_t size) {
    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin)) {
        buffer[strcspn(buffer, "\n")] = '\0';
    } else {
        buffer[0] = '\0';
    }
}

int isEmpty(void) {
    return head == NULL;
}

void addSong(void) {
    Song *song = (Song *)malloc(sizeof(Song));
    if (!song) {
        printf("Memory allocation failed.\n");
        return;
    }

    readLine("Enter song title: ", song->title, sizeof(song->title));
    readLine("Enter artist name: ", song->artist, sizeof(song->artist));

    if (song->title[0] == '\0') {
        printf("Song title cannot be empty. Song was not added.\n");
        free(song);
        return;
    }

    if (isEmpty()) {
        song->next = song;
        song->prev = song;
        head = current = song;
    } else {
        Song *tail = head->prev;
        song->next = head;
        song->prev = tail;
        tail->next = song;
        head->prev = song;
    }

    printf("\nAdded: %s - %s\n", song->title, song->artist);
}

void displayPlaylist(void) {
    if (isEmpty()) {
        printf("\nYour playlist is empty.\n");
        return;
    }

    Song *temp = head;
    int number = 1;
    printf("\n========== YOUR PLAYLIST ==========\n");
    do {
        printf("%d. %s - %s", number, temp->title, temp->artist);
        if (temp == current) printf("  [NOW PLAYING]");
        printf("\n");
        temp = temp->next;
        number++;
    } while (temp != head);
    printf("===================================\n");
}

void playCurrent(void) {
    if (isEmpty()) {
        printf("\nNo songs to play. Add songs first.\n");
        return;
    }
    printf("\nNow playing: %s - %s\n", current->title, current->artist);
}

void nextSong(void) {
    if (isEmpty()) {
        printf("\nPlaylist is empty.\n");
        return;
    }
    if (repeatMode == REPEAT_ONE) {
        printf("\nRepeating current song: %s - %s\n", current->title, current->artist);
        return;
    }
    if (repeatMode == REPEAT_OFF && current->next == head) {
        printf("\nYou have reached the end of the playlist. Repeat is OFF.\n");
        return;
    }
    current = current->next;
    playCurrent();
}

void previousSong(void) {
    if (isEmpty()) {
        printf("\nPlaylist is empty.\n");
        return;
    }
    if (repeatMode == REPEAT_ONE) {
        printf("\nRepeating current song: %s - %s\n", current->title, current->artist);
        return;
    }
    if (repeatMode == REPEAT_OFF && current == head) {
        printf("\nYou are at the beginning of the playlist. Repeat is OFF.\n");
        return;
    }
    current = current->prev;
    playCurrent();
}

void deleteSong(void) {
    if (isEmpty()) {
        printf("\nPlaylist is empty. Nothing to delete.\n");
        return;
    }

    char target[TITLE_LEN];
    readLine("Enter the exact title of the song to delete: ", target, sizeof(target));

    Song *temp = head;
    do {
        if (strcmp(temp->title, target) == 0) {
            if (temp->next == temp) {
                head = current = NULL;
            } else {
                temp->prev->next = temp->next;
                temp->next->prev = temp->prev;
                if (temp == head) head = temp->next;
                if (temp == current) current = temp->next;
            }
            printf("Deleted: %s - %s\n", temp->title, temp->artist);
            free(temp);
            return;
        }
        temp = temp->next;
    } while (temp != head);

    printf("Song '%s' was not found.\n", target);
}

void setRepeatMode(void) {
    int choice;
    printf("\nRepeat modes:\n1. OFF\n2. Repeat ONE song\n3. Repeat ALL songs\n");
    printf("Choose repeat mode: ");
    if (scanf("%d", &choice) != 1) {
        printf("Invalid input.\n");
        int ch; while ((ch = getchar()) != '\n' && ch != EOF) {}
        return;
    }
    int ch; while ((ch = getchar()) != '\n' && ch != EOF) {}

    switch (choice) {
        case 1: repeatMode = REPEAT_OFF; printf("Repeat mode: OFF\n"); break;
        case 2: repeatMode = REPEAT_ONE; printf("Repeat mode: ONE\n"); break;
        case 3: repeatMode = REPEAT_ALL; printf("Repeat mode: ALL\n"); break;
        default: printf("Invalid repeat mode. No change made.\n");
    }
}

void showRepeatMode(void) {
    const char *mode = repeatMode == REPEAT_OFF ? "OFF" :
                       repeatMode == REPEAT_ONE ? "ONE" : "ALL";
    printf("Current repeat mode: %s\n", mode);
}

void freePlaylist(void) {
    if (isEmpty()) return;
    Song *temp = head->next;
    while (temp != head) {
        Song *next = temp->next;
        free(temp);
        temp = next;
    }
    free(head);
    head = current = NULL;
}

int main(void) {
    int choice;
    printf("====================================\n");
    printf("       MUSIC PLAYLIST MANAGER       \n");
    printf(" Circular Doubly Linked List in C   \n");
    printf("====================================\n");

    do {
        printf("\n--------------- MENU ---------------\n");
        printf("1. Add song\n");
        printf("2. Delete song\n");
        printf("3. Play current song\n");
        printf("4. Next song\n");
        printf("5. Previous song\n");
        printf("6. Set repeat mode\n");
        printf("7. Display playlist\n");
        printf("8. Show repeat mode\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            int ch; while ((ch = getchar()) != '\n' && ch != EOF) {}
            continue;
        }
        int ch; while ((ch = getchar()) != '\n' && ch != EOF) {}

        switch (choice) {
            case 1: addSong(); break;
            case 2: deleteSong(); break;
            case 3: playCurrent(); break;
            case 4: nextSong(); break;
            case 5: previousSong(); break;
            case 6: setRepeatMode(); break;
            case 7: displayPlaylist(); break;
            case 8: showRepeatMode(); break;
            case 0: freePlaylist(); printf("\nThank you for using Music Playlist Manager!\n"); break;
            default: printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}
