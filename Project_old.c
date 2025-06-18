#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <conio.h>
void getPassword(char *password, int maxLength) {
    int i = 0;
    char ch;
    while (1) {
        ch = getch(); // Get a single character without echoing
        if (ch == '\r') { // Enter key
            password[i] = '\0';
            break;
        } else if (ch == '\b' && i > 0) { // Backspace handling
            printf("\b \b");
            i--;
        } else if (ch != '\b' && i < maxLength - 1) {
            password[i++] = ch;
            printf("*"); // Print asterisk instead of character
        }
    }
}
#define CLEAR_COMMAND "cls"
#else
#include <termios.h>
#include <unistd.h>
void getPassword(char *password, int maxLength) {
    struct termios old, new;
    tcgetattr(STDIN_FILENO, &old); // Get current terminal attributes
    new = old;
    new.c_lflag &= ~ECHO; // Disable echoing
    tcsetattr(STDIN_FILENO, TCSANOW, &new);

    // Read the password
    fgets(password, maxLength, stdin);

    // Restore terminal settings
    tcsetattr(STDIN_FILENO, TCSANOW, &old);

    // Remove trailing newline
    char *newline = strchr(password, '\n');
    if (newline) *newline = '\0';
}
#define CLEAR_COMMAND "clear"
#endif

#define MAX_PASSENGER 30
#define STAFF_PASS "wowza55+"
#define DRIVER_PASS "busss"
#define MAX_DRIVERS 10
#define MAX_BUS_LINES 3

typedef struct {
  char name[50];
  int busline;
  char pass[50];
  char start[50], stop[50];
} Passenger;

typedef struct {
  char name[50];
  int busline;
} Driver;

Passenger pas[MAX_PASSENGER];
Driver dri[MAX_DRIVERS];

//แจ้งสถานีที่มีของเเต่ละสาย
char *stations[MAX_BUS_LINES][3] = {{"Station A1", "Station A2", "Station A3"},
                                    {"Station B1", "Station B2", "Station B3"},
                                    {"Station C1", "Station C2", "Station C3"}};

//แสดงสถานีของเเต่ละสาย
void displaystations(int busline) {
  printf("\nStations for bus line %d:\n", busline);
  for (int i = 0; i < 3; i++) {
    printf("%d. %s\n", i + 1, stations[busline - 1][i]);
  }
}

// Function แสดงเพิ่มข้อมูลของpassenger
void bookTicket(Passenger pas[], int *seat) {
  char name[50], start[50], stop[50],pass[50];
  int busline,startchoice,stopchoice;
  FILE *fp = fopen("bookings.txt", "a+");
  if (!fp) {
    printf("Cannot open file\n");
    return;
  }

  if (*seat >= MAX_PASSENGER) {
    system(CLEAR_COMMAND);
    printf("This bus is full!\n");
    fclose(fp);
    return;
  }
  system(CLEAR_COMMAND);
  printf("Enter your name : ");
  getchar();
  fgets(name, sizeof(name), stdin);
  name[strcspn(name, "\n")] = '\0'; 
  printf("Select Bus Line(1-%d): ", MAX_BUS_LINES);
  scanf("%d", &busline);
  printf("\n");
  if (busline < 1 || busline > MAX_BUS_LINES) {
    printf("Invalid bus line!\n");
    return;
  }

  displaystations(busline);
  printf("Starting point : ");
  scanf("%d", &startchoice);
  if (startchoice > 3 || startchoice < 1) {
    printf("Invalid station!\n");
    return;
  }
  strcpy(start,stations[busline-1][startchoice-1]);
  printf("Your Stop : ");
  scanf("%d", &stopchoice);
  if (stopchoice > 3 || stopchoice < 1) {
    printf("Invalid station!\n");
    return;
  }
  if(strcmp(stop,start) == 0){
    system(CLEAR_COMMAND);
    printf("Invalid choice!\n");
    return;
  }
  system(CLEAR_COMMAND);
  printf("please enter your password :");
  getchar();
  getPassword(pass,sizeof(pass));

  strcpy(stop,stations[busline-1][stopchoice-1]);

  strcpy(pas[*seat].name, name);
  pas[*seat].busline = busline;
  strcpy(pas[*seat].start, start);
  strcpy(pas[*seat].stop, stop);
  strcpy(pas[*seat].pass, pass);
  (*seat)++;
  fclose(fp);

//store to file
  fp = fopen("bookings.txt", "a");
      if (!fp) {
          printf("Error opening file!\n");
          return;
      }
      fprintf(fp, "Name: %s, Bus Line: %d, Boarding: %s, Stopping: %s, Password: %s \n",
              name, busline, start, stop, pass);
      fclose(fp);

      printf("Ticket booked successfully for %s on Bus Line %d, Boarding at %s, Stopping at %s \n",
             name, busline, start, stop);
  }


