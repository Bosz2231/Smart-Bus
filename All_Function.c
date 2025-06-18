#include "All_Function.h"
#ifdef _WIN32

void getPassword(char *pass)
{
  int i = 0;
  char ch;
  while (1)
  {
    printf("==========================================\n");
    printf("|             Signin   Menu              |\n");
    printf("==========================================\n");
    printf("| Enter your input below.                |\n");
    printf("| Type 'Quit' to exit at any time.       |\n");
    printf("==========================================\n");
    printf("Enter Username: %s\n", name);
    printf("Enter Password: ");
    while (1)
    {
      ch = getch();
      if (ch == '\r')
      {
        pass[i] = '\0';
        break;
      }
      else if (ch == '\b' && i > 0)
      {
        printf("\b \b");
        i--;
      }
      else if (isalnum(ch) && i < maxlength - 1)
      {
        pass[i++] = ch;
        printf("*");
      }
      else if (i >= maxlength - 1)
      {
        while (getch() != '\r')
          ;
        i = 0;
        system(CLEAR_COMMAND);
        printf("\n\033[1;31mPassword must be no more than 15 characters.\033[0m\n");
        break;
      }
    }
    if (i == 0)
    {
      printf("\033[1;31mPassword Cannot Be Empty. Please Try Again.\033[0m\n");
    }
    else
    {
      break;
    }
  }
  char getch()
  {
    return getch();
  }
}
#else
void getPassword(char *pass)
{

  struct termios old, new;
  tcgetattr(STDIN_FILENO, &old); // Get current terminal attributes
  new = old;
  new.c_lflag &= ~ECHO; // Disable echoing
  tcsetattr(STDIN_FILENO, TCSANOW, &new);

  // Read the password
  int i, c = 0;
  while (c != 1)
  {
    printf("==========================================\n");
    printf("|             Signin   Menu              |\n");
    printf("==========================================\n");
    printf("| Enter your input below.                |\n");
    printf("| Type 'Quit' to exit at any time.       |\n");
    printf("==========================================\n");
    printf("Enter Username: %s\n", name);
    printf("Enter Password: ");
    fgets(pass, maxlength + 1, stdin);
    if (pass[strcspn(pass, "\n")] != '\n')
    {
      while (getchar() != '\n')
        ;
      system(CLEAR_COMMAND);
      printf("\033[1;31mPassword must be no more than 15 characters.\033[0m\n");
      continue;
    }

    pass[strcspn(pass, "\n")] = '\0';
    for (i = 0; pass[i] != '\0'; i++)
    {
      if (isalnum(pass[i]))
      {
        c = 1;
      }
      else if (pass[i] == '\b' && i > 0)
      {
        printf("\b \b");
        i--;
      }
      else
      {
        c = 0;
        system(CLEAR_COMMAND);
        printf("\033[1;31mError! Please try again\033[0m\n");
        break;
      }
    }
    if (i == 0)
    {
      system(CLEAR_COMMAND);
      printf("\033[1;31mPassword Cannot Be Empty. Please Try Again.\033[0m\n");
    }
  }
  tcsetattr(STDIN_FILENO, TCSANOW, &old);
}
char getch()
{
  struct termios oldt, newt;
  char ch;

  // รับข้อมูลของ terminal ปัจจุบัน
  tcgetattr(STDIN_FILENO, &oldt);
  newt = oldt;

  // ปิดการแสดงผล
  newt.c_lflag &= ~(ICANON | ECHO); // ปิด canonical mode และ ECHO
  newt.c_cc[VMIN] = 1;              // รับแค่ 1 ตัวอักษร
  newt.c_cc[VTIME] = 0;             // ไม่มีการรอเวลา

  // ตั้งค่าการเปลี่ยนแปลง
  tcsetattr(STDIN_FILENO, TCSANOW, &newt);

  // รับตัวอักษรจากคีย์บอร์ด
  ch = getchar();

  // คืนค่าการตั้งค่า terminal กลับเป็นค่าปกติ
  tcsetattr(STDIN_FILENO, TCSANOW, &oldt);

  return ch;
}
#endif

char bus[10], id[6];
char **station;
char name[maxlength + 1];
char pass[maxlength + 1];
int seat = 0, count = 0, size = 0;
char choice;

int limit(int x)
{
  int count = 0, i = 0;
  char username[50], busline[10];
  char *arr[11] = {NULL};

  if (x == 1)
  {

    FILE *fp = fopen("Bookings.txt", "r");
    if (!fp)
    {
      printf("Error: Could not open Bookings.txt\n");
      return -1;
    }

    while (fscanf(fp, "Ticket ID: %*[^,], Name: %[^,], BusLine: %*[^,], Boarding: %*[^,], Stopping: %*[^,], Driver: %*[^\n]\n", username) == 1)
    {
      if (strcmp(name, username) == 0)
      {
        count++;
      }
    }
    fclose(fp);
  }
  else if (x == 2)
  {

    FILE *fp = fopen("Drivers.txt", "r");
    if (!fp)
    {
      printf("Error: Could not open Drivers.txt\n");
      return -1;
    }

    while (fscanf(fp, "Driver: %[^,], Password: %*[^,], BusLine: %[^,],", username, busline) == 2)
    {
      if (strcmp(bus, busline) == 0)
      {
        int isDuplicate = 0;
        for (int j = 0; j < i; j++)
        {
          if (strcmp(arr[j], username) == 0)
          {
            isDuplicate = 1;
            break;
          }
        }
        if (!isDuplicate)
        {
          arr[i] = malloc(strlen(username) + 1);
          if (arr[i])
          {
            strcpy(arr[i], username);
            i++;
            count++;
          }
        }
      }
    }
    fclose(fp);

    for (int j = 0; j < i; j++)
    {
      free(arr[j]);
    }
  }

  return count;
}

void addWord(char ***arr, int size, char *newWord)
{
  size = size + 1;
  char **temp = (char **)realloc(*arr, size * sizeof(char *));
  if (temp == NULL)
  {
    printf("Error: Unable to allocate memory\n");
    exit(1);
  }
  *arr = temp;
  (*arr)[size - 1] = strdup(newWord);
}

