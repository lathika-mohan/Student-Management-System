#include <iostream>
#include <string>
#include <conio.h>
#include <windows.h>

using namespace std;

#define MAX_STUDENTS 100

// ---------------- STUDENT STRUCTURE ----------------
struct Student {
    string name;
    int grade;
    int regNo;
    string address;
    float percentage;
};

// ---------------- GOT OXY FUNCTION ----------------
void gotoxy(int x, int y)
{
    COORD CRD;
    CRD.X = x;
    CRD.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), CRD);
}

// ---------------- WELCOME SCREEN ----------------
void welcomeScreen()
{
    system("cls");
    system("color 3F");

    cout << "\n\n\n\n\n";
    cout << "          ************************************************************\n";
    cout << "          *                                                          *\n";
    cout << "          *                 WELCOME TO                               *\n";
    cout << "          *          STUDENT DATABASE PROGRAM                        *\n";
    cout << "          *                                                          *\n";
    cout << "          ************************************************************\n";

    cout << "\n\n\t\t\tPress any key to continue...";
    getch();
}

// ---------------- DISPLAY FUNCTION ----------------
void displayRange(Student students[], int count, int start, int end)
{
    if (start < 1)
        start = 1;

    if (end > count)
        end = count;

    for (int i = start - 1; i < end; i++)
    {
        cout << "\nStudent " << i + 1 << ":\n";
        cout << "Name: " << students[i].name << endl;
        cout << "Class (Grade): " << students[i].grade << endl;
        cout << "Registration Number: " << students[i].regNo << endl;
        cout << "Address: " << students[i].address << endl;
        cout << "Percentage: " << students[i].percentage << "%" << endl;
    }
}

// ---------------- ADD STUDENTS ----------------
void addStudentsManual(Student students[], int &count, int howMany)
{
    for (int i = 0; i < howMany; i++)
    {
        cout << "\nEnter details for student " << count + 1 << ":\n";

        cin.ignore();

        cout << "Name: ";
        getline(cin, students[count].name);

        cout << "Class (Grade): ";
        cin >> students[count].grade;

        cout << "Registration Number: ";
        cin >> students[count].regNo;

        cin.ignore();

        cout << "Address: ";
        getline(cin, students[count].address);

        cout << "Percentage: ";
        cin >> students[count].percentage;

        count++;
    }
}

// ---------------- DELETE CHECK ----------------
bool isDelete(string str)
{
    return str == "delete";
}

