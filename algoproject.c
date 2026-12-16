#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <windows.h>

#define RESET_COLOR "\033[0m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define WHITE "\033[37m"
#define BLUE "\033[38;5;17m"
#define GREY "\033[90m"
// global variable

int maxName = 15;
int maxDest = 15;
// HOUDA PART
typedef struct Taxi
{
  int registration;
  char driverName[50];
  char dest[50];
  int stat;
} Taxi;

typedef struct TaxiNode
{
  Taxi taxi;
  struct TaxiNode *next;
} TaxiNode;

// AYA  part create  dynamic table
void calculateDimension(struct TaxiNode *head)
{
  struct TaxiNode *temp = head;

  while ((temp != NULL))
  {
    if (strlen(temp->taxi.driverName) > maxName)
    {
      maxName = strlen(temp->taxi.driverName);
    }
    if (strlen(temp->taxi.dest) > maxDest)
    {
      maxDest = strlen(temp->taxi.dest);
    }
    temp = temp->next;
  }
}

void printLinetable()
{
  printf("+----------------------+");

  for (int i = 0; i < maxName + 2; i++)
  {
    printf("-");
  }
  printf("+");
  for (int j = 0; j < maxDest + 2; j++)
  {
    printf("-");
  }
  printf("+----------------------+\n");
}

void displayColumn()
{
  printLinetable();
  printf("| %-20s | %-*s | %-*s | %-20s |\n",
         "Registration Number", maxName, "Driver Name", maxDest, "Destination", "Availability Status");
}

void displayNull()
{
  printf("*=====================================================================================================*\n");
  printf("                                 NO TAXIS ARE CURRENTLY REGISTRED.\n");
  printf("*=====================================================================================================*\n");
  printf("\n");
}

void displayRegtitle()
{
  int tableWidth = maxName + maxDest + 6 + 5 + 22 + 22;
  int titleWidth = strlen("REGISTERED TAXIS");
  int space = (tableWidth - titleWidth - 6) / 2;
  printf(">>>");
  for (int i = 0; i < space - 1; i++)
  {
    printf(" ");
  }
  printf("REGISTERED TAXIS");
  for (int j = 0; j < space - 1; j++)
  {
    printf(" ");
  }
  printf("<<<\n");
}

void displayAvltitle()
{
  int tableWidth = maxName + maxDest + 6 + 5 + 22 + 22;
  int titleWidth = strlen("AVAILABLE TAXIS");
  int space = (tableWidth - titleWidth - 6) / 2;
  printf(">>>");
  for (int i = 0; i < space - 1; i++)
  {
    printf(" ");
  }
  printf("AVAILABLE TAXIS");
  for (int j = 0; j < space - 1; j++)
  {
    printf(" ");
  }
  printf("<<<\n");
}

void printManagerLogin()
{
  printf("*========================================================================*\n");
  printf("                    TAXI STATION MANAGEMENT SYSTEM                             \n");
  printf("*========================================================================*\n");
  printf(BLUE ">>>                        MANAGER LOGIN                               <<<\n" RESET_COLOR);
  printf("*------------------------------------------------------------------------*\n");
}

void LoadingMenu()
{
  printf(GREY "\n\n Loading Main menu \n\n" RESET_COLOR);
  for (int j = 0; j < 20; j++)
  {
    printf(GREY ">" RESET_COLOR);
    fflush(stdout);
    Sleep(150);
  }
  printf(GREY ">>>" RESET_COLOR);
  printf(GREEN "100%% \n" RESET_COLOR);
  Sleep(500);
  system("cls");
}