void readstation(int *size)
{
  FILE *f = openfile("BusLine.txt", "r");
  char Bus[10], str[2000];
  while (fscanf(f, "%[^:]:%[^\n]", Bus, str) == 2)
  {
    if (Bus[0] == '\n')
    {
      memmove(Bus, Bus + 1, strlen(Bus));
    }
    if (strlen(str) == 0)
    {
      printf("There is no station in this line.\n");
      break;
    }
    if (strcmp(Bus, bus) == 0)
    {
      char *token;
      *size = 0;
      token = strtok(str, ",");
      while (token != NULL)
      {
        printf("%d.%s\n", *size + 1, token);
        addWord(&station, *size, token);
        (*size)++;
        token = strtok(NULL, ",");
      }
      break;
    }
  }
  fclose(f);
}

int selectbusline(char *bus)
{
  while(1)
  {
  printf("========================================\n");
  printf("|            Select Bus Line           |\n");
  printf("========================================\n");
  printf("| Press [1] -> Red                     |\n");
  printf("| Press [2] -> Blue                    |\n");
  printf("| Press [3] -> Green                   |\n");
  printf("| Press [4] -> Yellow                  |\n");
  printf("| Press [5] -> Exit                    |\n");
  printf("========================================\n");
  printf("Choose your choice (1-%d): ", MAX_BUS_LINES + 1);
  choice = getch();
  printf("\n");
  if (choice == '1')
  {
    strcpy(bus, "Red");
    system(CLEAR_COMMAND);
    return 0;
  }
  else if (choice == '2')
  {
    strcpy(bus, "Blue");
    system(CLEAR_COMMAND);
    return 0;
  }
  else if (choice == '3')
  {
    strcpy(bus, "Green");
    system(CLEAR_COMMAND);
    return 0;
  }
  else if (choice == '4')
  {
    strcpy(bus, "Yellow");
    system(CLEAR_COMMAND);
    return 0;
  }
  else if (choice == '5')
  {
    system(CLEAR_COMMAND);
    return 1;
  }else
  {
    system(CLEAR_COMMAND);
    continue;
  }
  }
  return 0;
}

FILE *openfile(const char *filename, const char *mode)
{
  FILE *file = fopen(filename, mode);

  if (!file && mode[0] == 'r')
  {
    file = fopen(filename, "w");
    if (file)
      fclose(file);
    file = fopen(filename, mode);
  }
  if (!file)
  {
    printf("Cannot open or create file: %s\n", filename);
  }
  return file;
}

void clearBuffer()
{
  int c;
  while ((c = getchar()) != '\n' && c != EOF)
    ;
}

void delay(int milliseconds)
{
  clock_t start_time = clock();
  while (clock() < start_time + milliseconds * CLOCKS_PER_SEC / 1000)
    ;
}

void loadingStatusBar(int duration)
{
  const int barWidth = 40;
  int totalSteps = duration * 10;
  for (int step = 0; step <= totalSteps; step++)
  {
    int progress = (step * barWidth) / totalSteps;
    printf("\r[");
    for (int i = 0; i < barWidth; i++)
    {
      if (i < progress)
      {
        printf("\033[1;32m=\033[0m");
      }
      else
      {
        printf(" ");
      }
    }
    printf("] %d%%", (step * 100) / totalSteps);
    fflush(stdout);
    delay(100);
  }
  printf("\nLoading Complete !\n");
  delay(500);
}

int quit(char *x)
{
  char check[30];
  int i;
  for (i = 0; x[i] != '\0'; i++)
  {
    check[i] = tolower(x[i]);
  }
  check[i] = '\0';
  if (strcmp(check, "quit") == 0)
    return 0;
  else
    return 1;
}

char *strlwr(char *str)
{
  char *orig = str;
  while (*str)
  {
    *str = tolower((unsigned char)*str);
    str++;
  }
  return orig;
}

int validateAlpha(char *input, char *x)
{
  if (*input == '\0')
  {
    system(CLEAR_COMMAND);
    printf("\033[1;31m%s cannot be empty. Please try again.\033[0m\n", x);
    return 0;
  }

  for (int i = 0; input[i] != '\0'; i++)
  {
    if (!isalnum((unsigned char)input[i]))
    {
      system(CLEAR_COMMAND);
      printf("\033[1;31mInvalid input. Only alphanumeric characters are allowed.\033[0m\n");
      return 0;
    }
  }

  if (strlen(input) < 4)
  {
    system(CLEAR_COMMAND);
    printf("\033[1;31m%s must be longer than 4 characters.\033[0m\n", x);
    return 0;
  }

  return 1;
}

int validateInt(char *input, char *x)
{
  char *endptr;
  long value;

  while (isspace((unsigned char)*input))
    input++;

  if (*input == '\0')
  {
    system(CLEAR_COMMAND);
    printf("\033[1;31m%s cannot be empty. Please try again.\033[0m\n", x);
    return 0;
  }

  value = strtol(input, &endptr, 10);

  if (*endptr != '\0' || endptr == input)
  {
    system(CLEAR_COMMAND);
    printf("\033[1;31mInvalid input! Please enter a valid integer.\033[0m\n");
    return 0;
  }

  if (value > INT_MAX || value < INT_MIN)
  {
    system(CLEAR_COMMAND);
    printf("\033[1;31mValue out of range for an integer. Try again.\033[0m\n");
    return 0;
  }

  if (value < 1 || value > size)
  {
    system(CLEAR_COMMAND);
    printf("\033[1;31mInvalid station! Enter a number between 1 and %d.\033[0m\n", size);
    return 0;
  }

  return 1;
}

void getname(char *name, char *x)
{
  while (1)
  {
    printf("==========================================\n");
    printf("|             %-8s Menu              |\n", x);
    printf("==========================================\n");
    printf("| Enter your input below.                |\n");
    printf("| Type 'Quit' to exit at any time.       |\n");
    printf("==========================================\n");
    printf("Enter Username: ");
    fgets(name, maxlength + 1, stdin);
    if (name[strcspn(name, "\n")] != '\n')
    {
      clearBuffer();
      system(CLEAR_COMMAND);
      printf("\033[1;31mUsername must be no more than 15 characters.\033[0m\n");
      continue;
    }
    name[strcspn(name, "\n")] = '\0';
    system(CLEAR_COMMAND);
    if (quit(name) == 0)
      break;
    if (validateAlpha(name, "Username"))
    {
      break;
    }
  }
}

