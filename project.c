//Music Playlist Manager
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 100
#define RECENT 5
#define CATALOG_SIZE 16

/* ---------- SONG CATALOG STRUCTURE ---------- */
struct SongCatalog {
    char name[50];
    char artist[50];
    char path[100];
};

/* ---------- PLAYLIST NODE (DOUBLY LINKED LIST) ---------- */
struct Song {
    int id, isFavorite, playCount;
    char name[50], artist[50], path[100];
    struct Song *prev, *next;
};

/* ---------- GLOBAL VARIABLES ---------- */
struct Song *head = NULL, *tail = NULL;
struct Song *recent[RECENT];
int recentCount = 0, songId = 1;

/* ---------- PREDEFINED SONG CATALOG ---------- */
struct SongCatalog catalog[CATALOG_SIZE] = {
    {"Waka Waka", "Shakira", "music/waka_waka.mp3"},
    {"Rasputin", "Boney M.", "music/rasputin.mp3"},
    {"Tokyo Drift", "Teriyaki Boyz", "music/tokyo_drift.mp3"},
    {"Levitating", "Dua Lipa", "music/levitating.mp3"},
    {"Believer", "Imagine Dragons", "music/believer.mp3"},
    {"Bella Ciao", "Manu Pilas", "music/bella_ciao.mp3"},
    {"Dhurandhar - Title Track", "Ranveer Singh, Hanumankind, Aditya Dhar", "music/dhurandhar_title.mp3"},
    {"Yeh Raatein Yeh Mausam", "Kishore Kumar", "music/raate_yeh_mausam.mp3"},
    {"Kesariya", "Arijit Singh", "music/kesariya.mp3"},
    {"Kanmani Anbodu", "Ilaiyaraaja", "music/kanmani_anbodu.mp3"},
    {"Kiliye Kiliye", "S. Janaki", "music/kiliye_kiliye.mp3"},
    {"Jotheyalli Jotheyalli", "S. P. Balasubrahmanyam", "music/jotheyali.mp3"},
    {"Naguva Nayana", "S. P. Balasubrahmanyam", "music/naguva_nayana.mp3"},
    {"Singara Siriye", "Vijay Prakash", "music/singara_siriye.mp3"},
    {"Samajavaragamana", "Sid Sriram", "music/samajavaragamana.mp3"},
    {"Maate Vinadhuga", "Sid Sriram", "music/maate_vinadhuga.mp3"}
};

/* ---------- ADD TO RECENTLY PLAYED ---------- */
void addRecent(struct Song *s) {
    if (recentCount < RECENT)
        recent[recentCount++] = s;
    else {
        for (int i = 1; i < RECENT; i++)
            recent[i - 1] = recent[i];
        recent[RECENT - 1] = s;
    }
}

/* ---------- PLAY SONG USING OS ---------- */
void playSong(struct Song *s) {
    s->playCount++;
    addRecent(s);

    printf("\nNow Playing: %s - %s", s->name, s->artist);
    if (s->isFavorite) printf("  [Fav]");
    printf("\n");

#ifdef _WIN32
    char cmd[200] = "start \"\" ";
#else
    char cmd[200] = "xdg-open ";    //X Desktop Group:to open .mp3 file
#endif
    strcat(cmd, s->path);
    system(cmd);
}

/* ---------- DISPLAY SONG CATALOG ---------- */
void displayCatalog() {
    printf("\n---------- SONG CATALOG ----------\n");
    for (int i = 0; i < CATALOG_SIZE; i++)
        printf("%2d. %-30s - %s\n", i + 1, catalog[i].name, catalog[i].artist);
}

/* ---------- CREATE PLAYLIST NODE FROM CATALOG ---------- */
struct Song* createFromCatalog(int index) {
    struct Song *s = malloc(sizeof(struct Song));
    s->id = songId++;
    s->isFavorite = s->playCount = 0;
    strcpy(s->name, catalog[index].name);
    strcpy(s->artist, catalog[index].artist);
    strcpy(s->path, catalog[index].path);
    s->prev = s->next = NULL;
    return s;
}

