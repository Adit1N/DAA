#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct {
    int id, start, end, priority;
    char name[50];
} Event;

Event e[MAX], temp[MAX];
int n = 0;

//---------- INPUT AND TIME ----------

int getInt(char *msg, int min, int max) {
    char s[100], extra;
    int x;

    while (1) {
        printf("%s", msg);
        fgets(s, sizeof(s), stdin);

        if (sscanf(s, "%d %c", &x, &extra) == 1 &&
            x >= min && x <= max)
            return x;

        printf("Invalid input!\n");
    }
}

int getTime(char *msg) {
    char s[100], extra;
    int h, m;

    while (1) {
        printf("%s", msg);
        fgets(s, sizeof(s), stdin);

        if (sscanf(s, "%d:%d %c", &h, &m, &extra) == 2 &&
            h >= 8 && h <= 18 && m >= 0 && m <= 59 &&
            !(h == 18 && m > 0))
            return h * 60 + m;

        printf("Enter time between 08:00 and 18:00.\n");
    }
}

void showTime(int t) {
    printf("%02d:%02d", t / 60, t % 60);
}

//---------- FILE HANDLING ----------

void save() {
    FILE *f = fopen("events.txt", "w");
    if (!f) {
        printf("File saving failed!\n");
        return;
    }

    for (int i = 0; i < n; i++)
        fprintf(f, "%d|%s|%d|%d|%d\n",
                e[i].id, e[i].name, e[i].start,
                e[i].end, e[i].priority);

    fclose(f);
}

void load() {
    FILE *f = fopen("events.txt", "r");
    char line[150], name[50];
    int id, s, en, p;

    if (!f) return;

    while (n < MAX && fgets(line, sizeof(line), f)) {
        if (sscanf(line, "%d|%49[^|]|%d|%d|%d",
                   &id, name, &s, &en, &p) == 5 &&
            id > 0 && s >= 480 && en <= 1080 &&
            s < en && p >= 1 && p <= 10) {

            e[n] = (Event){id, s, en, p, ""};
            strcpy(e[n].name, name);
            n++;
        }
    }

    fclose(f);
}

//---------- EVENT MANAGEMENT ----------

void addEvent() {
    if (n == MAX) {
        printf("Event limit reached!\n");
        return;
    }

    int id = 1;
    for (int i = 0; i < n; i++)
        if (e[i].id >= id) id = e[i].id + 1;

    Event x;
    x.id = id;

    printf("Enter event name: ");
    fgets(x.name, sizeof(x.name), stdin);
    x.name[strcspn(x.name, "\n")] = '\0';

    if (!x.name[0] || strchr(x.name, '|')) {
        printf("Invalid event name!\n");
        return;
    }

    x.start = getTime("Start time (HH:MM): ");
    x.end = getTime("End time (HH:MM): ");

    if (x.end <= x.start) {
        printf("End time must be after start time!\n");
        return;
    }

    x.priority = getInt("Priority (1-10): ", 1, 10);

    e[n++] = x;
    save();

    printf("Event added! ID: %d\n", id);
}

void display() {
    if (!n) {
        printf("No events available.\n");
        return;
    }

    printf("\n%-5s %-22s %-10s %-10s %-8s\n",
           "ID", "NAME", "START", "END", "PRIORITY");

    for (int i = 0; i < n; i++) {
        printf("%-5d %-20s ", e[i].id, e[i].name);
        showTime(e[i].start);
        printf("   ");
        showTime(e[i].end);
        printf("   %-8d\n", e[i].priority);
    }
}

int cmpID(const void *a, const void *b) {
    Event *x = (Event *)a, *y = (Event *)b;
    return (x->id > y->id) - (x->id < y->id);
}

void search() {
    Event a[MAX];
    memcpy(a, e, n * sizeof(Event));
    qsort(a, n, sizeof(Event), cmpID);

    int id = getInt("Enter event ID: ", 1, 1000000);
    int l = 0, r = n - 1;

    while (l <= r) {
        int m = l + (r - l) / 2;

        if (a[m].id == id) {
            printf("Found: %s | ", a[m].name);
            showTime(a[m].start);
            printf(" - ");
            showTime(a[m].end);
            printf(" | Priority: %d\n", a[m].priority);
            return;
        }

        if (a[m].id < id) l = m + 1;
        else r = m - 1;
    }

    printf("Event not found!\n");
}