// function nb01
// HOUDA PART
void addTaxi(TaxiNode **head)
{
  int n, i = 0;
  printf("\n================ ADD TAXIS ================\n");
  // how many taxis you want to add
  printf("\nNumber of taxis to register : ");
  while ((scanf("%d", &n) != 1 || n <= 0))
  {
    printf(RED "Invalid input! Please enter a valid number: " RESET_COLOR);
    while (getchar() != '\n')
      ;
  }
  while (getchar() != '\n')
    ;
  for (i = 0; i < n; i++)

  { // allocate memory for a new taxi node
    TaxiNode *newTaxi = malloc(sizeof(TaxiNode));
    if (newTaxi == NULL)
    {
      printf(RED "Memory allocation failed!\n" RESET_COLOR);
      return;
    }
    // entering  taxi information

    printf("\nEnter taxi %d : ", i + 1);
    printf("\nRegistration number :");
    while (scanf("%d", &newTaxi->taxi.registration) != 1 || newTaxi->taxi.registration <= 0)
    {
      printf(RED "Invalid input ! Please enter a valid registration number: " RESET_COLOR);
      while (getchar() != '\n')
        ;
    }
    while (getchar() != '\n')
      ;
    // check id
    int isduplicate = 1;
    while ((isduplicate))
    {
      isduplicate = 0;
      TaxiNode *temp = *head;
      while (temp != NULL)
      {
        if (temp->taxi.registration == newTaxi->taxi.registration)
        {
          isduplicate = 1;
          printf(RED "This registration number already exists! Please enter a different registration number: " RESET_COLOR);
          while (scanf("%d", &newTaxi->taxi.registration) != 1 || newTaxi->taxi.registration <= 0)
          {
            printf(RED "Invalid input ! Please enter a valid registration number: " RESET_COLOR);
            while (getchar() != '\n')
              ;
          }
          while (getchar() != '\n')
            ;
          break;
        }
        temp = temp->next;
      }
    }
    // enter rest information
    printf("The driver name :");

    int hasNumber;

    do
    {
      hasNumber = 0;

      fgets(newTaxi->taxi.driverName, 50, stdin);
      newTaxi->taxi.driverName[strcspn(newTaxi->taxi.driverName, "\n")] = '\0';

      if (strlen(newTaxi->taxi.driverName) == 0)
      {
        printf(RED "Driver name cannot be empty! Please enter the driver name: " RESET_COLOR);
      }
      else
      {
        for (int i = 0; newTaxi->taxi.driverName[i] != '\0'; i++)
        {
          if (newTaxi->taxi.driverName[i] >= 48 &&
              newTaxi->taxi.driverName[i] <= 57)
          {
            hasNumber = 1;
            break;
          }
        }

        if (hasNumber)
        {
          printf(RED "Driver name cannot contain numbers! Please enter the driver name: " RESET_COLOR);
        }
      }

    } while (strlen(newTaxi->taxi.driverName) == 0 || hasNumber);
    printf("Status:");
    printf("\nChoose :\n'0' for not available"
           "\n'1' for available"
           "\n'2' for on trip \nenter your choice : ");
    while (scanf("%d", &newTaxi->taxi.stat) != 1 || (newTaxi->taxi.stat != 0 && newTaxi->taxi.stat != 1 && newTaxi->taxi.stat != 2))
    {
      printf(RED "Invalid input ! " RESET_COLOR
                 "\nPlease enter : "
                 "'0'"
                 "-" RED "Unavailable" RESET_COLOR ","
                 "'1'"
                 "-" GREEN "Available" RESET_COLOR ","
                 "'2'"
                 "-" YELLOW "On Trip" RESET_COLOR ": ");
      while (getchar() != '\n')
        ;
    }

    while (getchar() != '\n')
      ;
    if (newTaxi->taxi.stat == 2)
    {
      printf("The destination : ");
      do
      {
        fgets(newTaxi->taxi.dest, 50, stdin);
        newTaxi->taxi.dest[strcspn(newTaxi->taxi.dest, "\n")] = '\0';

        if (strlen(newTaxi->taxi.dest) == 0)
        {
          printf(RED "Destination cannot be empty! Please enter the destination: " RESET_COLOR);
        }
      } while (strlen(newTaxi->taxi.dest) == 0);
    }
    else
    {

      strcpy(newTaxi->taxi.dest, "None");
    }

    // if the list is empty
    newTaxi->next = NULL;
    if (*head == NULL)
    {
      *head = newTaxi;
    }
    // if the list is not empty
    else
    {
      // add new node
      TaxiNode *temp = *head;
      while (temp->next != NULL)
      {
        temp = temp->next;
      }
      temp->next = newTaxi;
    }
    printf(GREEN "\nTaxi added successfully!\n" RESET_COLOR);
  }
}
// F2
// HOUDA PART
TaxiNode *Removetaxi(TaxiNode *head)
{
  int delVal;
  int i = 1;
  int n;
  int total = 0;
  if (head == NULL)
  {
    printf(RED "\nNo taxi has been found ! " RESET_COLOR);
    return NULL;
  }

  // Displaying taxis
  TaxiNode *p = head;

  printf("*=====================================================================================================*\n");
  printf("                                 AVAILABLE TAXIS FOR DELETION \n");
  printf("*=====================================================================================================*\n");

  while (p != NULL)
  {
    printf("Informations of taxi %d:\n", i++);
    printf("Registration number: %d\n", p->taxi.registration);
    printf("Driver name: %s\n", p->taxi.driverName);
    printf("-------------------------------------------------------------------------------------------------------\n");

    total++;
    p = p->next;
  }

  printf("\nNumber of taxis to delete : ");

  while (scanf("%d", &n) != 1 || n <= 0 || n > total)
  {
    printf(RED "\nInvalid input! Please enter a valid number between 1 and %d : " RESET_COLOR, total);

    while (getchar() != '\n')
      ;
  }

  while (getchar() != '\n')
    ;

  // Deleting taxis
  for (i = 0; i < n; i++)
  {
    printf("\n\nEnter the registration number of the taxi to delete: ");

    if (scanf("%d", &delVal) != 1)
    {
      printf(RED "\nInvalid input!" RESET_COLOR);

      while (getchar() != '\n')
        ;

      i--;
      continue;
    }

    while (getchar() != '\n')
      ;

    TaxiNode *temp = head;
    TaxiNode *prev = NULL;

    // Searching for the taxi
    while (temp != NULL && temp->taxi.registration != delVal)
    {
      prev = temp;
      temp = temp->next;
    }

    // Taxi not found
    if (temp == NULL)
    {
      printf(RED "\nThere is no taxi with this registration number!" RESET_COLOR);
      continue;
    }

    // Checking taxi status
    if (temp->taxi.stat == 2)
    {
      printf(RED "\nThis taxi is currently on trip. You cannot delete it!" RESET_COLOR);
      continue;
    }
    char confirm;
    printf("\nAre you sure you want to delete taxi with registration number %d? (Y/N): ", delVal);
    scanf(" %c", &confirm);

    if (confirm != 'Y' && confirm != 'y')
    {
      printf("\nDeletion cancelled!");
      continue;
    }
    // Deleting the first node
    if (prev == NULL)
    {
      head = temp->next;
    }
    else
    {
      prev->next = temp->next;
    }

    free(temp);
    printf(GREEN "\nThe taxi has been deleted successfully!" RESET_COLOR);
  }

  return head;
}

