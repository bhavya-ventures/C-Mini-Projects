#include <stdio.h>
#include <string.h>

struct Student {
    char name[50];
    int roll;
    float marks;
};
int main() {
    struct Student students[100];
    int count = 0;
    int choice;

    while (1){
        printf("\n---Student Record System---\n");
        printf("1.Add student\n");
        printf("2.View all students\n");
        printf("3.Search students\n");
        printf("4.Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if(choice==4){
            break;
        }
        if(choice == 1){
            printf("Enter name:");
            scanf("%s",students[count].name);

            printf("Enter roll number:");
            scanf("%d", &students[count].roll);

            printf("Enter marks:");
            scanf("%f", &students[count].marks);

            count++;
            printf("Student added successfully!\n");
        }
        if(choice == 2) {
            if(count==0){
                      printf("No student added yet!\n");
            } else {
                      printf("\nRoll\tName\tMarks\n");
                      for (int i = 0; i <count; i++) {
                        printf("%d\t%s\t%.2f\n",students[i].roll, students[i].name, students[i].marks);
                      }
            }
        }
        if(choice == 3) {
            int searchRoll;
            int found = 0;
            printf("Enter roll number to search: ");
            scanf("%d", &searchRoll);

            for (int i = 0; i < count; i++) {
                if(students[i].roll == searchRoll) {
                    printf("Found ! Name: %s, Marks: %.2f\n", students[i].name, students[i].marks);
                    found = 1;
                }
            }
            if (found == 0) {
                printf("Student not found!\n");
            }
        }
    }
    return 0;
}