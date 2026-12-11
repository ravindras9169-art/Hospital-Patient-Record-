#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Patient {
    int id;
    char name[50];
    int age;
    char disease[50];
    struct Patient* next;
};

struct Patient* head = NULL;

void addPatient() {
    struct Patient* p = (struct Patient*)malloc(sizeof(struct Patient));
    printf("ID: ");
    scanf("%d", &p->id);
    printf("Name: ");
    scanf("%s", p->name);
    printf("Age: ");
    scanf("%d", &p->age);
    printf("Disease: ");
    scanf("%s", p->disease);

    p->next = head;
    head = p;
    printf("Patient Added!\n");
}

void display() {
    if (head == NULL) {
        printf("No records.\n");
        return;
    }
    printf("\nID\tName\tAge\tDisease\n");
    for (struct Patient* t = head; t != NULL; t = t->next) {
        printf("%d\t%s\t%d\t%s\n", t->id, t->name, t->age, t->disease);
    }
}

void searchPatient() {
    int id;
    printf("Enter ID to search: ");
    scanf("%d", &id);
    for (struct Patient* t = head; t != NULL; t = t->next) {
        if (t->id == id) {
            printf("Found -> Name: %s, Age: %d, Disease: %s\n", t->name, t->age, t->disease);
            return;
        }
    }
    printf("Patient not found.\n");
}

void sortPatients() {
    if (head == NULL || head->next == NULL) return;
    for (struct Patient* i = head; i->next != NULL; i = i->next) {
        for (struct Patient* j = i->next; j != NULL; j = j->next) {
            if (i->id > j->id) {
                int tempId = i->id;
                i->id = j->id;
                j->id = tempId;

                char tempName[50];
                strcpy(tempName, i->name);
                strcpy(i->name, j->name);
                strcpy(j->name, tempName);

                int tempAge = i->age;
                i->age = j->age;
                j->age = tempAge;

                char tempDisease[50];
                strcpy(tempDisease, i->disease);
                strcpy(i->disease, j->disease);
                strcpy(j->disease, tempDisease);
            }
        }
    }
    printf("Sorted by ID!\n");
}

void deletePatient() {
    int id;
    printf("Enter ID to delete: ");
    scanf("%d", &id);
    struct Patient *curr = head, *prev = NULL;

    while (curr != NULL && curr->id != id) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == NULL) {
        printf("Not found.\n");
        return;
    }

    if (prev == NULL) head = curr->next;
    else prev->next = curr->next;

    free(curr);
    printf("Deleted!\n");
}

int main() {
    int choice;
    while (1) {
        printf("\n1.Add  2.Display  3.Search  4.Sort  5.Delete  0.Exit\nChoice: ");
        scanf("%d", &choice);
        if (choice == 0) break;
        if (choice == 1) addPatient();
        else if (choice == 2) display();
        else if (choice == 3) searchPatient();
        else if (choice == 4) sortPatients();
        else if (choice == 5) deletePatient();
    }
    return 0;
}
