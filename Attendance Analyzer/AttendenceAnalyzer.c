#include <stdio.h>

#define STUDENTS 10
#define CLASSES 5
#define THRESHOLD 75

int main()
{
    char names[STUDENTS][50];
    char attendance[STUDENTS][CLASSES];
    int present[STUDENTS] = {0};
    float percentage[STUDENTS] = {0};
    int choice, i, j, roll, count;
    int recorded = 0;
    int totalPresent;
    float classAverage;

    printf("====================================\n");
    printf("      PRESENTPRO ATTENDANCE SYSTEM\n");
    printf("====================================\n");

    printf("\nEnter names of 10 students:\n");

    for(i = 0; i < STUDENTS; i++)
    {
        printf("Student %d: ", i + 1);
        fgets( names[i],sizeof(names[i]),stdin);
    }

    do
    {
        printf("\n========== MAIN MENU ==========\n");
        printf("1. Record Attendance\n");
        printf("2. View Attendance Report\n");
        printf("3. Students Below 75%%\n");
        printf("4. Search Student\n");
        printf("5. Class Average Attendance\n");
        printf("6. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                printf("\n--- RECORD ATTENDANCE ---\n");

                for(i = 0; i < STUDENTS; i++)
                {
                    present[i] = 0;

                    printf("\n%s:\n", names[i]);

                    for(j = 0; j < CLASSES; j++)
                    {
                        do
                        {
                            printf("Class %d (P/A): ", j + 1);
                            scanf(" %c", &attendance[i][j]);

                            if(attendance[i][j] != 'P' &&
                               attendance[i][j] != 'p' &&
                               attendance[i][j] != 'A' &&
                               attendance[i][j] != 'a')
                            {
                                printf("Invalid! Enter P or A.\n");
                            }

                        } while(attendance[i][j] != 'P' &&
                                attendance[i][j] != 'p' &&
                                attendance[i][j] != 'A' &&
                                attendance[i][j] != 'a');

                        if(attendance[i][j] == 'P' ||
                           attendance[i][j] == 'p')
                        {
                            present[i]++;
                        }
                    }

                    percentage[i] =
                        (present[i] * 100.0) / CLASSES;
                }

                recorded = 1;
                printf("\nAttendance recorded successfully!\n");
                break;

            case 2:
                if(recorded == 0)
                {
                    printf("\nPlease record attendance first!\n");
                    break;
                }

                printf("\n========== ATTENDANCE REPORT ==========\n");
                printf("Roll\tName\tPresent\tPercentage\tStatus\n");

                for(i = 0; i < STUDENTS; i++)
                {
                    printf("%d\t%s\t%d\t%.2f%%\t",
                           i + 1,
                           names[i],
                           present[i],
                           percentage[i]);

                    if(percentage[i] < THRESHOLD)
                        printf("LOW\n");
                    else
                        printf("SAFE\n");
                }
                break;

            case 3:
                if(recorded == 0)
                {
                    printf("\nPlease record attendance first!\n");
                    break;
                }

                printf("\n--- STUDENTS BELOW 75%% ---\n");

                count = 0;

                for(i = 0; i < STUDENTS; i++)
                {
                    if(percentage[i] < THRESHOLD)
                    {
                        printf("%s : %.2f%%\n",
                               names[i], percentage[i]);
                        count++;
                    }
                }

                if(count == 0)
                {
                    printf("All students have sufficient attendance!\n");
                }
                break;

            case 4:
                if(recorded == 0)
                {
                    printf("\nPlease record attendance first!\n");
                    break;
                }

                printf("\nEnter roll number (1-10): ");
                scanf("%d", &roll);

                if(roll >= 1 && roll <= STUDENTS)
                {
                    i = roll - 1;

                    printf("\nName: %s\n", names[i]);
                    printf("Classes Attended: %d\n", present[i]);
                    printf("Total Classes: %d\n", CLASSES);
                    printf("Attendance: %.2f%%\n", percentage[i]);

                    if(percentage[i] < THRESHOLD)
                        printf("Status: LOW ATTENDANCE\n");
                    else
                        printf("Status: SAFE\n");
                }
                else
                {
                    printf("Invalid roll number!\n");
                }
                break;

            case 5:
                if(recorded == 0)
                {
                    printf("\nPlease record attendance first!\n");
                    break;
                }

                totalPresent = 0;

                for(i = 0; i < STUDENTS; i++)
                {
                    totalPresent += present[i];
                }

                classAverage =
                    (totalPresent * 100.0) /
                    (STUDENTS * CLASSES);

                printf("\nClass Average Attendance: %.2f%%\n",
                       classAverage);
                break;

            case 6:
                printf("\nThank you for using PresentPro!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while(choice != 6);

    return 0;
}