// Function แสดงข้อมูลทั้งหมดที่เพิ่ม
void viewReserve() {
  FILE *fp = fopen("bookings.txt", "r");
  if (!fp) {
      printf("Cannot open file\n");
      return;
  }
  char line[200];
  printf("\n%-15s %-10s %-20s %-20s\n", "Name", "Bus Line", "Boarding Point", "Stopping Point");
  printf("-----------------------------------------------------------------------------------\n");
  while (fgets(line, sizeof(line), fp)) {
      char name[50], boardingPoint[50], stoppingPoint[50];
      int busLine;
      sscanf(line, "Name: %[^,], Bus Line: %d, Boarding: %[^,], Stopping: %[^,]",name, &busLine, boardingPoint, stoppingPoint);
      printf("%-15s %-10d %-20s %-20s\n", name, busLine, boardingPoint, stoppingPoint);
  }

  fclose(fp);
}


// Cancel seat
void cancelticket() {
  char name[50],pass[50];
  int found=0;
  char line[200];
  FILE *fp = fopen("bookings.txt", "r");
  FILE *tempFile = fopen("temp.txt", "w");
  if (!fp || !tempFile) {
    printf("Error opening file!\n");
    return;
  }
    printf("Enter your name: ");
    getchar();
    fgets(name,sizeof(name),stdin);
    name[strcspn(name,"\n")]='\0';

    printf("Enter your password: ");
    fgets(pass,sizeof(pass),stdin);
    pass[strcspn(pass, "\n")] = '\0';
        while (fgets(line, sizeof(line), fp)) {
            if (strstr(line, pass) == NULL && strstr(line,pass) == NULL) {
                fputs(line, tempFile); 
            } else {
                found = 1;
            }
        }

        fclose(fp);
        fclose(tempFile);

        if (found) {
            remove("bookings.txt");
            rename("temp.txt", "bookings.txt");
            printf("Booking for %s removed successfully.\n", name);
        } else {
            remove("temp.txt");
            printf("Booking for %s not found.\n", name);
        }
    }

// Function เพิ่ม driver
void addDriver(int *dri) {
  char name[50];
  int busline;
  FILE *fp = fopen("drivers.txt", "a+");

  if (!fp) {
    printf("Error opening file!\n");
    return;
  }

  if (*dri >= MAX_DRIVERS) {
    system(CLEAR_COMMAND);
    printf("Driver is full!\n");
    fclose(fp);
    return;
  }

  printf("Enter driver name: ");
  scanf("%s", name);
  printf("Enter the bus line the driver is assigned to (1-%d): ",
         MAX_BUS_LINES);
  scanf("%d", &busline);

  if (busline < 1 || busline > MAX_BUS_LINES) {
    printf("Invalid bus line!\n");
    fclose(fp);
    return;
  }

  fprintf(fp, "Driver: %s, Bus Line: %d\n", name, busline);

  fclose(fp);

  printf("Driver %s added successfully to Bus Line %d.\n", name, busline);
}

// Function ลบ driver
void removeDriver() {
  char name[50];
  int found = 0;

  printf("Enter the name of the driver to remove: ");
  scanf("%s", name);

  FILE *fp = fopen("drivers.txt", "r");
  FILE *temp = fopen("temp.txt", "w");
  if (!fp || !temp) {
    printf("Error opening file!\n");
    return;
  }

  char line[100];
  while (fgets(line, sizeof(line), fp)) {
    if (strstr(line, name) == NULL) {
      fputs(line, temp);
    } else {
      found = 1;
    }
  }

  fclose(fp);
  fclose(temp);

  if (found == 1) {
    remove("drivers.txt");
    rename("temp.txt", "drivers.txt");
    printf("Driver %s removed successfully.\n", name);
  } else {
    remove("temp.txt");
    printf("Driver %s not found.\n", name);
  }
}

