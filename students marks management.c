#include <stdio.h>
#include <stdlib.h>

struct Node {
    int marks;
    struct Node* next;
};

struct Node* head = NULL;

void insert(int marks) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->marks = marks;
    newNode->next = head;
    head = newNode;

    printf("\nThe marks '%d' have been successfully added to the student record.\n", marks);
}

void display() {
    struct Node* temp = head;

    if (!temp) {
        printf("\nNo student records found. The list is currently empty.\n");
        return;
    }

    printf("\nDisplaying all student marks:\n");

    while (temp) {
        printf("Student Marks: %d\n", temp->marks);
        temp = temp->next;
    }
}

void search(int key) {
    struct Node* temp = head;
    int position = 1;

    while (temp) {
        if (temp->marks == key) {
            printf("\nMarks '%d' found at position %d in the list.\n", key, position);
            return;
        }
        temp = temp->next;
        position++;
    }

    printf("\nMarks '%d' not found in the student records.\n", key);
}

void deleteNode(int key) {
    struct Node *temp = head, *prev = NULL;

    if (temp && temp->marks == key) {
        head = temp->next;
        free(temp);
        printf("\nMarks '%d' deleted successfully from the record.\n", key);
        return;
    }

    while (temp && temp->marks != key) {
        prev = temp;
        temp = temp->next;
    }

    if (!temp) {
        printf("\nMarks '%d' not found. Deletion failed.\n", key);
        return;
    }

    prev->next = temp->next;
    free(temp);

    printf("\nMarks '%d' deleted successfully from the record.\n", key);
}
int count() {
    int c = 0;
    struct Node* temp = head;
    while (temp) {
        c++;
        temp = temp->next;
    }
    return c;
}

int sum() {
    int s = 0;
    struct Node* temp = head;
    while (temp) {
        s += temp->marks;
        temp = temp->next;
    }
    return s;
}

int findMin() {
    struct Node* temp = head;
    int min = temp->marks;

    while (temp) {
        if (temp->marks < min)
            min = temp->marks;
        temp = temp->next;
    }
    return min;
}
int findMax() {
    struct Node* temp = head;
    int max = temp->marks;

    while (temp) {
        if (temp->marks > max)
            max = temp->marks;
        temp = temp->next;
    }
    return max;
}

int main() {
    int choice, val;

    printf("Student Marks Management System\n");

    while (1) {
        printf("\nSelect an operation:\n");
        printf("1. Add Student Marks\n");
        printf("2. Display All Student Marks\n");
        printf("3. Search for Marks\n");
        printf("4. Delete Marks\n");
        printf("5. Display Minimum and Maximum Marks\n");
        printf("6. Count Total Students\n");
        printf("7. Calculate Average Marks\n");
        printf("0. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
            {
                int n, i;
                printf("Enter how many student marks you want to add: ");
                scanf("%d", &n);

                for(i = 1; i <= n; i++) {
                    printf("Enter marks for student %d: ", i);
                    scanf("%d", &val);
                    insert(val);
                }
                break;
            }

            case 2:
                display();
                break;

            case 3:
                printf("Enter marks to search: ");
                scanf("%d", &val);
                search(val);
                break;

            case 4:
                printf("Enter marks to delete: ");
                scanf("%d", &val);
                deleteNode(val);
                break;

            case 5:
                if (head == NULL) {
                    printf("No data available.\n");
                    break;
                }
                printf("Minimum Marks: %d\n", findMin());
                printf("Maximum Marks: %d\n", findMax());
                break;

            case 6:
                printf("Total number of students: %d\n", count());
                break;

            case 7:
                if (head == NULL) {
                    printf("No data available.\n");
                    break;
                }
                printf("Average Marks: %.2f\n", (float)sum() / count());
                break;

            case 0:
                printf("Exiting program.\n");
                exit(0);

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}