/* ---------- INSERT AT SPECIFIC POSITION ---------- */
void insertAtPosition(struct Song *s, int pos) {
    /* Case 1: If playlist is empty OR position is 1 or less,
       insert the song at the beginning */
    if (!head || pos <= 1) {
        s->next = head;        // New node points to current first node
        if (head) head->prev = s;  // Current first node points back to new node
        head = s;                 // Update head to new node
        if (!tail) tail = s;    // If list was empty, tail also points to new node
        return;
    }
     /* Case 2: Insertion in middle or end */
    struct Song *t = head;
    /* Traverse to the node just before the required position
       Stop early if end of list is reached */
    for (int i = 1; i < pos - 1 && t->next; i++)
        t = t->next;

    s->next = t->next;     // New node points to next node
    if (t->next) t->next->prev = s;// Next node points back to new node
    t->next = s;             // Previous node points to new node
    s->prev = t;             // New node points back to previous node
    /* If inserted at the end, update tail */
    if (!s->next) tail = s;
}

/* ---------- SINGLE INSERT FROM CATALOG ---------- */
void insertSingleFromCatalog() {
    int choice, pos;
    displayCatalog();

    printf("Enter song number to insert: ");
    scanf("%d", &choice);
    printf("Enter position in playlist: ");
    scanf("%d", &pos);

    if (choice < 1 || choice > CATALOG_SIZE) {
        printf("Invalid choice!\n");
        return;
    }

    insertAtPosition(createFromCatalog(choice - 1), pos);
    printf("Song inserted successfully.\n");
}

/* ---------- BULK INSERT FROM CATALOG ---------- */
void bulkInsertFromCatalog() {
    int count, pos, choice;
    displayCatalog();

    printf("How many songs to insert: ");
    scanf("%d", &count);
    printf("Starting position: ");
    scanf("%d", &pos);

    for (int i = 0; i < count; i++) {
        printf("Enter song number %d: ", i + 1);
        scanf("%d", &choice);
        if (choice >= 1 && choice <= CATALOG_SIZE)
            insertAtPosition(createFromCatalog(choice - 1), pos++);
    }
    printf("Songs inserted successfully.\n");
}

/* ---------- DISPLAY PLAYLIST ---------- */
void displayPlaylist() {
    int i = 1;
    printf("\n---------- PLAYLIST ----------\n");
    for (struct Song *t = head; t; t = t->next) {
        printf("%2d. %-30s - %s", i++, t->name, t->artist);
        if (t->isFavorite) printf("  [Fav]");
        printf("\n");
    }
}

/* ---------- DELETE BY ID ---------- */
void deleteByID() {
    int id;
    printf("Enter Song ID to delete: ");
    scanf("%d", &id);

    struct Song *t = head;  // Temporary pointer to traverse the playlist
    /* Traverse the playlist until the song with given ID is found
       or until end of list is reached */
    while (t && t->id != id) t = t->next;
    /* If song is not found, exit the function */
    if (!t) return;
     /* If the song to be deleted is the first node */
    if (t == head)
    head = t->next;    // Move head to next node
    /* If the song to be deleted is the last node */
    if (t == tail)
    tail = t->prev;    
    /* If there is a next node, update its previous pointer */
    if (t->prev) t->prev->next = t->next;
    if (t->next) t->next->prev = t->prev;
    free(t);
}

/* ---------- DELETE BY POSITION ---------- */
void deleteAtPosition() {
    int pos, i = 1;
    printf("Enter position to delete: ");
    scanf("%d", &pos);

    struct Song *t = head;
    while (t && i++ < pos) t = t->next;
    if (!t) return;

    if (t == head) head = t->next;
    if (t == tail) tail = t->prev;
    if (t->prev) t->prev->next = t->next;
    if (t->next) t->next->prev = t->prev;
    free(t);
}

