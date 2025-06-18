#include "All_Function.h"

int main()
{
  srand(time(NULL));
  do
  {
    system(CLEAR_COMMAND);
    printf("========================================\n");
    printf("|              MAIN MENU               |\n");
    printf("========================================\n");
    printf("| Press [1] -> User                    |\n");
    printf("| Press [2] -> Driver                  |\n");
    printf("| Press [3] -> Staff                   |\n");
    printf("| Press [4] -> Exit                    |\n");
    printf("========================================\n");
    printf("Press a key to select your choice: ");
    choice = getch();
    printf("\n========================================\n");

    if (choice == '1')
    {
      while (1)
      {
        system(CLEAR_COMMAND);
        printf("========================================\n");
        printf("|              USER MENU               |\n");
        printf("========================================\n");
        printf("| Press [1] -> Sign In                 |\n");
        printf("| Press [2] -> Register                |\n");
        printf("| Press [3] -> Exit                    |\n");
        printf("========================================\n");
        printf("Press a key to select your choice: ");
        choice = getch();
        printf("\n========================================\n");
        if (choice == '1')
        {
          while (1)
          {
            system(CLEAR_COMMAND);
            signin(name, pass, "User.txt");
            if (quit(name) == 0 || quit(pass) == 0)
              break;
            if (quit(name) != 0 || quit(pass) != 0)
            {
              userMenu(name, seat, bus);
              break;
            }
          }
        }
        else if (choice == '2')
        {
          while (1)
          {
            system(CLEAR_COMMAND);
            regis(name, pass, "User.txt");
            if (quit(name) == 0 || quit(pass) == 0)
              break;
            if (quit(name) != 0 || quit(pass) != 0)
            {
              userMenu(name, seat, bus);
              break;
            }
          }
        }
        else if (choice == '3')
        {
          break;
        }
      }
    }

    else if (choice == '2')
    {
      while (1)
      {
        system(CLEAR_COMMAND);
        printf("========================================\n");
        printf("|              Driver MENU             |\n");
        printf("========================================\n");
        printf("| Press [1] -> Sign In                 |\n");
        printf("| Press [2] -> Exit                    |\n");
        printf("========================================\n");
        printf("Press a key to select your choice: ");
        choice = getch();
        printf("\n========================================\n");
        if (choice == '1')
        {
          while (1)
          {
            system(CLEAR_COMMAND);
            signin(name, pass, "Drivers.txt");
            if (quit(name) == 0 || quit(pass) == 0)
            {
              break;
            }
            if (quit(name) != 0 || quit(pass) != 0)
            {
              driverMenu(bus);
              break;
            }
          }
        }
        else if (choice == '2')
        {
          break;
        }
      }
    }
    else if (choice == '3')
    {
      system(CLEAR_COMMAND);
      while (1)
      {
        getname(name, "Signin");
        if (quit(name) == 0)
          break;
        getPassword(pass);
        if (quit(pass) == 0)
          break;
        if (strcmp(pass, STAFF_PASS) != 0 || strcmp(name, STAFF_USERNAME) != 0)
        {
          system(CLEAR_COMMAND);
          printf("\033[1;31mStaff username or password is incorrect!\033[0m\n");
          continue;
        }
        staffMenu(seat, count);
        break;
      }
    }
    else if (choice == '4')
    {
      system(CLEAR_COMMAND);
      printf("\n\033[1;31m========================================\n");
      printf("|                                      |\n");
      printf("|          Program Terminated          |\n");
      printf("|                                      |\n");
      printf("========================================\n");
      printf("              _______                             \n");
    printf("           .-'       `-.                         \n");
    printf("          /  |   _   _ \\                        \n");
    printf("         |   |  (o) (o) |                        \n");
    printf("          \\  |   .---.  |                        \n");
    printf("           '-|  \\___/  |                         \n");
    printf("             \\       /                           \n");
    printf("            __'\\___/'__                          \n");
    printf("         .-'   \\   /   `-.                       \n");
    printf("        /       '._.'     \\                      \n");
    printf("       / |                | \\                   \n");
    printf("      |  |                |  |                  \n");
    printf("       \\ |      _____     | /                   \n");
    printf("        \\|     |     |    |/                     \n");
    printf("         '  |_____|_____'.                     \n");
    printf("            (    ) (    )                     \n");
    printf("              '-'   '-'                        \n");
    printf("========================================\033[0m\n\n");
      break;
    }
  } while (1);
  return 0;
}