// Function ดู drivers
void viewDrivers() {
  FILE *fp = fopen("drivers.txt", "r");
  if (!fp) {
    printf("Error opening file!\n");
    return;
  }

  char line[100];
  printf("\nList of drivers:\n");

  while (fgets(line, sizeof(line), fp)) {
    printf("%s", line);
  }

  printf("\n");
  fclose(fp);
}

void viewPassengerDriver(int busline) {
  FILE *fp = fopen("drivers.txt", "r");
  if (!fp) {
    printf("Cannot open file\n");
    return;
  }

  char line[200];
  int foundDri = 0;

  printf("\nDrivers for Bus Line %d\n", busline);
  printf("----------------------------------------------------------\n");

  while (fgets(line, sizeof(line), fp)) {
    char name[50];
    int DriverBusLine;

    sscanf(line, "Driver: %[^,], Bus Line: %d", name, &DriverBusLine);

    if (DriverBusLine == busline) {
      printf("%s\n", name);
      foundDri = 1;
    }

    if (!foundDri) {
      printf("No drivers found for Bus Line %d.\n", busline);
    }
  }

  fclose(fp);

  FILE *fptr = fopen("bookings.txt", "r");
  if (!fptr) {
    printf("Cannot open file\n");
    return;
  }

  int foundPas = 0;

  printf("\nPassengers for Bus Line %d:\n", busline);
  printf("----------------------------------------------------------\n");
  printf("%-20s %-20s %-20s\n", "Name", "Boarding Point", "Stopping Point");
  printf("----------------------------------------------------------\n");

  while (fgets(line, sizeof(line), fptr)) {
    char name[50], boardingPoint[50], stoppingPoint[50];
    int passengerBusLine;

    sscanf(line, "Name: %[^,], Bus Line: %d, Boarding: %[^,], Stopping: %[^,]",
           name, &passengerBusLine, boardingPoint, stoppingPoint);

    if (passengerBusLine == busline) {
      printf("%-20s %-20s %-20s\n", name, boardingPoint, stoppingPoint);
      foundPas = 1;
    }
  }
  printf("----------------------------------------------------------\n");

  if (!foundPas) {
    printf("No passengers found for Bus Line %d.\n", busline);
  }

  fclose(fptr);
}

// User menu
void userMenu(int seat) {
  system(CLEAR_COMMAND);
  int choice;
  do {
    printf("===== User Menu =====\n");
    printf("1. Book a Ticket\n");
    printf("2. View Bookings\n");
    printf("3. Cancel Booking\n");
    printf("4. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
      bookTicket(pas,&seat);
    }
    else if (choice == 2) {
      viewReserve();
    }
    else if (choice == 3) {
      cancelticket();
    }
    else if (choice ==4) {
      system(CLEAR_COMMAND);
      return;
    }
    else
      printf("Invalid choice! Please try again.\n");

  } while(1);
}

// Staff menu
void staffMenu(int seat, int driver) {
  int choice;
  do{
    printf("===== Staff Menu =====\n");
      printf("1. View Bookings\n"); //View's staff are beable to see the password of User
      printf("2. Add Driver\n");
      printf("3. Remove Driver\n");
      printf("4. View Drivers\n");
      printf("5. Exit\n");
      printf("Enter your choice: ");
      scanf("%d", &choice);

      if(choice == 1){
        FILE *fp = fopen("bookings.txt", "r");
        if (!fp) {
            printf("Cannot open file\n");
            return;
        }
        char line[200];
        printf("\n%-15s %-10s %-20s %-20s %-10s\n", "Name", "Bus Line", "Boarding Point", "Stopping Point", "Password");
        printf("-----------------------------------------------------------------------------------\n");
        while (fgets(line, sizeof(line), fp)) {
            char name[50], boardingPoint[50], stoppingPoint[50], pass[50];
            int busLine;
            sscanf(line, "Name: %[^,], Bus Line: %d, Boarding: %[^,], Stopping: %[^,], Password: %[^,]\n",name, &busLine, boardingPoint, stoppingPoint, pass);
            printf("%-15s %-10d %-20s %-20s %-10s\n", name, busLine, boardingPoint, stoppingPoint, pass);
        }

        fclose(fp);
      } 
      else if(choice == 2){
        addDriver(&driver);
      } 
      else if (choice == 3){
        removeDriver();
      } 
      else if (choice == 4){
        viewDrivers();
      } 
      else if (choice == 5){
        printf("Exiting Staff Menu...\n");
        system(CLEAR_COMMAND);
        return;
      } 
      else
          printf("Invalid choice! Please try again.\n");

    } while(1);
  } 

