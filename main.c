#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Use appropriate header for Sleep/sleep based on OS
#ifdef _WIN32
    #include <windows.h>
    #define CLEAR "cls"
    #define SLEEP(ms) Sleep(ms)
#else
    #include <unistd.h>
    #define CLEAR "clear"
    #define SLEEP(ms) usleep(ms * 1000)
#endif

// --- ANSI COLOR CODES ---
#define RESET "\033[0m"
#define RED   "\033[1;31m"
#define GREEN "\033[1;32m"
#define YELLOW "\033[1;33m"
#define BLUE  "\033[1;34m"
#define MAGENTA "\033[1;35m"
#define CYAN  "\033[1;36m"
#define WHITE "\033[1;37m"

// --- 1. DATA STRUCTURES --- [cite: 13, 14]
typedef struct {
    int bookingID;
    char customerName[50];
    char movieName[50];
    int seatNumber;
    float price;
} BookingData;

struct Node {
    BookingData data;
    struct Node* next;
};

// --- 2. FUNCTION PROTOTYPES --- [cite: 15]
struct Node* newNode(int id, char* name, char* movie, int seat, float price);
void insertFront(struct Node** head);
void insertRear(struct Node** head);
void insertNext(struct Node* head);
void search(struct Node* head);
void deleteNode(struct Node** head);
void modifySeat(struct Node* head);
void printTable(struct Node* head);
void displayMenu();
void loadingAnimation();

// --- 3. MAIN METHOD --- [cite: 30, 31]
int main() {
    struct Node* head = NULL;
    int choice;

    system(CLEAR);
    loadingAnimation();

    while (1) {
        displayMenu();
        if (scanf("%d", &choice) != 1) {
            printf("\n" RED "[!] Critical Error: Invalid Input. Numbers only." RESET "\n");
            while(getchar() != '\n');
            SLEEP(1000);
            continue;
        }

        switch (choice) {
            case 1: insertFront(&head); break;
            case 2: insertRear(&head); break;
            case 3: insertNext(head); break;
            case 4: search(head); break;
            case 5: deleteNode(&head); break;
            case 6: modifySeat(head); break;
            case 7: printTable(head); break;
            case 8:
                printf("\n" RED "SYSTEM SHUTDOWN... Goodbye!" RESET "\n");
                return 0;
            default:
                printf("\n" RED "[!] Invalid Choice. Please select 1-8." RESET "\n");
        }
        printf("\n" WHITE "Press Enter to return to menu..." RESET);
        getchar(); getchar();
        system(CLEAR);
    }
}

// --- 4. CORE LOGIC ---

struct Node* newNode(int id, char* name, char* movie, int seat, float price) {
    struct Node* temp = (struct Node*)malloc(sizeof(struct Node));
    temp->data.bookingID = id;
    strcpy(temp->data.customerName, name);
    strcpy(temp->data.movieName, movie);
    temp->data.seatNumber = seat;
    temp->data.price = price;
    temp->next = NULL;
    return temp;
}

struct Node* getInputs() {
    int id, seat;
    char name[50], movie[50];
    float price;
    printf("\n" BLUE "--- " WHITE "Enter Booking Details" BLUE " ---" RESET "\n");
    printf(MAGENTA "Booking ID   : " RESET); scanf("%d", &id);
    printf(MAGENTA "Customer Name: " RESET); scanf("%s", name);
    printf(MAGENTA "Movie Name   : " RESET); scanf("%s", movie);
    printf(MAGENTA "Seat Number  : " RESET); scanf("%d", &seat);
    printf(MAGENTA "Ticket Price : " RESET); scanf("%f", &price);
    return newNode(id, name, movie, seat, price);
}

void insertFront(struct Node** head) {
    struct Node* temp = getInputs();
    temp->next = *head;
    *head = temp;
    printf(GREEN "\n[+] Data successfully linked to the FRONT." RESET "\n");
}

void insertRear(struct Node** head) {
    struct Node* temp = getInputs();
    if (*head == NULL) { *head = temp; return; }
    struct Node* last = *head;
    while (last->next != NULL) last = last->next;
    last->next = temp;
    printf(GREEN "\n[+] Data successfully linked to the REAR." RESET "\n");
}

void insertNext(struct Node* head) {
    int target;
    printf(CYAN "Insert AFTER which Booking ID?: " RESET);
    scanf("%d", &target);
    struct Node* curr = head;
    while (curr != NULL && curr->data.bookingID != target) curr = curr->next;
    if (curr != NULL) {
        struct Node* temp = getInputs();
        temp->next = curr->next;
        curr->next = temp;
        printf(GREEN "\n[+] Node inserted after ID %d." RESET "\n", target);
    } else {
        printf(RED "\n[-] ERROR: ID %d not found in the list." RESET "\n", target);
    }
}

