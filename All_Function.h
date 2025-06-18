#ifndef ALL_FUNCTION_H
#define ALL_FUNCTION_H
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include <limits.h>

#ifdef _WIN32
#include <conio.h>
#define CLEAR_COMMAND "cls"
#else
#include <termios.h>
#include <unistd.h>
char getch();
#define CLEAR_COMMAND "clear"
#endif

#define MAX_PASSENGER 30
#define STAFF_USERNAME "staff"
#define STAFF_PASS "55555"
#define MAX_DRIVERS 10
#define MAX_BUS_LINES 4
#define maxlength 15
#define MAX_POINTS 100

extern char bus[10], id[6];
extern char **station;
extern char name[maxlength + 1];
extern char pass[maxlength + 1];
extern int seat, count, size;
extern char choice;

FILE *openfile(const char *filename, const char *mode);
void regis(char *name, char *pass, char *file);
void signin(char *name, char *pass, char *file);
int validateAlpha(char *input , char *x);
int validateInt(char *input, char *x);
int isValidLogin(char *name, char *pass, char *file);
int isDuplicateUser(char *name, char *file);
void getname(char *name,char *x);
void getPassword(char *pass);
int check(char *name, char *pass, char *file);
void bookTicket(int *seat, char *bus);
void viewReserve(int x);
void cancelticket();
int countSeatsForDriver(const char *driverName);
void removePassengersAtStation(char *bus, int currentStation);
void addDriver(int *dri);
void removeDriver();
void viewDrivers();
void updateDriverStation(char *name, char *bus, int currentStation, int direction);
void viewPassengerDriver(char *bus);
void userMenu(const char *username, int seat, char *bus);
void staffMenu(int seat, int driver);
void driverMenu(char *bus);
int countDriver(int count);
int quit(char *x);
char *strlwr(char *str);
void delay(int milliseconds);
int displaystations(char *bus);
int selectbusline(char *bus);
void loadingStatusBar(int duration);
void readstation(int *i);
void generateRandomID(char *id);
void addWord(char ***arr, int size, char *newWord);
int isDuplicateStart(char *boardingPoint, char duplicateStart[][100], int dupeCount);
int isDuplicateStop(char *stoppingPoint, char duplicateStop[][100], int dupeCount);
int findClosestAvailableDriver(char *bus, int boardingStation, int direction, char *closestDriver);
void deleteTicketsByDriver(const char *driverName);
int limit(int x);

#endif