//Driver Menu
void driverMenu(Driver dri[], int numDriver) {
  int choice;
  do {
    printf("===== Driver Menu =====\n");
    printf("1. View Passengers by Bus Line\n");
    printf("2. Exit\n");
    printf("\nNumber of Drivers : %d\n", numDriver);
    printf("\nEnter your choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
      int busline;
      printf("Enter the bus line to view passengers (1-%d): ", MAX_BUS_LINES);
      scanf("%d", &busline);
      if (busline >= 1 && busline <= MAX_BUS_LINES) {
        system(CLEAR_COMMAND);
        viewPassengerDriver(busline);
      } else
        printf("Invalid bus line!\n");
    } else if (choice == 2) {
      printf("Exiting Driver Menu...\n");
      system(CLEAR_COMMAND);
      return;
    } else
      printf("Invalid choice! Please try again.\n");

  } while (1);
}

int countSeat(FILE *fp) {
  int ch, seat = 0;
  while (!feof(fp)) {
    ch = fgetc(fp);
    if (ch == '\n')
      seat++;
  }
  return seat;
}

int countDriver(FILE *fp) {
  int ch, count = 0;
  while (!feof(fp)) {
    ch = fgetc(fp);
    if (ch == '\n')
      count++;
  }
  return count;
}

// Main Function
int main() {
  int numSeat;
  FILE *fp = fopen("bookings.txt", "r");
  if (!fp) {
    fp = fopen("bookings.txt", "w");
    if (!fp) {
      printf("Cannot create file\n");
      return 0;
    }
    fclose(fp);
    fp = fopen("bookings.txt", "a+");
  } else {
    fp = fopen("bookings.txt", "a+");
  }

  numSeat = countSeat(fp);
  fclose(fp);

  int numDriver;
  FILE *fptr = fopen("drivers.txt", "r");
  if (!fptr) {
    fptr = fopen("drivers.txt", "w");
    if (!fptr) {
      printf("Cannot create file\n");
      return 0;
    }
    fclose(fptr);
    fptr = fopen("drivers.txt", "a+");
  } else {
    fptr = fopen("drivers.txt", "a+");
  }

  numDriver = countDriver(fptr);
  fclose(fptr);

  do {
    int choice;
    printf(
        "Select Role:\n1.User\n2.Staff\n3.Driver\n4.Quit\nEnter your choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
      userMenu(numSeat);
    } else if (choice == 2) {
      char password[20];
      printf("Enter staff's Password: ");
      scanf("%s", password);
      if (strcmp(password, STAFF_PASS) == 0) {
        system(CLEAR_COMMAND);
        printf("--Logged in successfully--\n");
        staffMenu(numSeat, numDriver);
      } else {
        system(CLEAR_COMMAND);
        printf("Incorrect Password\n");
      }
    } else if (choice == 3) {
      char password[20];
      printf("Enter Driver's Password: ");
      scanf("%s", password);
      if (strcmp(password, DRIVER_PASS) == 0) {
        system(CLEAR_COMMAND);
        printf("--Logged in successfully--\n");
        driverMenu(dri, numDriver);
      } else {
        system(CLEAR_COMMAND);
        printf("Incorrect Password\n");
      }
    } else if (choice == 4)
      break;
    else {
      system(CLEAR_COMMAND);
      printf("Invalid choice!\n");
      
    }
  } while (1);

  return 0;
}