void search(struct Node* head) {
    int id;
    printf(CYAN "Enter ID to search: " RESET);
    scanf("%d", &id);
    struct Node* curr = head;
    while (curr != NULL) {
        if (curr->data.bookingID == id) {
            printf("\n" GREEN "===================================" RESET);
            printf("\n" GREEN "[ RECORD FOUND ]" RESET);
            printf("\n" WHITE "ID: %-5d | Name: %-10s" RESET, curr->data.bookingID, curr->data.customerName);
            printf("\n" WHITE "Movie: %-10s | Seat: %d" RESET, curr->data.movieName, curr->data.seatNumber);
            printf("\n" GREEN "===================================" RESET "\n");
            return;
        }
        curr = curr->next;
    }
    printf(RED "\n[-] SEARCH FAILED: Record does not exist." RESET "\n");
}

void deleteNode(struct Node** head) {
    int id;
    printf(RED "Enter ID to Cancel Booking: " RESET);
    scanf("%d", &id);
    struct Node *temp = *head, *prev = NULL;
    if (temp != NULL && temp->data.bookingID == id) {
        *head = temp->next; free(temp);
        printf(GREEN "\n[!] Node unlinked and memory freed." RESET "\n");
        return;
    }
    while (temp != NULL && temp->data.bookingID != id) {
        prev = temp; temp = temp->next;
    }
    if (temp == NULL) {
        printf(RED "\n[-] FAILED: ID not found." RESET "\n");
        return;
    }
    prev->next = temp->next; free(temp);
    printf(GREEN "\n[!] Node unlinked and memory freed." RESET "\n");
}

void modifySeat(struct Node* head) {
    int id, newSeat;
    printf(YELLOW "Enter ID to modify seat assignments: " RESET);
    scanf("%d", &id);
    struct Node* curr = head;
    while (curr != NULL) {
        if (curr->data.bookingID == id) {
            printf(WHITE "Current Seat: " RESET "%d\n", curr->data.seatNumber);
            printf(YELLOW "Enter New Seat Number: " RESET);
            scanf("%d", &newSeat);
            curr->data.seatNumber = newSeat;
            printf(GREEN "\n[!] Update Successful: %s moved to seat %d." RESET "\n", curr->data.customerName, newSeat);
            return;
        }
        curr = curr->next;
    }
    printf(RED "\n[-] UPDATE FAILED: ID not found." RESET "\n");
}

// --- 5. INTERFACE DESIGN ---

void displayMenu() {
    printf(CYAN "===================================================\n");
    printf("   C I N E M A   B O O K I N G   S Y S T E M       \n");
    printf("===================================================\033[0m\n");
    printf(WHITE " [1] New Booking (Front)   " RESET "[5] Cancel Booking      \n");
    printf(WHITE " [2] New Booking (Rear)    " YELLOW "[6] Modify Seat (Spec)  \n" RESET);
    printf(WHITE " [3] Insert Next           " RESET "[7] View All Records    \n");
    printf(WHITE " [4] Search Booking        " RED "[8] Exit System         \n" RESET);
    printf(CYAN "===================================================\033[0m\n");
    printf(WHITE "Select Option: " RESET);
}

void printTable(struct Node* head) {
    if (head == NULL) {
        printf("\n" RED "[!] DATABASE EMPTY: No records to display." RESET "\n");
        return;
    }
    printf("\n" BLUE "+------+-----------------+-----------------+-------+----------+\n");
    printf("| " CYAN "ID" BLUE "   | " CYAN "CUSTOMER NAME" BLUE "   | " CYAN "MOVIE" BLUE "           | " CYAN "SEAT" BLUE "  | " CYAN "PRICE" BLUE "    |\n");
    printf("+------+-----------------+-----------------+-------+----------+\033[0m\n");
    while (head != NULL) {
        printf(BLUE "|" RESET " %-4d " BLUE "|" RESET " %-15s " BLUE "|" RESET " %-15s " BLUE "|" RESET " %-5d " BLUE "|" RESET " %-8.2f " BLUE "|\n" RESET,
               head->data.bookingID, head->data.customerName,
               head->data.movieName, head->data.seatNumber, head->data.price);
        head = head->next;
    }
    printf(BLUE "+------+-----------------+-----------------+-------+----------+\n" RESET);
}

void loadingAnimation() {
    char art[] = "Initializing System";
    printf(GREEN);
    for(int i = 0; i < 3; i++) {
        system(CLEAR);
        printf("%s", art);
        for(int j = 0; j <= i; j++) printf(".");
        fflush(stdout);
        SLEEP(500);
    }
    printf("\nSystem Ready!\n" RESET);
    SLEEP(800);
}

