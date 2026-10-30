#include <stdio.h>  //gives function such as printf()scanf()getchar()fopen()fclose()fread()fwrite()
#include <stdlib.h> // used for things such as exit(0)

struct student
{
    int rollno;
    char name[50]; // because C strings need a special ending character '\0'therefore validation later limits the actual name to 49 characters
    float marks;
}; // this semicolon is needed coz struct itself is a declaration

void clearbuffer()//it repeatedly uses getchar() to read and discard characters until it reaches '\n' or EOF. so all remaining characters entered on that line are removed
{
    int ch; // it will temporarily store each character that getchar() reads and we used int coz getchar() returns int
    while ((ch = getchar()) != '\n' && ch != EOF); // Keeps reading characters while the ch is not Enter AND is not EOF.
}

int inputrollno(int *rollno)// this checks whether the input contains only digits
                            //has at most 10 digits
{                            //lies within the valid integer range
    int ch;//same as above
    int digits = 0; // count how many digits entered
    long long value = 0;//value stores the actual numerical value formed from the characters entered by the user

    while ((ch = getchar()) != '\n' && ch != EOF)// same as above
    {
        if (ch < '0' || ch > '9') //checks whether the entered character is not a digit that is 1 to 9
        {                          //AND cannot be used because a character cannot be smaller than 0 and greater than 9 at the same time
            clearbuffer();         //if an invalid character is found, this function clears the remaining characters from the input buffer
            return 0;
        }

        digits++; //every time a valid digit is found the digit counter increases by 1

        if (digits > 10)
        {
            clearbuffer();
            return 0;
        }

        value = value * 10 + (ch - '0');// this converts characters like '1', '2', '3' into the actual number 123
    }

    if (digits == 0)
        return 0;

    if (value < 1 || value > 2147483647)
        return 0;

    *rollno = (int)value;//this converts value from long long to int

    return 1;
}
int inputname(char name[]) // receives the name as a character array
{
    int i;
    int ch;

    i = 0;

    while (i < 49)
    {
        ch = getchar(); // getchar() takes one character from the keyboard and stores it in ch

        if (ch == '\n' || ch == EOF) // if no more input exit the while loop
            break;

        name[i] = ch; // put the character we just read into the name array at position i
        i++;
    }

    name[i] = '\0'; //'\0' tells C that the string ends here

    if (i == 49 && ch != '\n' && ch != EOF) // this means we reached the maximum name length, but the user is still entering more characters
    {
        ch = getchar(); // read one additional character to check whether there really is extra input

        if (ch != '\n' && ch != EOF) // if that extra character is not Enter and not EOF, then there are still characters remaining
        {
            clearbuffer(); // it removes the remaining unwanted characters from the input buffer
            return 0;
        }
    }

    return 1;
}
int validname(char name[]) // it checks is the name non-empty and made only of letters and spaces
{
    int i;

    i = 0;

    if (name[0] == '\0') // first character is \0 or not
        return 0;

    while (name[i] != '\0')// until name ends
    {
        if (!((name[i] >= 'A' && name[i] <= 'Z') || (name[i] >= 'a' && name[i] <= 'z') || name[i] == ' '))//checks that name[i] contains only uppercase  lowercase  or a space if it contains anything else, ! makes the condition true and return 0 marks the name as invalid
        {
            return 0;
        }

        i++;
    }

    return 1;
}
int rollexists(int roll_no) // checks whether a particular roll number already exists
{
    FILE *fp;
    struct student s;

    fp = fopen("students.txt", "rb");

    if (fp == NULL)
        return 0;

    while (fread(&s, sizeof(s), 1, fp) == 1) //&s  where the read data should be stored ,sizeof(s) size of one Student record,1  read one record ,fp  from which file    ,== 1 means the read was successful
    {
        if (s.rollno == roll_no)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);

    return 0;
}
void createfile()
{
    FILE *fp;
    struct student s;
    int attempts;

    attempts = 0;

    while (attempts < 3)
    {
        printf("\nEnter Roll No: ");

        if (!inputrollno(&s.rollno)) // if inputrollno() does NOT return 1 then the input is invalid
        {
            printf("Invalid Roll No! Enter a number between 1 and 2147483647.\n");
            attempts++;
            continue; // immediately go back to the beginning of the while loop
        }

        if (rollexists(s.rollno)) // if that function returns 1 the roll number is already present
        {
            printf("Roll No already exists! Try another Roll No.\n");
            attempts++;
            continue;
        }

        break; // exit the current while loop
    }

    if (attempts == 3)
    {
        printf("3 wrong attempts. Returning to main menu.\n");
        return;
    }

    attempts = 0; // reset attempts because this a new validation  for the name

    while (attempts < 3)
    {
        printf("Enter Name (maximum 49 characters): ");

        if (!inputname(s.name))
        {
            printf("Invalid Name! Name must not exceed 49 characters.\n");
            attempts++;
            continue;
        }

        if (validname(s.name))
            break;

        printf("Invalid Name! Name should contain only letters and spaces.\n");
        attempts++;
    }

    if (attempts == 3)
    {
        printf("3 wrong attempts. Returning to main menu.\n");
        return;
    }

    attempts = 0; // for marks now

    while (attempts < 3)
    {
        printf("Enter Marks: ");

        if (scanf("%f", &s.marks) != 1) // scanf() 1 when successfully read a float,something other than 1 thrn invalid input
        {
            printf("Invalid Marks!\n");
            clearbuffer(); // if invalid input was entered, clear the unwanted characters from the input buffe
            attempts++;
            continue;
        }

        clearbuffer();

        if (s.marks >= 0 && s.marks <= 100)
            break;

        printf("Marks must be between 0 and 100!\n");
        attempts++;
    }

    if (attempts == 3)
    {
        printf("3 wrong attempts. Returning to main menu.\n");
        return;
    }

    fp = fopen("students.txt", "ab");

    if (fp == NULL)
    {
        printf("File error!\n");
        return;
    }

    fwrite(&s, sizeof(s), 1, fp);

    fclose(fp);

    printf("Record Created Successfully!\n");
}
void readfile()
{
    FILE *fp;
    struct student s;
    int found;

    found = 0;

    fp = fopen("students.txt", "rb");

    if (fp == NULL)
    {
        printf("No records found!\n");
        return;
    }

    while (fread(&s, sizeof(s), 1, fp) == 1)
    {
        found = 1;

        printf("\nRoll No: %d", s.rollno);
        printf("\nName: %s", s.name);
        printf("\nMarks: %.2f\n", s.marks); //.2 means show 2 digits after the decimal
    }

    if (!found)
        printf("No records found!\n");

    fclose(fp);
}
void updatefile()
{
    FILE *fp;
    struct student s;

    int roll_no;
    int found;
    int attempts;
    int choice; // stores Name ,Marks , Both ,  Cancel
    int i;

    char newname[50];
    float newmarks;

    found = 0;
    attempts = 0;

    while (attempts < 3)
    {
        fp = fopen("students.txt", "rb+"); // need both reading and writing coz we are going to find a record and then update it

        if (fp == NULL)
        {
            printf("No records found!\n");
            return;
        }

        printf("\nEnter Roll No to update: ");

        if (!inputrollno(&roll_no)) // validating roll no
        {
            printf("Invalid Roll No! Enter a number between 1 and 2147483647.\n");
            fclose(fp);
            attempts++;
            continue; // skip the remaining loop and start the next attempt
        }

        while (fread(&s, sizeof(s), 1, fp) == 1) // inside loop ka meaning Read one complete student record from the file and put it into s
        {
            if (s.rollno == roll_no)
            {
                found = 1;
                break;
            }
        }

        if (found)
            break; // exit the searching loop

        fclose(fp);

        attempts++;

        if (attempts < 3)
            printf("Record Not Found! Try again.\n");
    }

    if (!found)
    {
        printf("3 wrong attempts. Returning to main menu.\n");
        return;
    }

    printf("\nCurrent Record:");
    printf("\nRoll No: %d", s.rollno);
    printf("\nName: %s", s.name);
    printf("\nMarks: %.2f\n", s.marks);

    attempts = 0;

while (attempts < 3)
{
    char extra;

    printf("\n1. Update Name");
    printf("\n2. Update Marks");
    printf("\n3. Update Both");
    printf("\n4. Cancel");
    printf("\nEnter your choice: ");

    if (scanf("%d", &choice) != 1)
    {
        printf("Invalid choice! Enter a number from 1 to 4.\n");
        clearbuffer();
        attempts++;
        continue;
    }

    extra = getchar();

    if (extra != '\n')
    {
        printf("Invalid choice! Enter only one choice.\n");
        clearbuffer();
        attempts++;
        continue;
    }

    if (choice < 1 || choice > 4)
    {
        printf("Invalid choice! Enter a number from 1 to 4.\n");
        attempts++;
        continue;
    }

    break;
}

if (attempts == 3)
{
    printf("3 wrong attempts. Returning to main menu.\n");
    fclose(fp);
    return;
}

    if (choice == 1) // update name
    {
        attempts = 0;

        while (attempts < 3)
        {
            printf("Enter New Name (maximum 49 characters): ");

            if (!inputname(newname))
            {
                printf("Invalid Name! Name must not exceed 49 characters.\n");
                attempts++;
                continue;
            }

            if (validname(newname))
                break;

            printf("Invalid Name! Name should contain only letters and spaces.\n");
            attempts++;
        }

        if (attempts == 3)
        {
            printf("3 wrong attempts. Returning to main menu.\n");
            fclose(fp);
            return;
        }

        i = 0;

        while (newname[i] != '\0') // Keep copying until the end of the string
        {
            s.name[i] = newname[i];
            i++;
        }

        s.name[i] = '\0'; // puts the string-ending character at the end.

        fseek(fp, -(long)sizeof(s), SEEK_CUR); // When fread() found the record, the file pointer had moved after that record
                                         //  it means Seek from Current position
                                         // SEEK_CUR is a position reference used by fseek()
        fwrite(&s, sizeof(s), 1, fp);

        printf("Name Updated Successfully!\n");
    }

    else if (choice == 2) // update marks
    {
        attempts = 0;

        while (attempts < 3)
        {
            printf("Enter New Marks: ");

            if (scanf("%f", &newmarks) != 1)
            {
                printf("Invalid Marks!\n");
                clearbuffer();
                attempts++;
                continue;
            }

            clearbuffer();

            if (newmarks >= 0 && newmarks <= 100)
                break;

            printf("Marks must be between 0 and 100!\n");
            attempts++;
        }

        if (attempts == 3)
        {
            printf("3 wrong attempts. Returning to main menu.\n");
            fclose(fp);
            return;
        }

        s.marks = newmarks;

        fseek(fp, -(long)sizeof(s), SEEK_CUR);

        fwrite(&s, sizeof(s), 1, fp);

        printf("Marks Updated Successfully!\n");
    }

    else if (choice == 3)
    { // same name validation
        attempts = 0;

        while (attempts < 3)
        {
            printf("Enter New Name (maximum 49 characters): ");

            if (!inputname(newname))
            {
                printf("Invalid Name! Name must not exceed 49 characters.\n");
                attempts++;
                continue;
            }

            if (validname(newname))
                break;

            printf("Invalid Name! Name should contain only letters and spaces.\n");
            attempts++;
        }

        if (attempts == 3)
        {
            printf("3 wrong attempts. Returning to main menu.\n");
            fclose(fp);
            return;
        }

        attempts = 0;

        while (attempts < 3)
        {
            printf("Enter New Marks: ");

            if (scanf("%f", &newmarks) != 1)
            {
                printf("Invalid Marks!\n");
                clearbuffer();
                attempts++;
                continue;
            }

            clearbuffer();

            if (newmarks >= 0 && newmarks <= 100)
                break;

            printf("Marks must be between 0 and 100!\n");
            attempts++;
        }

        if (attempts == 3)
        {
            printf("3 wrong attempts. Returning to main menu.\n");
            fclose(fp);
            return;
        }

        i = 0;

        while (newname[i] != '\0')
        {
            s.name[i] = newname[i];
            i++;
        }

        s.name[i] = '\0';

        s.marks = newmarks;

        fseek(fp, -(long)sizeof(s), SEEK_CUR);

        fwrite(&s, sizeof(s), 1, fp);

        printf("Record Updated Successfully!\n");
    }

    else if (choice == 4)
    {
        printf("Update cancelled.\n");
    }

    else
    {
        printf("Invalid choice!\n");
    }

    fclose(fp);
}
void deleterecord()
{
    FILE *fp;
    FILE *temp;

    struct student s;

    int roll_no;
    int found;
    int attempts;

    found = 0;
    attempts = 0;

    while (attempts < 3)
    {
        fp = fopen("students.txt", "rb");

        if (fp == NULL)
        {
            printf("No records found!\n");
            return;
        }

        printf("\nEnter Roll No to delete: ");

        if (!inputrollno(&roll_no))
        {
            printf("Invalid Roll No! Enter a number between 1 and 2147483647.\n");
            fclose(fp);
            attempts++;
            continue;
        }
        while (fread(&s, sizeof(s), 1, fp) == 1)
        {
            if (s.rollno == roll_no)
            {
                found = 1;
                break;
            }
        }

        fclose(fp);

        if (found)
            break;


        attempts++;

        if (attempts < 3)
            printf("Record Not Found! Try again.\n");
    }

    if (!found)
    {
        printf("3 wrong attempts. Returning to main menu.\n");
        return;
    }

    fp = fopen("students.txt", "rb");
    temp = fopen("temp.txt", "wb");

    if (fp == NULL || temp == NULL)
    {
        printf("File error!\n");

        if (fp != NULL)
            fclose(fp);

        if (temp != NULL)
            fclose(temp);

        return;
    }

    while (fread(&s, sizeof(s), 1, fp) == 1)
    {
        if (s.rollno != roll_no)
            fwrite(&s, sizeof(s), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove("students.txt");
    rename("temp.txt", "students.txt");

    printf("Record Deleted Successfully!\n");
} 

int main()
{
    int choice;
    char extra; //extra to check whether the user entered only one choice or entered some unwanted characters after the number

    while (1)
    {
        printf("\n ======= Student Record =======");
        printf("\n1. Create");
        printf("\n2. Read");
        printf("\n3. Update");
        printf("\n4. Delete");
        printf("\n5. Exit");

        printf("\n\nEnter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid choice!\n");
            clearbuffer();
            continue;
        }

        extra = getchar();

        if (extra != '\n')
        {
            printf("Invalid choice! Enter only one choice.\n");
            clearbuffer();
            continue;
        }

        switch (choice)
        {
            case 1:
                createfile();
                break;

            case 2:
                readfile();
                break;

            case 3:
                updatefile();
                break;

            case 4:
                deleterecord();
                break;

            case 5:
                printf("Exiting program...\n");
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}