// function nb04
// WAFAA PART
// Search by registration number
TaxiNode *searchByregistration(TaxiNode *head, const int registrationNB)
{
  TaxiNode *current = head;

  while (current != NULL)
  {
    if ((*current).taxi.registration == registrationNB)
    {
      printf("\n=============================================\n");
      printf("           SEARCHED TAXI INFORMATION         \n");
      printf("=============================================\n");

      printf("Registration number : %d\n", (*current).taxi.registration);
      printf("Driver's name       : %s\n", (*current).taxi.driverName);
      printf("Destination         : %s\n", (*current).taxi.dest);

      printf("Status              : ");
      if (current->taxi.stat == 0)
        printf(RED "Unavailable" RESET_COLOR ".\n");
      else if (current->taxi.stat == 1)
        printf(GREEN "Available" RESET_COLOR ".\n");
      else
        printf(YELLOW "On trip" RESET_COLOR ".\n");

      printf("=============================================\n\n");

      return current;
    }

    current = (*current).next;
  }

  printf(RED "\n=============================================\n");
  printf("       No taxi found with this registration  \n");
  printf(RED "=============================================\n\n" RESET_COLOR);

  return NULL;
}
// WAFAA PART
// Search by driver name function
TaxiNode *searchByDriver(TaxiNode *head, const char DriverName[])
{
  TaxiNode *current = head;
  int found = 0;
  int registrationNB;
  int count = 0;

  while (current != NULL)
  {
    if (strcasecmp(current->taxi.driverName, DriverName) == 0)
    {
      count++;

      if (count == 1)
      {
        printf("\n=============================================\n");
        printf("          TAXIS WITH THIS DRIVER'S NAME      \n");
        printf("=============================================\n");
      }

      printf("Registration number : %d\n", current->taxi.registration);
      found = 1;
    }

    current = current->next;
  }

  if (found == 0)
  {
    printf(RED "\n=============================================\n");
    printf("       No taxi found with this driver's name\n");
    printf("=============================================\n\n" RESET_COLOR);

    return NULL;
  }

  printf("=============================================\n");

  printf("\nEnter the registration number of the taxi you want: ");
  scanf("%d", &registrationNB);

  return searchByregistration(head, registrationNB);
}