void signin(char *name, char *pass, char *file)
{
  while (1)
  {
    getname(name, "Signin");
    if (quit(name) == 0)
      break;
    getPassword(pass);
    if (quit(pass) == 0)
      break;
    if (isValidLogin(name, pass, file))
    {
      break;
    }
  }
}

void regis(char *name, char *pass, char *file)
{
  int c = 0;
  while (1)
  {
    getname(name, "Register");
    if (quit(name) == 0)
      return;
    if (isDuplicateUser(name, file))
      continue;
    break;
  }
  system(CLEAR_COMMAND);
  while (1)
  {
    printf("==========================================\n");
    printf("|             Register Menu              |\n");
    printf("==========================================\n");
    printf("| Enter your input below.                |\n");
    printf("| Type 'Quit' to exit at any time.       |\n");
    printf("==========================================\n");
    printf("Enter Username: %s\n", name);
    printf("Enter Password: ");
    fgets(pass, maxlength + 1, stdin);
    if (pass[strcspn(pass, "\n")] != '\n')
    {
      clearBuffer();
      system(CLEAR_COMMAND);
      printf("\033[1;31mPassword must be no more than 15 characters.\033[0m\n");
      continue;
    }
    pass[strcspn(pass, "\n")] = '\0';
    if (quit(pass) == 0)
    {
      c = 1;
      break;
    }
    if (validateAlpha(pass, "Password"))
    {
      break;
    }
  }
  FILE *f = openfile(file, "a");
  if (c == 0 && strcmp(file, "Drivers.txt") != 0)
  {
    fprintf(f, "Name: %s, Password: %s\n", name, pass);
    printf("\n\033[1;32m--- Registration successful ! ---\033[0m\n");
    printf("\033[1;32m--- Press any key to continue ---\033[0m\n");
    getch();
    system(CLEAR_COMMAND);
  }
  fclose(f);
}

int isValidLogin(char *name, char *pass, char *file)
{
  FILE *f = openfile(file, "r");
  char file_name[maxlength + 1];
  char file_pass[maxlength + 1];
  char buffer[200];
  while (fgets(buffer, sizeof(buffer), f))
  {
    if (sscanf(buffer, "Name: %[^,], Password: %15s\n", file_name, file_pass) == 2)
    {
      if (strcmp(file_name, name) == 0 && strcmp(file_pass, pass) == 0)
      {
        fclose(f);
        printf("\n\n\033[1;32m   --- Login successful ! ---\033[0m\n");
        printf("\033[1;32m--- Press any key to continue ---\033[0m\n");
        getch();
        return 1;
      }
    }
    else if (sscanf(buffer, "Driver: %[^,], Password: %[^,], BusLine: %s\n", file_name, file_pass, bus) == 3)
    {
      if (strcmp(file_name, name) == 0 && strcmp(file_pass, pass) == 0)
      {
        fclose(f);
        printf("\n\n\033[1;32m   --- Login successful ! ---\033[0m\n");
        printf("\033[1;32m--- Press any key to continue ---\033[0m\n");
        getch();
        return 1;
      }
    }
  }
  fclose(f);
  system(CLEAR_COMMAND);
  printf("\033[1;31mLogin failed. Please check your username and password.\033[0m\n");
  return 0;
}

int isDuplicateUser(char *name, char *file)
{
  FILE *f = openfile(file, "r");
  char file_name[maxlength + 1];
  char file_pass[maxlength + 1];
  if (strcmp(file, "User.txt") == 0)
    while (fscanf(f, "Name: %[^,], Password: %[^\n]\n", file_name, file_pass) == 2)
    {
      if (strcmp(file_name, name) == 0)
      {
        fclose(f);
        system(CLEAR_COMMAND);
        printf("\n\033[1;31mAccount with username \"%s\" already exists. Please try a different username.\033[0m\n", file_name);
        return 1;
      }
    }
  if (strcmp(file, "Drivers.txt") == 0)
    while (fscanf(f, "Driver: %[^,], Password: %*[^,], BusLine: %*[^,], CurrentStation: %*[^,], Direction: %*[^\n]\n", file_name) == 1)
    {
      if (strcmp(file_name, name) == 0)
      {
        fclose(f);
        system(CLEAR_COMMAND);
        printf("\n\033[1;31mAccount with username \"%s\" already exists. Please try a different username.\033[0m\n", file_name);
        return 1;
      }
    }
  fclose(f);
  return 0;
}

void generateRandomID(char *id)
{
  FILE *fp = openfile("Bookings.txt", "r");
  int found = 0;

  while (!found)
  {
    int randomNumber = rand() % 100000;
    sprintf(id, "%05d", randomNumber);
    rewind(fp);
    char line[200];
    found = 1;
    while (fgets(line, sizeof(line), fp))
    {
      if (strstr(line, id))
      {
        found = 0;
        break;
      }
    }
  }
  fclose(fp);
}

int displaystations(char *bus)
{
  system(CLEAR_COMMAND);
  if (selectbusline(bus))
    return 1;
  system(CLEAR_COMMAND);
  printf("---------------------------------------\n");
  printf("Station for Bus Line: %s\n", bus);
  printf("---------------------------------------\n");
  readstation(&size);
  return 0;
}