// ---------------- MAIN PROGRAM ----------------
int main()
{
    welcomeScreen();

    Student students[MAX_STUDENTS];
    int count = 5;

    // ---------------- DEFAULT STUDENTS ----------------
    students[0] = {"Navya", 10, 1001, "123 Alakanada Street", 91.0};
    students[1] = {"Anu", 9, 1002, "456 Broadway Avenue", 96.5};
    students[2] = {"Sadhana", 11, 1003, "789 Blue View Avenue", 82.4};
    students[3] = {"Neysa", 12, 1004, "121 Johns Road", 78.6};
    students[4] = {"Amirtha", 10, 1005, "235 Axil Lane", 92.0};

    // ---------------- LOGIN SECTION ----------------
    system("cls");
    system("color BF");

    string correctPass = "waves";
    string password;

    int attempts = 0;

    while (true)
    {
        password = "";

        gotoxy(42,8);
        cout << "LOGIN";

        gotoxy(42,10);
        cout << "____________________________________";

        gotoxy(42,11);
        cout << "|\tEnter Password :             |";

        gotoxy(42,12);
        cout << "|__________________________________|";

        gotoxy(65,11);

        char ch;

        while (true)
        {
            ch = getch();

            if (ch == 13)
            {
                break;
            }
            else if (ch == 8 && password.length() > 0)
            {
                password.pop_back();
                cout << "\b \b";
            }
            else
            {
                password += ch;
                cout << "*";
            }
        }

        // Correct Password
        if (password == correctPass)
        {
            break;
        }
        else
        {
            attempts++;

            // First Wrong Attempt
            if (attempts == 1)
            {
                cout << "\n\n\t\tINVALID PASSWORD";
                cout << "\n\t\tHINT: W---S";
                cout << "\n\nPress any key to try again...";

                getch();
                system("cls");
            }

            // Second Wrong Attempt
            else if (attempts == 2)
            {
                int choice;

                cout << "\n\n\t\tINVALID PASSWORD";
                cout << "\n\t\tFORGOT PASSWORD?";
                cout << "\n\t\tPress 1 for YES or 0 for NO: ";
                cin >> choice;

                if (choice == 1)
                {
                    int sure;

                    cout << "\nARE YOU SURE?";
                    cout << "\nPress 1 for YES or 0 for NO: ";
                    cin >> sure;

                    if (sure == 1)
                    {
                        string newPass;
                        string confirmPass;

                        while (true)
                        {
                            cout << "\nEnter New Password: ";
                            cin >> newPass;

                            cout << "Confirm New Password: ";
                            cin >> confirmPass;

                            if (newPass == confirmPass)
                            {
                                correctPass = newPass;

                                cout << "\nPassword Reset Successful!";
                                cout << "\nPress any key to continue...";

                                getch();
                                system("cls");

                                attempts = 0;
                                break;
                            }
                            else
                            {
                                cout << "\nPasswords do not match. Try again.\n";
                            }
                        }
                    }
                }
                else
                {
                    attempts = 0;
                    system("cls");
                }
            }
        }
    }

    // ---------------- OPTIONS SCREEN ----------------
    system("cls");
    system("color 0F");

    string choiceStr;

    while (true)
    {
        int choice;
        int howMany;
        int start, end;
        string input;

        cout << "\n\nOPTIONS:\n";
        cout << "1. ENTER STUDENT DETAILS MANUALLY\n";
        cout << "2. DISPLAY STUDENT DATA (NUMBER or RANGE)\n";
        cout << "3. DELETE STUDENT (NUMBER or RANGE)\n";
        cout << "4. DELETE ALL STUDENTS\n";
        cout << "5. EXIT PROGRAM\n";
        cout << "Enter your choice: ";
        cin >> choice;

        // OPTION 1
        if (choice == 1)
        {
            cout << "How many students do you want to enter? ";
            cin >> howMany;

            addStudentsManual(students, count, howMany);
        }

        // OPTION 2
        else if (choice == 2)
        {
            cout << "Enter number OR range (example 4 or 3-5): ";
            cin >> input;

            if (input.find('-') != string::npos)
            {
                sscanf(input.c_str(), "%d-%d", &start, &end);
                displayRange(students, count, start, end);
            }
            else
            {
                int num = stoi(input);
                displayRange(students, count, 1, num);
            }
        }

        // OPTION 3
        else if (choice == 3)
        {
            cout << "Enter student number OR range to delete: ";
            cin >> input;

            if (input.find('-') != string::npos)
            {
                sscanf(input.c_str(), "%d-%d", &start, &end);

                if (start < 1)
                    start = 1;

                if (end > count)
                    end = count;

                for (int i = start - 1; i < end && i < count; i++)
                {
                    for (int j = i; j < count - 1; j++)
                    {
                        students[j] = students[j + 1];
                    }

                    count--;
                    i--;
                    end--;
                }
            }
            else
            {
                int num = stoi(input);

                if (num >= 1 && num <= count)
                {
                    for (int j = num - 1; j < count - 1; j++)
                    {
                        students[j] = students[j + 1];
                    }

                    count--;
                }
            }

            cout << "\nRequest Successful!\n";
        }

        // OPTION 4
        else if (choice == 4)
        {
            count = 0;
            cout << "\nAll Students Deleted Successfully!\n";
        }

        // OPTION 5
        else if (choice == 5)
        {
            system("cls");
            system("color 1F");

            cout << "\n\n\t\tTHE END\n";
            break;
        }

        else
        {
            cout << "\nInvalid Choice!\n";
        }

        // CONTINUE OR EXIT
        cout << "\nWOULD YOU LIKE TO CONTINUE?";
        cout << "\nType 'enter' to continue or 'delete' to exit: ";
        cin >> choiceStr;

        if (isDelete(choiceStr))
        {
            system("cls");
            system("color 1F");

            cout << "\n\n\t\tTHE END\n";
            break;
        }
    }

    return 0;
}