// Function nb03
// WAFAA PART
void modifyTaxi(TaxiNode *head)
{
  TaxiNode *current_taxi;

  printf("\n========== MODIFY TAXI INFORMATION ================\n");
  printf("\nDo you want to search by driver's name or registration number?\n");
  printf("1 - Driver's name\n");
  printf("2 - Registration number\n");
  printf("\nEnter your choice: ");

  int choice;
  do
  {
    scanf("%d", &choice);
  } while (choice != 1 && choice != 2);

  switch (choice)
  {
  case 1:
  {
    char name[50];
    printf("\nPlease enter the driver's name: ");
    scanf(" %49[^\n]", name);
    current_taxi = searchByDriver(head, name);
    break;
  }

  case 2:
  {
    int reg;
    printf("\nPlease enter the registration number: ");
    scanf("%d", &reg);
    current_taxi = searchByregistration(head, reg);
    break;
  }
  }

  if (current_taxi == NULL)
  {
    printf(RED "\nTaxi not found! Modification cancelled.\n\n" RESET_COLOR);
    return;
  }

  // Check the taxi's status before allowing modifications
  if (current_taxi->taxi.stat == 2)
  {
    printf("\nThis taxi is currently on a trip.\n");
    printf(RED "\nYou cannot modify its information until the trip is completed.\n\n" RESET_COLOR);
    return;
  }

  // Allow the user to modify multiple fields without searching again
  char again;

  do
  {
    printf("\n========== MODIFY TAXI INFORMATION ================\n");
    printf("1 - Driver's name\n");
    printf("2 - Destination\n");
    printf("3 - Status\n");
    printf("\nEnter your choice: ");

    scanf("%d", &choice);

    switch (choice)
    {
    case 1:
      printf("\nEnter the new driver's name: ");
      scanf(" %49[^\n]", current_taxi->taxi.driverName);
      printf(GREEN "\nDriver's name updated successfully!\n" RESET_COLOR);
      break;

    case 2:
      printf("\nEnter the new destination: ");
      scanf(" %49[^\n]", current_taxi->taxi.dest);
      printf(GREEN "\nDestination updated successfully!\n" RESET_COLOR);
      break;

    case 3:
      printf("\nEnter the new status (0 - " RED "Unavailable" RESET_COLOR ", 1 - " GREEN "Available" RESET_COLOR ", 2 - " YELLOW "On trip" RESET_COLOR "): ");
      scanf("%d", &current_taxi->taxi.stat);
      printf(GREEN "\nStatus updated successfully!\n" RESET_COLOR);
      break;

    default:
      printf(RED "\nInvalid choice!\n" RESET_COLOR);
    }

    printf("\nDo you want to modify another information? (y/n): ");
    scanf(" %c", &again);

  } while (again == 'y' || again == 'Y');

  printf(GREEN "\nModification process completed.\n\n" RESET_COLOR);
}