void bookTicket(int *seat, char *bus)
{
  char start[50], stop[50];
  int startnum, stopnum;
  FILE *fp = openfile("Bookings.txt", "a+");

  if (limit(1) > 9)
  {
    system(CLEAR_COMMAND);
    printf("\033[1;31mYou can only book up to 9 tickets!\033[0m\n");
    fclose(fp);
    return;
  }

  while (1)
  {
    if (displaystations(bus))
    {
      return;
    }

    printf("Starting point: ");
    fgets(start, sizeof(start), stdin);
    start[strcspn(start, "\n")] = '\0';

    if (!validateInt(start, "Starting point"))
    {
      continue;
    }
    startnum = atoi(start);
    strcpy(start, station[startnum - 1]);

    printf("Stopping point: ");
    fgets(stop, sizeof(stop), stdin);
    stop[strcspn(stop, "\n")] = '\0';

    if (!validateInt(stop, "Stopping point"))
    {
      continue;
    }
    stopnum = atoi(stop);
    strcpy(stop, station[stopnum - 1]);

    if (strcmp(stop, start) == 0)
    {
      printf("\033[1;31mInvalid choice! Start and stop cannot be the same.\033[0m\n");
      printf("\033[1;32m--- Press any key to continue ---\033[0m\n");
      getch();
      continue;
    }

    int direction = (startnum < stopnum) ? 1 : -1;

    char closestDriver[50] = {0};
    if (!findClosestAvailableDriver(bus, startnum, direction, closestDriver))
    {
      printf("\033[1;31mAll buses for the selected route are fully booked.\033[0m\n");
      return;
    }

    system(CLEAR_COMMAND);
    generateRandomID(id);
    fprintf(fp, "Ticket ID: %s, Name: %s, BusLine: %s, Boarding:%s, Stopping:%s, Driver: %s\n",
            id, name, bus, start, stop, closestDriver);
    fclose(fp);

    printf("\033[1;32mTicket booked successfully!\033[0m\n");
    printf("Ticket ID: %s, Name: %s\n", id, name);
    printf("Boarding: %s, Stopping: %s, BusLine: %s\n", start, stop, bus);
    printf("Assigned Driver: %s\n", closestDriver);
    break;
  }
}

void viewReserve(int x)
{
  FILE *fp = openfile("Bookings.txt", "r");
  if (!fp)
  {
    printf("Error: Unable to open Bookings.txt\n");
    return;
  }

  char line[200];
  system(CLEAR_COMMAND);

  printf("================================================================================\n");
  printf(" %-10s | %-8s | %-8s | %-15s | %-15s | %-8s \n",
         "Ticket ID", "Username", "Bus Line", "Boarding", "Stopping", "Driver");
  printf("================================================================================\n");

  while (fgets(line, sizeof(line), fp))
  {
    char username[16], boardingPoint[50], stoppingPoint[50], driver[50];
    if (sscanf(line, "Ticket ID: %[^,], Name: %[^,], BusLine: %[^,], Boarding: %[^,], Stopping: %[^,], Driver: %[^\n]",
               id, username, bus, boardingPoint, stoppingPoint, driver) == 6)
    {

      boardingPoint[15] = '\0';
      stoppingPoint[15] = '\0';
      driver[8] = '\0';
      if (strcmp(username, name) == 0 && x == 1)
      { // x==1 is user view reserve
        printf(" %-10s | %-8s | %-8s | %-15s | %-15s | %-8s \n",
               id, username, bus, boardingPoint, stoppingPoint, driver);
      }
      else if (x == 2)
      { // x==2 is staff view reserve
        printf(" %-10s | %-8s | %-8s | %-15s | %-15s | %-8s \n",
               id, username, bus, boardingPoint, stoppingPoint, driver);
      }
    }
  }
  printf("================================================================================\n");
  fclose(fp);
}

void cancelticket(const char *name)
{
  system(CLEAR_COMMAND);
  char line[200], matchedLines[9][200], extractedName[50];
  int found = 0, count = 0;

  FILE *fp = openfile("Bookings.txt", "r");
  FILE *tempFile = openfile("Temp.txt", "w");

  printf("========================================\n");
  printf("|          Cancel Ticket Menu          |\n");
  printf("========================================\n");
  printf("| Bookings for: %-22s |\n", name);
  printf("========================================\n");

  while (fgets(line, sizeof(line), fp))
  {
    if (sscanf(line, "Ticket ID: %*d, Name: %[^,],", extractedName) == 1 && strcmp(extractedName, name) == 0)
    {
      found = 1;
      strcpy(matchedLines[count], line);
      char ticketID[10], busLine[10], boarding[50], stopping[50];
      sscanf(line, "Ticket ID: %[^,], Name: %*[^,], BusLine: %[^,], Boarding: %[^,], Stopping: %[^,],",
             ticketID, busLine, boarding, stopping);

      printf("[%d] ID:%s, Bus:%s, From:%s, To:%s\n",
             count + 1, ticketID, busLine, boarding, stopping);
      count++;
      if (count == 9)
        break;
    }
  }

  if (!found)
  {
    printf("| No bookings found for %-14s |\n", name);
    printf("========================================\n");
    fclose(fp);
    fclose(tempFile);
    remove("Temp.txt");
    printf("\033[1;32m    --- Press any key to continue ---\033[0m\n");
    getch();
    return;
  }

  printf("========================================\n");
  if (count == 1)
  {
    printf("| Press [1] to cancel a booking        |\n");
  }
  else
  {
    printf("| Press [1-%d] to cancel a booking      |\n", count);
  }
  printf("| Press [0] to go back                 |\n");
  printf("========================================\n");
  printf("Press a key to select your choice: ");
  char ch = getch();
  printf("\n========================================\n");

  int choice = ch - '0';

  if (choice == 0)
  {
    system(CLEAR_COMMAND);
    printf("No booking selected. Returning to menu...\n");
    fclose(fp);
    fclose(tempFile);
    remove("Temp.txt");
    loadingStatusBar(1);
    return;
  }
  else if (choice < 1 || choice > count)
  {
    system(CLEAR_COMMAND);
    printf("Invalid choice. Returning to menu...\n");
    fclose(fp);
    fclose(tempFile);
    remove("Temp.txt");
    loadingStatusBar(1);
    return;
  }
  system(CLEAR_COMMAND);
   printf("\033[1;33mAre you sure you want to cancel booking [%d]? (y/n): \033[0m", choice);
    char confirm = getch();
    printf("\n");
    if (confirm == 'y' || confirm == 'Y')
    {
        rewind(fp);
        while (fgets(line, sizeof(line), fp))
        {
            if (strcmp(line, matchedLines[choice - 1]) != 0)
            {
                fputs(line, tempFile);
            }
        }

        fclose(fp);
        fclose(tempFile);

        remove("Bookings.txt");
        rename("Temp.txt", "Bookings.txt");
        system(CLEAR_COMMAND);
        printf("Booking %d removed successfully. Returning to menu...\n", choice);
        loadingStatusBar(1);
    }
    else
    {
        fclose(fp);
        fclose(tempFile);
        remove("Temp.txt");
        system(CLEAR_COMMAND);
        printf("Cancellation aborted. Returning to menu...\n");
        loadingStatusBar(1);
    }
}