/*
   Builds an array of song pointers from the playlist.
   If favOnly is 1, only favorite songs are added to the array.
   Returns the total number of songs added to the array.
*/
int buildArray(struct Song *arr[], int favOnly) {
    int n = 0;
    for (struct Song *t = head; t; t = t->next)
        if (!favOnly || t->isFavorite)
            arr[n++] = t;
    return n;
}

/* ---------- Fisher–Yates Shuffle Algorithm (O(n)) ---------- */
void shuffle(struct Song *arr[], int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        struct Song *tmp = arr[i];
        arr[i] = arr[j];
        arr[j] = tmp;
    }
}
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* ----- Controls playback, navigation and favorites during play ----- */
void playController(struct Song *arr[], int n) {
    int i = 0;
    char ch;

    while (i >= 0 && i < n) {
        playSong(arr[i]);

        printf("[n]Next [p]Prev [f]Fav [q]Quit : ");
        clearInputBuffer();          // ensure clean input
        ch = getchar();

        if (ch == 'f') {
            arr[i]->isFavorite ^= 1;

            if (arr[i]->isFavorite)
                printf("Song added to favorites\n");
            else
                printf("Song removed from favorites\n");

            continue;               // keep playing same song
        }

        if (ch == 'n') {
            i++;
        }
        else if (ch == 'p') {
            i--;
        }
        else if (ch == 'q') {
            return;                 // exit playback
        }
    }

    /* ---------- Playlist completion handling ---------- */
    printf("\nPlaylist completed.\n");
    printf("Press r to replay playlist or any other key to return to menu: ");
    clearInputBuffer();
    if (getchar() == 'r')
        playController(arr, n);
}

/* ---------- PLAY MODES ---------- */
void playNormal() {
    struct Song *arr[MAX];
    int n = buildArray(arr, 0);
    if (n) playController(arr, n);
}

void playShuffle(int favOnly) {
    struct Song *arr[MAX];
    int n = buildArray(arr, favOnly);
    if (!n) return;
    shuffle(arr, n);
    playController(arr, n);
}

/* ---------- MOST PLAYED ---------- */
void mostPlayed() {
    struct Song *m = NULL;
    for (struct Song *t = head; t; t = t->next)
        if (!m || t->playCount > m->playCount) m = t;
    if (m) printf("Most Played: %s (%d times)\n", m->name, m->playCount);
}

/* ---------- RECENTLY PLAYED ---------- */
void showRecent() {
    printf("\nRecently Played:\n");
    for (int i = recentCount - 1; i >= 0; i--)
        printf("%s\n", recent[i]->name);
}

/* ---------- MAIN FUNCTION ---------- */
int main() {
    int ch;
    srand(time(NULL));

    while (1) {
        printf("\n========== MUSIC PLAYLIST MANAGER ==========\n");
        printf("1. Display Song Catalog\n");
        printf("2. Insert ONE Song from Catalog\n");
        printf("3. Insert MULTIPLE Songs from Catalog\n");
        printf("4. Display Playlist\n");
        printf("5. Delete Song by ID\n");
        printf("6. Delete Song by Position\n");
        printf("7. Play Normal\n");
        printf("8. Play Shuffle\n");
        printf("9. Play Shuffle Favorites\n");
        printf("10. Most Played Song\n");
        printf("11. Recently Played\n");
        printf("12. Exit\n");
        printf("Enter your choice: ");

        scanf("%d", &ch);

        switch (ch) {
            case 1: displayCatalog(); break;
            case 2: insertSingleFromCatalog(); break;
            case 3: bulkInsertFromCatalog(); break;
            case 4: displayPlaylist(); break;
            case 5: deleteByID(); break;
            case 6: deleteAtPosition(); break;
            case 7: playNormal(); break;
            case 8: playShuffle(0); break;
            case 9: playShuffle(1); break;
            case 10: mostPlayed(); break;
            case 11: showRecent(); break;
            case 12: return 0;
            default: printf("Invalid choice!\n");
        }
    }
}