// SAHAR PART
int recordTrip(TaxiNode *head)
{
  int regst;
  TaxiNode *current = head;

  printf("\n========== RECORD TRIP ================\n");
  printf("Please enter the registration number :");
  scanf("%d", &regst);

  while (current != NULL && current->taxi.registration != regst)
  {
    current = current->next;
  }
  if (current == NULL)
  {
    printf(RED "\nNo taxi has been found ! " RESET_COLOR);
    return 0;
  }

  if (current->taxi.stat == 0) // unvailable
  {
    printf(RED "\nThis taxi is unavailable " RESET_COLOR);
    return 0;
  }

  if (current->taxi.stat == 2) // on trip
  {
    printf("\nThis taxi is already on a trip ");
    return 0;
  }
  // 1 available
  printf("Enter your destination :");
  scanf(" %49[^\n]", current->taxi.dest);
  current->taxi.stat = 2; // on trip
  printf(GREEN "\nTrip recorded successfully\n" RESET_COLOR);
  return 1;
}
// SAHAR PART
void markAvailable(TaxiNode *head)
{
  int regst;
  TaxiNode *current = head;

  printf("\n========== MARK AVAILABLE ================\n");
  printf("Please enter the regestration number : ");
  scanf("%d", &regst);
  while (current != NULL && current->taxi.registration != regst)
  {
    current = current->next;
  }
  if (current == NULL)
  {
    printf(RED "\nNo taxi has been found !" RESET_COLOR);
    return;
  }
  if (current->taxi.stat == 1)
  {
    printf("\nTaxi is already available");
  }

  if (current->taxi.stat == 0) // if the taxi is unavailable
  {
    current->taxi.stat = 1;
    printf(GREEN "\nTaxi is now available (was unavailable)" RESET_COLOR);
    return;
  }
  if (current->taxi.stat == 2) // taxi is on a trip
  {
    current->taxi.stat = 1;
    strcpy(current->taxi.dest, "none");
    printf(GREEN "\nTaxi is now available (trip ended)" RESET_COLOR);
  }
}
// AYA PART
// function nb06
void displayAllTaxis(struct TaxiNode *head)
{
  char *st;
  struct TaxiNode *temp = head;

  if (head == NULL)
  {
    displayNull();
    return;
  }

  calculateDimension(head);

  displayRegtitle();
  displayColumn();
  printLinetable();

  while ((temp != NULL))
  {
    switch (temp->taxi.stat)
    {
    case 0:
      st = RED "Unavailable" RESET_COLOR;
      break;

    case 1:
      st = GREEN "Available" RESET_COLOR;
      break;

    case 2:
      st = YELLOW "On trip" RESET_COLOR;
      break;

    default:
      st = "Unknown";
    }
    printf("| %-20d | %-*s | %-*s | %-28s  | \n",
           temp->taxi.registration, maxName, temp->taxi.driverName, maxDest, temp->taxi.dest, st);
    printLinetable();
    temp = temp->next;
  }
  printf("\n");
}

void displayStatistics(struct TaxiNode *head)
{
  int totalnum = 0, availablenum = 0, ontripnum = 0;
  struct TaxiNode *temp1 = head;
  struct TaxiNode *temp2 = head;
  struct TaxiNode *temp3 = head;

  if (head == NULL)
  {
    displayNull();
    return;
  }

  printf(">>>                                     TAXI  STATISTICS                                             <<<\n");
  ("*======================================================================================================*\n");
  // Calculate the total number of taxis
  while ((temp1 != NULL))
  {
    totalnum++;
    temp1 = temp1->next;
  }
  printf(BLUE "*======================================================================================================*\n");
  printf("      TOTAL REGISTERED TAXIS : %d\n", totalnum);
  printf("*======================================================================================================*\n" RESET_COLOR);
  printf("\n");

  // Calculate the number of available taxis
  while ((temp2 != NULL))
  {
    if (temp2->taxi.stat == 1)
    {
      availablenum++;
    }
    temp2 = temp2->next;
  }
  printf(GREEN "*======================================================================================================*\n");
  printf("      AVAILABLE TAXIS : %d\n", availablenum);
  printf("*======================================================================================================*\n" RESET_COLOR);
  printf("\n");

  // Calculate the number of taxis currently on a trip.
  while ((temp3 != NULL))
  {
    if (temp3->taxi.stat == 2)
    {
      ontripnum++;
    }
    temp3 = temp3->next;
  }

  printf(YELLOW "*======================================================================================================*\n");
  printf("      TAXIS CURRENTLY ON A TRIP : %d\n", ontripnum);
  printf("*======================================================================================================*\n" RESET_COLOR);
  printf("\n");
}
// AYA PART
void displayAvailable(struct TaxiNode *head)
{
  int avl = 0;
  char st2[15];
  if (head == NULL)
  {
    displayNull();
    return;
  }
  struct TaxiNode *temp = head;
  while (temp != NULL)
  {
    if (temp->taxi.stat == 1)
    {
      strcpy(st2, "Available");
      avl++;

      if (avl == 1)
      {
        calculateDimension(head);

        displayAvltitle();
        displayColumn();
        printLinetable();
      }
      printf("| %-20d | %-*s | %-*s | " GREEN "%-20s" RESET_COLOR " |\n",
             temp->taxi.registration,
             maxName, temp->taxi.driverName,
             maxDest, temp->taxi.dest,
             st2);
      printLinetable();
    }
    temp = temp->next;
  }

  if (avl == 0)
  {
    printf(RED "*======================================================================================================*\n");
    printf("                                 NO TAXIS ARE CURRENTLY AVAILABLE\n");
    printf("*======================================================================================================*\n" RESET_COLOR);
  }
  printf("\n");
}
// HOUDA PART
// last function