void cancel() {
    int id = getInt("Enter event ID to cancel: ", 1, 1000000);

    for (int i = 0; i < n; i++) {
        if (e[i].id == id) {
            for (int j = i; j < n - 1; j++)
                e[j] = e[j + 1];

            n--;
            save();
            printf("Event cancelled!\n");
            return;
        }
    }

    printf("Event not found!\n");
}

//---------- MERGE SORT ----------

int before(Event a, Event b) {
    if (a.end != b.end) return a.end < b.end;
    if (a.start != b.start) return a.start < b.start;
    return a.id < b.id;
}

void merge(Event a[], int l, int m, int r) {
    int i = l, j = m + 1, k = l;

    while (i <= m && j <= r)
        temp[k++] = before(a[i], a[j]) ? a[i++] : a[j++];

    while (i <= m) temp[k++] = a[i++];
    while (j <= r) temp[k++] = a[j++];

    for (i = l; i <= r; i++)
        a[i] = temp[i];
}

void mergeSort(Event a[], int l, int r) {
    if (l >= r) return;

    int m = l + (r - l) / 2;
    mergeSort(a, l, m);
    mergeSort(a, m + 1, r);
    merge(a, l, m, r);
}

//---------- SCHEDULE DISPLAY ----------

void printSchedule(Event a[], int selected[], int count) {
    if (!count) {
        printf("No events selected.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        Event x = a[selected[i]];

        printf("%d. %s | ", x.id, x.name);
        showTime(x.start);
        printf(" - ");
        showTime(x.end);
        printf(" | Priority: %d\n", x.priority);
    }
}

//---------- GREEDY ACTIVITY SELECTION ----------

void greedy() {
    Event a[MAX];
    int selected[MAX], count = 0, lastEnd = 480;

    memcpy(a, e, n * sizeof(Event));
    mergeSort(a, 0, n - 1);

    for (int i = 0; i < n; i++) {
        if (a[i].start >= lastEnd) {
            selected[count++] = i;
            lastEnd = a[i].end;
        }
    }

    printf("\nMaximum number of events: %d\n", count);
    printSchedule(a, selected, count);
}

//---------- WEIGHTED INTERVAL SCHEDULING (DP) ----------

void weightedDP() {
    Event a[MAX];
    int p[MAX], selected[MAX], count = 0;
    int dp[MAX + 1] = {0};

    memcpy(a, e, n * sizeof(Event));
    mergeSort(a, 0, n - 1);

    for (int i = 0; i < n; i++) {
        int l = 0, r = i - 1, pos = 0;

        while (l <= r) {
            int m = l + (r - l) / 2;

            if (a[m].end <= a[i].start) {
                pos = m + 1;
                l = m + 1;
            } else {
                r = m - 1;
            }
        }

        p[i] = pos;

        int include = a[i].priority + dp[pos];
        int exclude = dp[i];

        dp[i + 1] = include > exclude ? include : exclude;
    }

    //Reconstruct optimal schedule
    int i = n;

    while (i > 0) {
        int include = a[i - 1].priority + dp[p[i - 1]];

        if (include > dp[i - 1]) {
            selected[count++] = i - 1;
            i = p[i - 1];
        } else {
            i--;
        }
    }

    for (int j = 0; j < count / 2; j++) {
        int t = selected[j];
        selected[j] = selected[count - 1 - j];
        selected[count - 1 - j] = t;
    }

    printf("\nMaximum priority score: %d\n", dp[n]);
    printSchedule(a, selected, count);
}

//---------- MENUS ----------

void scheduleMenu() {
    int c;

    do {
        printf("\n1. Maximum Number of Events (Greedy)\n");
        printf("2. Maximum Priority Score (DP)\n");
        printf("3. Back\n");

        c = getInt("Choice: ", 1, 3);

        if (c == 1) greedy();
        if (c == 2) weightedDP();

    } while (c != 3);
}

int main() {
    load();

    int c;

    do {
        printf("\n===== COLLEGE EVENT SCHEDULER =====\n");
        printf("1. Add Event\n");
        printf("2. Display Events\n");
        printf("3. Search Event\n");
        printf("4. Cancel Event\n");
        printf("5. Generate Schedule\n");
        printf("6. Exit\n");

        c = getInt("Enter choice: ", 1, 6);

        switch (c) {
            case 1: addEvent(); break;
            case 2: display(); break;
            case 3: search(); break;
            case 4: cancel(); break;
            case 5: scheduleMenu(); break;
            case 6:
                save();
                printf("Program closed.\n");
                break;
        }

    } while (c != 6);

    return 0;
}