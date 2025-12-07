#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Contact {
    char name[50];
    char phone[20];
    struct Contact* next;
};

struct Contact* head = NULL;

// Add contact
void addContact() {
    struct Contact* newC = malloc(sizeof(struct Contact));

    printf("Enter Name: ");
    scanf("%s", newC->name);

    printf("Enter Phone: ");
    scanf("%s", newC->phone);

    newC->next = head;
    head = newC;

    printf("\nContact Added!\n");
}

// Display contacts
void display() {
    if (!head) {
        printf("\nNo Contacts Found!\n");
        return;
    }

    printf("\n--- CONTACT LIST ---\n");
    struct Contact* temp = head;

    while (temp) {
        printf("Name: %s  | Phone: %s\n", temp->name, temp->phone);
        temp = temp->next;
    }
}

// Search contact
void search() {
    char key[50];
    printf("Enter name to search: ");
    scanf("%s", key);

    struct Contact* temp = head;
    while (temp) {
        if (strcmp(temp->name, key) == 0) {
            printf("\nFOUND!\nName: %s  Phone: %s\n", temp->name, temp->phone);
            return;
        }
        temp = temp->next;
    }
    printf("\nContact Not Found.\n");
}

// Delete contact
void deleteContact() {
    char key[50];
    printf("Enter name to delete: ");
    scanf("%s", key);

    struct Contact *temp = head, *prev = NULL;

    while (temp) {
        if (strcmp(temp->name, key) == 0) {
            if (prev) prev->next = temp->next;
            else head = temp->next;

            printf("\nContact Deleted!\n");
            free(temp);
            return;
        }
        prev = temp;
        temp = temp->next;
    }

    printf("\nContact Not Found.\n");
}

// Update contact
void updateContact() {
    char key[50];
    printf("Enter name to update: ");
    scanf("%s", key);

    struct Contact* temp = head;
    while (temp) {
        if (strcmp(temp->name, key) == 0) {
            printf("Enter New Phone: ");
            scanf("%s", temp->phone);

            printf("\nUpdated Successfully!\n");
            return;
        }
        temp = temp->next;
    }

    printf("\nContact Not Found.\n");
}

// Save contacts to file
void saveToFile() {
    FILE* fp = fopen("contacts.txt", "w");
    if (!fp) {
        printf("Error saving file!\n");
        return;
    }

    struct Contact* temp = head;

    while (temp) {
        fprintf(fp, "%s %s\n", temp->name, temp->phone);
        temp = temp->next;
    }
    fclose(fp);

    printf("\nContacts Saved to File!\n");
}

// Load contacts from file
void loadFromFile() {
    FILE* fp = fopen("contacts.txt", "r");
    if (!fp) return;

    head = NULL;

    struct Contact* newC;
    while (1) {
        newC = malloc(sizeof(struct Contact));
        if (fscanf(fp, "%s %s", newC->name, newC->phone) != 2) {
            free(newC);
            break;
        }
        newC->next = head;
        head = newC;
    }
    fclose(fp);

    printf("\nContacts Loaded from File!\n");
}

int main() {
    int choice;
    loadFromFile();

    while (1) {
        printf("\n--------------------------\n");
        printf("1. Add Contact\n");
        printf("2. Display Contacts\n");
        printf("3. Search Contact\n");
        printf("4. Delete Contact\n");
        printf("5. Update Contact\n");
        printf("6. Save & Exit\n");
        printf("--------------------------\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addContact(); break;
            case 2: display(); break;
            case 3: search(); break;
            case 4: deleteContact(); break;
            case 5: updateContact(); break;
            case 6: saveToFile(); exit(0);
            default: printf("Invalid Choice!\n");
        }
    }
}