void exitapp(TaxiNode *head)
{
  TaxiNode *temp = head, *prev = NULL;

  while (temp != NULL)
  {
    prev = temp->next;
    free(temp);
    temp = prev;
  }

  printf(GREEN "The application has been exited successfully" RESET_COLOR);
}
// Main
int main()
{
  TaxiNode *head = NULL;
  int choice;
  // AYA PART
  printf("+=======================================================================================================+\n");
  printf("|                       UNIVERSITY OF SCIENCE AND TECHNOLOGY HOUARI BOUMEDIENE                          |\n");
  printf("|                                      FACULTY OF COMPUTER SCIENCE                                      |\n");
  printf("|                                        ACADEMIC YEAR :2026-2027                                       |\n");
  printf("|" YELLOW "                                      ____________________________                                     " RESET_COLOR "|\n");
  printf("|" YELLOW "                                     /                            \\                                    " RESET_COLOR "|\n");
  printf("|" YELLOW "                                    /                              \\                                   " RESET_COLOR "|\n");
  printf("|" YELLOW "                              ______          TAXI STATION          ______                             " RESET_COLOR "|\n");
  printf("|" YELLOW "                             |                                            |                            " RESET_COLOR "|\n");
  printf("|" YELLOW "                             |                                            |                            " RESET_COLOR "|\n");
  printf("|" YELLOW "                             ______________________________________________                            " RESET_COLOR "|\n");
  printf("|" YELLOW "                                        O                         O                                    " RESET_COLOR "|\n");
  printf("+=======================================================================================================+\n");
  printf(">>>                                  TAXI STATION MANAGEMENT SYSTEM                                   <<<\n");
  printf("*=======================================================================================================*\n");
  printf("_________________________________________________________________________________________________________\n");
  printf("|[ 01 ] PROJECT INFORMATION                                                                             |\n");
  printf("---------------------------------------------------------------------------------------------------------\n");
  printf("|PROJECT NAME  :  Taxi Station Management System                                                        |\n");
  printf("|GROUP NUMBER  :  23                                                                                    |\n");
  printf("_________________________________________________________________________________________________________\n");
  printf("|[ 02 ] TEAM MEMBERS                                                                                    |\n");
  printf("---------------------------------------------------------------------------------------------------------\n");
  printf("|NO. \t    STUDENT NAME          \t         STUDENT ID                                             |\n");
  printf("|01. \t    BELAMRI NOUR EL HOUDA \t         252531619107                                           |\n");
  printf("|02. \t    BELAMRI AYA           \t         252531618004                                           |\n");
  printf("|03. \t    BENSALEM WAFAA        \t         252531619203                                           |\n");
  printf("|04. \t    SLIMANE KHELIFA SAHAR \t         242431748103                                           |\n");
  printf("*=======================================================================================================*\n");
  printf(YELLOW "\n\n      [PRESS ANY KEY TO LOGIN]" RESET_COLOR);
  getch();
  system("cls");
  printf("\n");

  // check username and password
  printManagerLogin();
  char userName[21];
  char passWord[31];
  char enter;
  int i;
  int attempts = 3;

  do
  {
    i = 0;
    memset(passWord, 0, sizeof(passWord));
    attempts--;
    printf("\n");
    printf(BLUE "          Username : " RESET_COLOR);
    scanf("%20s", userName);
    printf("\n");
    printf(BLUE "          Password : " RESET_COLOR);

    while (1)
    {
      enter = getch();
      if (enter == 13)
      {
        break;
      }
      if (enter == 8)
      {
        if (i > 0)
        {
          i--;
          printf("\b \b");
        }
      }
      else if (i < 30)
      {
        passWord[i] = enter;
        i++;
        printf("*");
      }
    }
    passWord[i] = '\0';
    printf("\n");

    if (strcmp("Admin1", userName) == 0 && strcmp("taxi1247", passWord) == 0)
    {
      printf("\n");
      printf(GREEN "LOGIN SUCCESSFUL!\n" RESET_COLOR);
      printf("\n");
      printf("=============================================================================================================================\n");
      printf("                                                 TAXI STATION MANAGEMENT SYSTEM\n");
      printf("=============================================================================================================================\n");
      printf(GREEN "                                                        Welcome, Manager\n" RESET_COLOR);
      printf("=============================================================================================================================\n");
      LoadingMenu();
      // Loading main menu

      // ALL TOGRTHER
      // LOGIN (AYA PART )
      do
      {
        printf("\n========== TAXI MANAGEMENT ==========\n");
        printf("1  - Add a taxi\n");
        printf("2  - Remove a taxi\n");
        printf("3  - Modify taxi information\n");
        printf("4  - Search for a taxi\n");
        printf("5  - Record a trip\n");
        printf("6  - Make a taxi available\n");
        printf("7  - Display available taxis\n");
        printf("8  - Display all taxis\n");
        printf("9  - Display statistics\n");
        printf("10 - Exit\n");
        printf("Your choice: ");

        if (scanf("%d", &choice) != 1)
          choice = 0; // not a number -> goes to default

        int c;
        while ((c = getchar()) != '\n' && c != EOF)
          ;

        switch (choice)
        {
        case 1:
          addTaxi(&head);
          printf("\n\nPress any key to return to the menu...\n");
          _getch();
          break;

        case 2:
          head = Removetaxi(head);
          printf("\n\nPress any key to return to the menu...\n");
          _getch();
          break;
        case 3:
          modifyTaxi(head);
          printf("\n\nPress any key to return to the menu...\n");
          _getch();
          break;

        case 4:
        {
          int type;

          printf("\n=============================================\n");
          printf("                  SEARCH TAXI                \n");
          printf("=============================================\n");
          printf("1 - Search by registration number\n");
          printf("2 - Search by driver name\n");
          printf("---------------------------------------------\n");
          printf("Your choice: ");

          scanf("%d", &type);

          while ((c = getchar()) != '\n' && c != EOF)
            ;

          if (type == 1)
          {
            int reg;

            printf("\nEnter registration number: ");
            scanf("%d", &reg);

            searchByregistration(head, reg);
          }
          else if (type == 2)
          {
            char name[50];

            printf("\nEnter driver's name: ");
            scanf(" %49[^\n]", name);

            searchByDriver(head, name);
          }
          else
          {
            printf(RED "\n=============================================\n");
            printf("               INVALID CHOICE!               \n" RESET_COLOR);
            printf("=============================================\n\n" RESET_COLOR);
          }

          printf("\n\nPress any key to return to the menu...\n");
          _getch();
          break;
        }

        case 5:
          recordTrip(head);
          printf("\n\nPress any key to return to the menu...\n");
          _getch();
          break;

        case 6:
          markAvailable(head);
          printf("\n\nPress any key to return to the menu...\n");
          _getch();
          break;

        case 7:
          displayAvailable(head);
          printf("\n\nPress any key to return to the menu...\n");
          _getch();
          break;

        case 8:
          displayAllTaxis(head);
          printf("\n\nPress any key to return to the menu...\n");
          _getch();
          break;

        case 9:
          displayStatistics(head);
          printf("\n\nPress any key to return to the menu...\n");
          _getch();
          break;

        case 10:
          exitapp(head);
          head = NULL;
          break;

        default:
          printf(RED "\n=============================================\n");
          printf("          INVALID CHOICE, TRY AGAIN!         \n");
          printf("=============================================\n\n" RESET_COLOR);
        }

      } while (choice != 10);
      break;
    }
    // wrong username or password
    printf("\n");
    printf(RED "LOGIN FAILED!\n" RESET_COLOR);
    printf("\n");
    printf(RED "Incorrect username or password.\n" RESET_COLOR);
    if (attempts != 0)
    {
      printf(RED "Please try again(%d login attempts left).\n" RESET_COLOR, attempts);
    }
    printf("\n");
    if (attempts == 0)
    {
      printf(RED "Maximum login attemps exceeded(0 login attempts left)!\n" RESET_COLOR);
      for (int n = 0; n < 10; n++)
      {
        printf(GREY "." RESET_COLOR);
        fflush(stdout);
        Sleep(150);
      }
      printf(RED "Access denied. Please try again later.\n" RESET_COLOR);
      printf("\n");
      break;
    }

    Sleep(2400);
    system("cls");
    printManagerLogin();

  } while ((attempts > 0));

  return 0;
}