void addDriver(int *dri)
{
  int currentstation = 1, direction = 1;
  system(CLEAR_COMMAND);
  regis(name, pass, "Drivers.txt");
  if (quit(name) == 0 || quit(pass) == 0)
  {
    return;
  }
  system(CLEAR_COMMAND);
  if (selectbusline(bus))
  {
    return;
  }
  FILE *fp = openfile("Drivers.txt", "r");
  if (limit(2) >= MAX_DRIVERS)
  {
    system(CLEAR_COMMAND);
    printf("Driver in bus line %s is full!\n", bus);
    fclose(fp);
    return;
  }
  fclose(fp);
  fp = openfile("Drivers.txt", "a+");
  fprintf(fp, "Driver: %s, Password: %s, BusLine: %s, CurrentStation: %d, Direction: %d\n", name, pass, bus, currentstation, direction);
  fclose(fp);
  printf("\033[1;32mDriver %s added successfully to Bus Line %s.\033[0m\n", name, bus);
  printf("\033[1;32m    --- Press any key to continue ---\033[0m\n");
  getch();
}

void removeDriver()
{
    char driverName[50];
    int found = 0;

    getname(driverName, "Remove");
    if (quit(driverName) == 0)
        return;

    FILE *fp = openfile("Drivers.txt", "r");
    if (!fp)
    {
        printf("\033[1;31mError: Unable to open Drivers.txt for reading.\033[0m\n");
        return;
    }

    FILE *temp = openfile("Temp.txt", "w");
    if (!temp)
    {
        fclose(fp);
        printf("\033[1;31mError: Unable to create temporary file.\033[0m\n");
        return;
    }

    char line[200];
    while (fgets(line, sizeof(line), fp))
    {
        char currentDriver[50];
        if (sscanf(line, "Driver: %[^,], Password: %*[^,], BusLine: %*[^,], CurrentStation: %*d, Direction: %*d", currentDriver) == 1)
        {
            if (strcmp(currentDriver, driverName) != 0)
            {
                fputs(line, temp);
            }
            else
            {
                found = 1;
            }
        }
        else
        {
            fputs(line, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    if (found)
    {
        char confirmation;
        printf("\033[1;33mPress 'y' to remove driver '%s' or any other key to cancel: \033[0m", driverName);
        confirmation = getch();
        printf("\n");

        if (confirmation == 'y' || confirmation == 'Y')
        {
            deleteTicketsByDriver(driverName);
            remove("Drivers.txt");
            rename("Temp.txt", "Drivers.txt");
            printf("\033[1;32mDriver '%s' removed successfully.\033[0m\n", driverName);
            printf("\033[1;32m--- Press any key to exit ---\033[0m\n");
            getch();
        }
        else
        {
            remove("Temp.txt");
            printf("\033[1;33mDriver '%s' was not removed.\033[0m\n", driverName);
            printf("\033[1;32m--- Press any key to exit ---\033[0m\n");
            getch();
        }
    }
    else
    {
        remove("Temp.txt");
        printf("\033[1;31mDriver '%s' not found in Drivers.txt.\033[0m\n", driverName);
        printf("\033[1;32m--- Press any key to exit ---\033[0m\n");
        getch();
    }
}


void viewDrivers()
{
    FILE *fp = openfile("Drivers.txt", "r");
    if (!fp)
    {
        printf("\033[1;31mError: Could not open Drivers.txt.\033[0m\n");
        return;
    }

    char line[200];
    char driverName[50], password[50], busLine[20];
    int currentStation, direction;

    system(CLEAR_COMMAND);
    printf("==============================================================================\n");
    printf("|                          LIST OF DRIVERS                                   |\n");
    printf("==============================================================================\n");
    printf("| %-15s | %-10s | %-15s | %-12s | %-10s |\n", "Driver Name", "Password", "Bus Line", "Station", "Direction");
    printf("------------------------------------------------------------------------------\n");

    int found = 0;
    while (fgets(line, sizeof(line), fp))
    {
        if (sscanf(line, "Driver: %[^,], Password: %[^,], BusLine: %[^,], CurrentStation: %d, Direction: %d",
                   driverName, password, busLine, &currentStation, &direction) == 5)
        {
            printf("| %-15s | %-10s | %-15s | %-12d | %-10s |\n",
                   driverName, password, busLine, currentStation,
                   direction == 1 ? "Outbound" : "Inbound");
            found = 1;
        }
    }

    if (!found)
    {
        printf("| \033[1;31mNo drivers found in the system.\033[0m                                          |\n");
    }

    printf("==============================================================================\n");
    fclose(fp);
}


int findClosestAvailableDriver(char *bus, int boardingStation, int direction, char *closestDriver)
{
  FILE *fp = openfile("Drivers.txt", "r");
  if (!fp)
  {
    printf("Error: Unable to open drivers file.\n");
    return 0;
  }

  char line[200], currentDriver[50], currentBus[10];
  int currentStation, driverDirection, closestDistance = 1e9;
  int driverFound = 0;

  while (fgets(line, sizeof(line), fp))
  {
    if (sscanf(line, "Driver: %[^,], Password: %*[^,], BusLine: %[^,], CurrentStation: %d, Direction: %d",
               currentDriver, currentBus, &currentStation, &driverDirection) == 4)
    {
      if (strcmp(currentBus, bus) == 0 && driverDirection == direction)
      {
        int distance = abs(currentStation - boardingStation);
        if (distance < closestDistance && countSeatsForDriver(currentDriver) < MAX_PASSENGER)
        {
          closestDistance = distance;
          strcpy(closestDriver, currentDriver);
          driverFound = 1;
        }
      }
    }
  }

  fclose(fp);
  return driverFound;
}

void updateDriverStation(char *name, char *bus, int currentStation, int direction)
{
  FILE *fp = openfile("Drivers.txt", "r");
  FILE *temp = openfile("Temp.txt", "w");

  if (!fp || !temp)
  {
    printf("Error opening file.\n");
    if (fp)
      fclose(fp);
    if (temp)
      fclose(temp);
    return;
  }

  char line[200], driver[50], busLine[10];
  int station, dir;

  while (fgets(line, sizeof(line), fp))
  {
    if (sscanf(line, "Driver: %[^,], Password: %[^,], BusLine: %[^,], CurrentStation: %d, Direction: %d", driver, pass, busLine, &station, &dir) == 5)
    {
      if (strcmp(name, driver) == 0)
      {
        fprintf(temp, "Driver: %s, Password: %s, BusLine: %s, CurrentStation: %d, Direction: %d\n", driver, pass, busLine, currentStation, direction);
      }
      else
      {
        fputs(line, temp);
      }
    }
    else
    {
      fputs(line, temp);
    }
  }

  fclose(fp);
  fclose(temp);
  remove("Drivers.txt");
  rename("Temp.txt", "Drivers.txt");
}

int isDuplicateStart(char *boardingPoint, char duplicateStart[][100], int dupeCount)
{
  for (int i = 0; i < dupeCount; i++)
  {
    // เจอป้ายขึ้นซ้ำ
    if (strcmp(boardingPoint, duplicateStart[i]) == 0)
    {
      return 1;
    }
  }
  return 0;
}

int isDuplicateStop(char *stoppingPoint, char duplicateStop[][100], int dupeCount)
{
  for (int i = 0; i < dupeCount; i++)
  {
    // เจอป้ายลงซ้ำ
    if (strcmp(stoppingPoint, duplicateStop[i]) == 0)
    {
      return 1;
    }
  }
  return 0;
}

void viewPassengerDriver(char *bus)
{
    char line[200];
    char duplicateStart[50][100];
    char duplicateStop[50][100];
    int startCount = 0, stopCount = 0, foundPas = 0;

    FILE *fptr = openfile("Bookings.txt", "r");
    if (!fptr)
    {
        printf("\033[1;31mError: Could not open Bookings.txt.\033[0m\n");
        return;
    }

    system(CLEAR_COMMAND);
    printf("==========================================================\n");
    printf("                 PASSENGER DRIVER VIEW                  \n");
    printf("==========================================================\n");
    printf(" Driver Name   : %-38s \n", name);
    printf(" Bus Line      : %-38s \n", bus);
    printf("==========================================================\n");

    while (fgets(line, sizeof(line), fptr))
    {
        char Name[50], boardingPoint[50], stoppingPoint[50], bookingDriverName[50], passengerBusLine[50];
        sscanf(line, "Ticket ID: %*[^,], Name: %[^,], Bus Line: %[^,], Boarding: %[^,], Stopping: %[^,], Driver: %[^\n]",
               Name, passengerBusLine, boardingPoint, stoppingPoint, bookingDriverName);

        if (strcmp(passengerBusLine, bus) == 0 && strcmp(name, bookingDriverName) == 0)
        {
            foundPas = 1;

            if (!isDuplicateStart(boardingPoint, duplicateStart, startCount))
            {
                strcpy(duplicateStart[startCount], boardingPoint);
                startCount++;
            }

            if (!isDuplicateStop(stoppingPoint, duplicateStop, stopCount))
            {
                strcpy(duplicateStop[stopCount], stoppingPoint);
                stopCount++;
            }
        }
    }
    fclose(fptr);

    if (!foundPas)
    {
        printf("\033[1;31mNo passengers found for this driver on bus line %s.\033[0m\n", bus);
    }
    else
    {
        printf(" \033[1;36mBoarding Points\033[0m                                     \n");
        for (int i = 0; i < startCount; i++)
        {
            printf("%s%s", duplicateStart[i], (i < startCount - 1) ? ", " : "\n");
        }

        printf("==========================================================\n");
        printf(" \033[1;36mStopping Points\033[0m                                          \n");
        for (int i = 0; i < stopCount; i++)
        {
            printf("%s%s", duplicateStop[i], (i < stopCount - 1) ? ", " : "\n");
        }

        printf("==========================================================\n");
        printf(" \033[1;36mBusy stations (Boarding = Stopping)\033[0m      \n");
        int intersected = 0;
        for (int i = 0; i < startCount; i++)
        {
            for (int j = 0; j < stopCount; j++)
            {
                if (strcmp(duplicateStart[i], duplicateStop[j]) == 0)
                {
                    printf("%s%s", duplicateStart[i], (intersected ? ", " : "\n"));
                    intersected = 1;
                }
            }
        }
        if (!intersected)
        {
            printf("No Busy stations found.\n");
        }
    }

    printf("==========================================================\n");
    printf("\033[1;32m    --- Press any key to continue ---\033[0m\n");
    getch();
}


void userMenu(const char *username, int seat, char *bus)
{
  while (1)
  {
    system(CLEAR_COMMAND);
    printf("========================================\n");
    printf("|           Welcome @%-16s  |\n", username);
    printf("========================================\n");
    printf("|               USER MENU              |\n");
    printf("========================================\n");
    printf("| Press [1] -> Book a Ticket           |\n");
    printf("| Press [2] -> View Bookings           |\n");
    printf("| Press [3] -> Cancel Booking          |\n");
    printf("| Press [4] -> Log Out                 |\n");
    printf("========================================\n");
    printf("Press a key to select your choice: ");
    choice = getch();
    printf("\n========================================\n");

    if (choice == '1')
    {
      bookTicket(&seat, bus);
      printf("\033[1;32m--- Press any key to continue ---\033[0m\n");
      getch();
    }
    else if (choice == '2')
    {
      viewReserve(1);
      printf("\033[1;32m--- Press any key to exit ---\033[0m\n");
      getch();
    }
    else if (choice == '3')
    {
      cancelticket(username);
    }
    else if (choice == '4')
    {
      system(CLEAR_COMMAND);
      printf("Exiting User Menu...\n");
      loadingStatusBar(1);
      system(CLEAR_COMMAND);
      return;
    }
  }
}

void staffMenu(int seat, int driver)
{
  int count = 0;
  while (1)
  {
    count = 0;
    count = countDriver(count);
    system(CLEAR_COMMAND);
    printf("========================================\n");
    printf("|              STAFF MENU              |\n");
    printf("========================================\n");
    printf("| Press [1] -> View Bookings           |\n");
    printf("| Press [2] -> Add Driver              |\n");
    printf("| Press [3] -> Remove Driver           |\n");
    printf("| Press [4] -> View Drivers            |\n");
    printf("| Press [5] -> Log Out                 |\n");
    printf("========================================\n");
    printf("| Total drivers: %-20d  |\n", count);
    printf("========================================\n");
    printf("Press a key to select your choice: ");
    choice = getch();
    printf("\n========================================\n");

    if (choice == '1')
    {
      system(CLEAR_COMMAND);
      viewReserve(2);
      printf("\033[1;32m--- Press any key to exit ---\033[0m\n");
      getch();
    }
    else if (choice == '2')
    {
      system(CLEAR_COMMAND);
      addDriver(&count);
    }
    else if (choice == '3')
    {
      system(CLEAR_COMMAND);
      removeDriver();
    }
    else if (choice == '4')
    {
      system(CLEAR_COMMAND);
      viewDrivers();
      printf("\033[1;32m--- Press any key to exit ---\033[0m\n");
      getch();
    }
    else if (choice == '5')
    {
      system(CLEAR_COMMAND);
      printf("Exiting Staff Menu...\n");
      loadingStatusBar(1);
      system(CLEAR_COMMAND);
      return;
    }
  }
}

void removePassengersAtStation(char *bus, int currentStation)
{
  FILE *fp = openfile("Bookings.txt", "r");
  FILE *temp = openfile("Temp.txt", "w");

  char line[200];
  int removedCount = 0;

 printf("\n\033[1;32mRemoving passengers at station: %s\033[0m\n", station[currentStation - 1]);

  while (fgets(line, sizeof(line), fp))
  {
    char ticketID[10], username[50], bookingBus[10], boarding[50], stopping[50], driver[50], space[50] = " ";
    if (sscanf(line, "Ticket ID: %[^,], Name: %[^,], BusLine: %[^,], Boarding: %[^,], Stopping: %[^,], Driver: %[^\n]",
               ticketID, username, bookingBus, boarding, stopping, driver) == 6)
    {
      strcat(space, stopping);
      if (strcmp(bookingBus, bus) == 0 && strcmp(space, station[currentStation - 1]) == 0 && strcmp(name, driver) == 0)
      {
        printf("\033[1;32mPassenger %s (Ticket ID: %s) removed at station %s.\033[0m\n", username, ticketID, stopping);
        removedCount++;
      }
      else
      {
        fputs(line, temp);
      }
    }
  }

  fclose(fp);
  fclose(temp);

  remove("Bookings.txt");
  rename("Temp.txt", "Bookings.txt");

  if (removedCount == 0)
  {
    printf("\033[1;32mNo passengers to remove at station: %s\033[0m\n", station[currentStation - 1]);
  }
}

int shouldStopAtStation(int currentstation, int direction)
{
  FILE *fp = fopen("Bookings.txt", "r");
  if (!fp)
  {
    printf("Error: Unable to open Bookings.txt\n");
    return 0;
  }

  char line[250];
  char boarding[50], stopping[50], driver[50];
  int shouldStop = 0;

  if (direction == 1 && currentstation != size)
  {
    while (fgets(line, sizeof(line), fp))
    {
      char spacestopping[70] = " ", spaceboarding[70] = " ";
      if (sscanf(line, "Ticket ID: %*[^,], Name: %*[^,], BusLine: %*[^,], Boarding: %[^,], Stopping: %[^,], Driver: %[^\n]", boarding, stopping, driver) == 3)
      {
        strcat(spaceboarding, boarding);
        strcat(spacestopping, stopping);
        if (strcmp(driver, name) == 0 && (strcmp(station[currentstation], spaceboarding) == 0 || strcmp(station[currentstation], spacestopping) == 0))
        {
          shouldStop = 1;
          break;
        }
      }
    }
  }
  else if (direction == -1 && currentstation != 1)
  {
    while (fgets(line, sizeof(line), fp))
    {
      char spacestopping[70] = " ", spaceboarding[70] = " ";
      if (sscanf(line, "Ticket ID: %*[^,], Name: %*[^,], BusLine: %*[^,], Boarding: %[^,], Stopping: %[^,], Driver: %[^\n]", boarding, stopping, driver) == 3)
      {
        strcat(spaceboarding, boarding);
        strcat(spacestopping, stopping);
        if (strcmp(driver, name) == 0 && (strcmp(station[currentstation - 2], spaceboarding) == 0 || strcmp(station[currentstation - 2], spacestopping) == 0))
        {
          shouldStop = 1;
          break;
        }
      }
    }
  }
  else
  {
    return 1;
  }

  fclose(fp);
  return shouldStop;
}

void deleteTicketsByDriver(const char *driverName)
{
    FILE *fp = openfile("Bookings.txt", "r");
    FILE *temp = openfile("Temp.txt", "w");
    char line[200];
    int ticketsRemoved = 0;

    while (fgets(line, sizeof(line), fp))
    {
        char currentDriver[50];
        if (sscanf(line, "Ticket ID: %*[^,], Name: %*[^,], BusLine: %*[^,], Boarding: %*[^,], Stopping: %*[^,], Driver: %[^\n]", currentDriver) == 1)
        {
            if (strcmp(currentDriver, driverName) == 0)
            {
                ticketsRemoved++;
                continue;
            }
        }
        fputs(line, temp);
    }

    fclose(fp);
    fclose(temp);

    remove("Bookings.txt");
    rename("Temp.txt", "Bookings.txt");

    printf("\033[1;33mRemoved %d tickets for driver '%s'.\033[0m\n", ticketsRemoved, driverName);
}

void driverMenu(char *bus)
{
  int currentStation = 1;
  int direction = 1; // outbound direction=1 inbount direction = -1
  char line[200];

  FILE *fp = openfile("Drivers.txt", "r");
  if (fp)
  {
    while (fgets(line, sizeof(line), fp))
    {
      int tempStation, tempDirection;
      char tempDriver[50], tempBus[10];
      if (sscanf(line, "Driver: %[^,], Password: %[^,], BusLine: %[^,], CurrentStation: %d, Direction: %d",
                 tempDriver, pass, tempBus, &tempStation, &tempDirection) == 5)
      {
        if (strcmp(name, tempDriver) == 0)
        {
          currentStation = tempStation;
          direction = tempDirection;
          strcpy(bus, tempBus);
          break;
        }
      }
    }
    fclose(fp);
  }

  while (1)
  {
    readstation(&size);
    system(CLEAR_COMMAND);

    if (currentStation == 1 && direction == -1)
        {
            direction = 1;
            updateDriverStation(name, bus, currentStation, direction);
            deleteTicketsByDriver(name);
            printf("\033[1;33mAutomatically switched direction to Outbound.\033[0m\n");
        }
        else if (currentStation == size && direction == 1)
        {
            direction = -1;
            updateDriverStation(name, bus, currentStation, direction);
            deleteTicketsByDriver(name);
            printf("\033[1;33mAutomatically switched direction to Inbound.\033[0m\n");
        }

    printf("========================================\n");
    printf("|            DRIVER MENU (BETA)        |\n");
    printf("========================================\n");
    printf("| Press [1] -> Update Current Station  |\n");
    printf("| Press [2] -> Change Direction        |\n");
    printf("| Press [3] -> View Passengers by Line |\n");
    printf("| Press [4] -> Log Out                 |\n");
    printf("========================================\n");
    printf("| Bus Line: %-26s |\n", bus);
    printf("| Current Station:%-20s                 \n", station[currentStation - 1]);
    printf("| Direction: %-25s |\n", direction == 1 ? "Outbound" : "Inbound");
    printf("| Next Station: %-22s |\n", shouldStopAtStation(currentStation, direction) ? "Stop" : "Skip");
    printf("========================================\n");
    printf("Press a key to select your choice: ");
    choice = getch();
    printf("\n========================================\n");

    if (choice == '1')
    {
    system(CLEAR_COMMAND);
    int isValid = 0;
    int quit = 0;
    while (!isValid)
    {
    printf("========================================\n");
    printf("|       Update Current Station         |\n");
    printf("========================================\n");
    readstation(&size);

        printf("\nEnter your current station number (Type 'Quit' to exit): ");
        char input[20];
        fgets(input, sizeof(input), stdin);
         if (input[strcspn(input, "\n")] != '\n')
        {
            clearBuffer();
            system(CLEAR_COMMAND);
            printf("\033[1;31mInput is too long! Please try again.\033[0m\n");
            continue;
        }
        input[strcspn(input, "\n")] = '\0';
        if (strcmp(strlwr(input),"quit") == 0) { 
          quit =1;
          break;}

        isValid = 1;
        for (int i = 0; input[i] != '\0'; i++)
        {
            if (!isdigit(input[i]))
            {
                isValid = 0;
                break;
            }
        }

        if (isValid)
        {
            currentStation = atoi(input);
            if (currentStation < 1 || currentStation > size)
            {
              system(CLEAR_COMMAND);
                printf("\033[1;31mInvalid station choice! Please try again.\033[0m\n");
                isValid = 0;
            }
        }
        else
        {
          system(CLEAR_COMMAND);
            printf("\033[1;31mInvalid input! Only integer numbers are allowed.\033[0m\n");
        }
    }
    if(quit==1) continue;

    updateDriverStation(name, bus, currentStation, direction);
    removePassengersAtStation(bus, currentStation);
    printf("\033[1;32mCurrent station updated successfully to station %d.\033[0m\n", currentStation);
    printf("\033[1;32m--- Press any key to continue ---\033[0m\n");
    getch();
    }

    else if (choice == '2')
    {
      system(CLEAR_COMMAND);
      printf("========================================\n");
      printf("|          Change Direction            |\n");
      printf("========================================\n");
      printf("Current Direction: %s\n", direction == 1 ? "Outbound" : "Inbound");
      printf("Press [1] to switch to Outbound\n");
      printf("Press [2] to switch to Inbound\n");
      printf("Press anykey to cancel\n");
      printf("========================================\n");
      printf("Enter your choice: ");
      char newDirection;
      newDirection = getch();

      if (newDirection == '1' || newDirection == '2')
      {
        direction = (newDirection == '1') ? 1 : -1; // Update direction
        updateDriverStation(name, bus, currentStation, direction);
        deleteTicketsByDriver(name);
        printf("\n\033[1;32mDirection updated successfully to %s.\033[0m\n",
               direction == 1 ? "Outbound" : "Inbound");
      }
      else
      {
        system(CLEAR_COMMAND);
        printf("Exiting to driver menu...\n");
        loadingStatusBar(1);
      }
    }

    else if (choice == '3')
    {
      system(CLEAR_COMMAND);
      viewPassengerDriver(bus);
    }
    else if (choice == '4')
    {
      system(CLEAR_COMMAND);
      printf("Returning to driver menu...\n");
      loadingStatusBar(1);
      system(CLEAR_COMMAND);
      return;
    }
  }
}

int countSeatsForDriver(const char *driverName)
{
  FILE *fp = openfile("Bookings.txt", "r");
  if (!fp)
  {
    printf("Error: Unable to open file.\n");
    return -1; // Return -1 if the file cannot be opened
  }

  char line[200], currentDriver[50];
  int seatCount = 0;

  while (fgets(line, sizeof(line), fp))
  {
    if (sscanf(line, "Ticket ID: %*[^,], Name: %*[^,], BusLine: %*[^,], Boarding: %*[^,], Stopping: %*[^,], Driver: %[^\n]",
               currentDriver) == 1)
    {
      if (strcmp(currentDriver, driverName) == 0)
      {
        seatCount++;
      }
    }
  }

  fclose(fp);
  return seatCount;
}

int countDriver(int count)
{
  FILE *fp = openfile("Drivers.txt", "r");
  int ch;
  while (!feof(fp))
  {
    ch = fgetc(fp);
    if (ch == '\n')
      count++;
  }
  fclose(fp);
  return count;
}