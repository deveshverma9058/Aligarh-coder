#include <stdio.h>
#include <string.h>



#define MAX_USERS 10
#define MAX_BUSES 5
#define MAX_SEATS 20
struct User {
    char username[20];
    char password[20];
};

struct Bus {
    int id;
    char from[20];
    char to[20];
    float fare;
    int seats[MAX_SEATS]; 
    char passenger[MAX_SEATS][30];
};

struct User users[MAX_USERS];
int userCount = 0;
struct Bus buses[MAX_BUSES];
int busCount = 0;
char loggedInUser[20] = "";

void registerUser();
int loginUser();
void addBus();
void viewBuses();
void showSeats(int bus_id);
void bookSeat(int bus_id, int seat_no, char name[]);
void payment(float amount);
void mainMenu();


void registerUser() {
    if (userCount >= MAX_USERS) {
        printf("User limit reached!\n");
        return;
    }
    char username[20], password[20];
    printf("Enter username: ");
    scanf("%s", username);
    printf("Enter password: ");
    scanf("%s", password);
    strcpy(users[userCount].username, username);
    strcpy(users[userCount].password, password);
    userCount++;
    printf("Registration successful!\n");
}

int loginUser() {
    char username[20], password[20];
    printf("Enter username: ");
    scanf("%s", username);
    printf("Enter password: ");
    scanf("%s", password);
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0 &&
            strcmp(users[i].password, password) == 0) {
            strcpy(loggedInUser, username);
            printf("Login successful! Welcome %s\n", username);
            return 1;
        }
    }
    printf("Invalid credentials!\n");
    return 0;
}


void addBus() {
    if (busCount >= MAX_BUSES) {
        printf("Bus limit reached!\n");
        return;
    }
    buses[busCount].id = busCount + 1;
    printf("Enter From: ");
    scanf("%s", buses[busCount].from);
    printf("Enter To: ");
    scanf("%s", buses[busCount].to);
    printf("Enter Fare: ");
    scanf("%f", &buses[busCount].fare);
    for (int i = 0; i < MAX_SEATS; i++) {
        buses[busCount].seats[i] = 0;
        strcpy(buses[busCount].passenger[i], "");
    }
    busCount++;
    printf("Bus added successfully!\n");
}

void viewBuses() {
    printf("\nAvailable Buses:\n");
    for (int i = 0; i < busCount; i++) {
        printf("Bus ID: %d | %s -> %s | Fare: %.2f\n",
               buses[i].id, buses[i].from, buses[i].to, buses[i].fare);
    }
}

void showSeats(int bus_id) {
    int index = bus_id - 1;
    printf("\nSeats for Bus %d (%s -> %s):\n", bus_id, buses[index].from, buses[index].to);
    for (int i = 0; i < MAX_SEATS; i++) {
        if (buses[index].seats[i] == 0)
            printf("[%2d:Empty] ", i+1);
        else
            printf("[%2d:%s] ", i+1, buses[index].passenger[i]);
        if ((i+1) % 4 == 0) printf("\n");
    }
}

void bookSeat(int bus_id, int seat_no, char name[]) {
    int index = bus_id - 1;
    if (seat_no < 1 || seat_no > MAX_SEATS) {
        printf("Invalid seat number!\n");
        return;
    }
    if (buses[index].seats[seat_no-1] == 1) {
        printf("Seat already booked by %s!\n", buses[index].passenger[seat_no-1]);
    } else {
        buses[index].seats[seat_no-1] = 1;
        strcpy(buses[index].passenger[seat_no-1], name);
        printf("\n--- Ticket Details ---\n");
        printf("Passenger: %s\n", name);
        printf("Bus: %s -> %s\n", buses[index].from, buses[index].to);
        printf("Seat No: %d | Fare: %.2f\n", seat_no, buses[index].fare);
        payment(buses[index].fare);
        printf("----------------------\n");
    }
}


void payment(float amount) {
    char method[10];
    printf("Enter Payment Method (UPI/Card/Cash): ");
    scanf("%s", method);
    printf("Processing payment of %.2f via %s...\n", amount, method);
    printf("Payment Successful!\n");
}


void mainMenu() {
    int choice, bus_id, seat_no;
    char name[30];

    while (1) {
        printf("\n--- Main Menu ---\n");
        printf("1. Add Bus\n");
        printf("2. View Buses\n");
        printf("3. View Seats\n");
        printf("4. Book Seat\n");
        printf("5. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            addBus();
            break;
        case 2:
            viewBuses();
            break;
        case 3:
            printf("Enter Bus ID: ");
            scanf("%d", &bus_id);
            showSeats(bus_id);
            break;
        case 4:
            printf("Enter Bus ID: ");
            scanf("%d", &bus_id);
            showSeats(bus_id);
            printf("Enter Seat No: ");
            scanf("%d", &seat_no);
            printf("Enter Passenger Name: ");
            scanf("%s", name);
            bookSeat(bus_id, seat_no, name);
            break;
        case 5:
            printf("Logged out.\n");
            return;
        default:
            printf("Invalid choice!\n");
        }
    }
}


int main() {
    int choice, loggedIn = 0;
    while (1) {
        printf("\n--- Bus Reservation System ---\n");
        printf("1. Register\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            registerUser();
            break;
        case 2:
            loggedIn = loginUser();
            if (loggedIn) {
                mainMenu();
            }
            break;
        case 3:
            printf("Goodbye!\n");
            return 0;
        default:
            printf("Invalid choice!\n");
        }
    }
}