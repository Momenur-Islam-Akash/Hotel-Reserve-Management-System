#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int userId;
    char username[50];
    char password[50];
    char role[10];
} User;

typedef struct {
    int roomId;
    char type[50];
    double nightlyRate;
    int isAvailable;
} Room;

typedef struct {
    int guestId;
    int userId;
    char name[100];
    char phone[20];
    char email[100];
} Guest;

typedef struct {
    int bookingId;
    int userId;
    int roomId;
    char guestName[100];
    char checkInDate[20];
    char checkOutDate[20];
    int isActive;
} Booking;

const char* USER_FILE = "users.bin";
const char* ROOM_FILE = "rooms.bin";
const char* GUEST_FILE = "guests.bin";
const char* BOOKING_FILE = "bookings.bin";

User loggedInUser;

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pressEnterToContinue() {
    printf("\nPress Enter to continue...");
    while (getchar() != '\n');
    getchar();
}

int generateUniqueId() {
    time_t t;
    srand((unsigned) time(&t));
    return rand() % 100000;
}

void registerUser(const char* role) {
    clearScreen();
    printf("========================================\n");
    printf("          %s Registration\n", strcmp(role, "admin") == 0 ? "Admin" : "Guest");
    printf("========================================\n\n");

    User newUser;
    FILE *file;

    strcpy(newUser.role, role);
    newUser.userId = generateUniqueId();

    printf("Enter Username: ");
    scanf("%s", newUser.username);

    file = fopen(USER_FILE, "rb");
    if (file != NULL) {
        User tempUser;
        while (fread(&tempUser, sizeof(User), 1, file)) {
            if (strcmp(tempUser.username, newUser.username) == 0) {
                printf("\nError: Username already exists. Please try another one.\n");
                fclose(file);
                pressEnterToContinue();
                return;
            }
        }
        fclose(file);
    }

    printf("Enter Password: ");
    scanf("%s", newUser.password);

    file = fopen(USER_FILE, "ab");
    if (file == NULL) {
        printf("Error: Could not open users file for writing.\n");
        pressEnterToContinue();
        return;
    }

    fwrite(&newUser, sizeof(User), 1, file);
    fclose(file);

    if (strcmp(role, "guest") == 0) {
        Guest newGuest;
        newGuest.guestId = generateUniqueId();
        newGuest.userId = newUser.userId;
        printf("Enter Your Full Name: ");
        scanf(" %[^\n]", newGuest.name);
        printf("Enter Your Phone Number: ");
        scanf("%s", newGuest.phone);
        printf("Enter Your Email Address: ");
        scanf("%s", newGuest.email);

        FILE *guestFile = fopen(GUEST_FILE, "ab");
        if (guestFile == NULL) {
            printf("Error: Could not open guests file for writing.\n");
        } else {
            fwrite(&newGuest, sizeof(Guest), 1, guestFile);
            fclose(guestFile);
        }
    }

    printf("\nRegistration successful! Your User ID is %d.\n", newUser.userId);
    pressEnterToContinue();
}

void loginUser() {
    clearScreen();
    printf("========================================\n");
    printf("                  Login\n");
    printf("========================================\n\n");

    char username[50];
    char password[50];
    int loginSuccess = 0;

    printf("Enter Username: ");
    scanf("%s", username);
    printf("Enter Password: ");
    scanf("%s", password);

    FILE *file = fopen(USER_FILE, "rb");
    if (file == NULL) {
        printf("Error: No user accounts found. Please register first.\n");
        pressEnterToContinue();
        return;
    }

    User tempUser;
    while (fread(&tempUser, sizeof(User), 1, file)) {
        if (strcmp(tempUser.username, username) == 0 && strcmp(tempUser.password, password) == 0) {
            loggedInUser = tempUser;
            loginSuccess = 1;
            break;
        }
    }
    fclose(file);

    if (loginSuccess) {
        printf("\nLogin successful! Welcome, %s.\n", loggedInUser.username);
        pressEnterToContinue();
    } else {
        printf("\nError: Invalid username or password.\n");
        strcpy(loggedInUser.role, "none");
        pressEnterToContinue();
    }
}

void addRoom() {
    clearScreen();
    printf("========================================\n");
    printf("               Add New Room\n");
    printf("========================================\n\n");

    Room newRoom;
    newRoom.roomId = generateUniqueId();
    newRoom.isAvailable = 1;

    printf("Enter Room Type (e.g., Single, Double, Suite): ");
    scanf(" %[^\n]", newRoom.type);
    printf("Enter Nightly Rate: $");
    scanf("%lf", &newRoom.nightlyRate);

    FILE *file = fopen(ROOM_FILE, "ab");
    if (file == NULL) {
        printf("Error: Could not open rooms file.\n");
        pressEnterToContinue();
        return;
    }

    fwrite(&newRoom, sizeof(Room), 1, file);
    fclose(file);

    printf("\nRoom added successfully! Room ID is %d.\n", newRoom.roomId);
    pressEnterToContinue();
}

void viewAllRooms() {
    clearScreen();
    printf("======================================================================\n");
    printf("                         List of All Rooms\n");
    printf("======================================================================\n");
    printf("%-10s | %-20s | %-15s | %-15s\n", "Room ID", "Type", "Nightly Rate", "Status");
    printf("----------------------------------------------------------------------\n");

    FILE *file = fopen(ROOM_FILE, "rb");
    if (file == NULL) {
        printf("No rooms found. Please add rooms first.\n");
    } else {
        Room tempRoom;
        int count = 0;
        while (fread(&tempRoom, sizeof(Room), 1, file)) {
            printf("%-10d | %-20s | $%-14.2f | %-15s\n",
                   tempRoom.roomId,
                   tempRoom.type,
                   tempRoom.nightlyRate,
                   tempRoom.isAvailable ? "Available" : "Occupied");
            count++;
        }
        fclose(file);
        if (count == 0) {
            printf("No rooms found in the system.\n");
        }
    }
    printf("======================================================================\n");
    pressEnterToContinue();
}

void updateRoomDetails() {
    clearScreen();
    printf("========================================\n");
    printf("            Update Room Details\n");
    printf("========================================\n\n");

    int roomId;
    int found = 0;
    printf("Enter the Room ID to update: ");
    scanf("%d", &roomId);

    FILE *file = fopen(ROOM_FILE, "rb+");
    if (file == NULL) {
        printf("Error: Could not open rooms file.\n");
        pressEnterToContinue();
        return;
    }

    Room tempRoom;
    while (fread(&tempRoom, sizeof(Room), 1, file)) {
        if (tempRoom.roomId == roomId) {
            found = 1;
            printf("\nRoom Found. Current Details:\n");
            printf("Type: %s, Rate: $%.2f\n\n", tempRoom.type, tempRoom.nightlyRate);

            printf("Enter new Room Type (or press Enter to keep '%s'): ", tempRoom.type);
            char newType[50];
            scanf(" %[^\n]", newType);
            if (strlen(newType) > 1) {
                strcpy(tempRoom.type, newType);
            }

            printf("Enter new Nightly Rate (or 0 to keep '$%.2f'): $", tempRoom.nightlyRate);
            double newRate;
            scanf("%lf", &newRate);
            if (newRate > 0) {
                tempRoom.nightlyRate = newRate;
            }

            fseek(file, -(long)sizeof(Room), SEEK_CUR);
            fwrite(&tempRoom, sizeof(Room), 1, file);
            printf("\nRoom details updated successfully.\n");
            break;
        }
    }

    if (!found) {
        printf("\nError: Room with ID %d not found.\n", roomId);
    }

    fclose(file);
    pressEnterToContinue();
}

void applyDynamicPricing() {
    clearScreen();
    printf("========================================\n");
    printf("           Apply Dynamic Pricing\n");
    printf("========================================\n\n");

    char roomType[50];
    double percentageChange;
    int recordsUpdated = 0;

    printf("Enter Room Type to apply pricing change (e.g., Suite): ");
    scanf(" %[^\n]", roomType);
    printf("Enter percentage change (e.g., 10 for 10%% increase, -5 for 5%% decrease): ");
    scanf("%lf", &percentageChange);

    FILE *file = fopen(ROOM_FILE, "rb+");
    if (file == NULL) {
        printf("Error: Could not open rooms file.\n");
        pressEnterToContinue();
        return;
    }

    Room tempRoom;
    while (fread(&tempRoom, sizeof(Room), 1, file)) {
        if (strcasecmp(tempRoom.type, roomType) == 0) {
            tempRoom.nightlyRate *= (1 + (percentageChange / 100.0));
            fseek(file, -(long)sizeof(Room), SEEK_CUR);
            fwrite(&tempRoom, sizeof(Room), 1, file);
            recordsUpdated++;
        }
    }
    fclose(file);

    if (recordsUpdated > 0) {
        printf("\nSuccessfully updated the price for %d rooms of type '%s'.\n", recordsUpdated, roomType);
    } else {
        printf("\nNo rooms of type '%s' found.\n", roomType);
    }
    pressEnterToContinue();
}

void monitorOccupancy() {
    clearScreen();
    printf("========================================\n");
    printf("           Hotel Occupancy Report\n");
    printf("========================================\n\n");

    int totalRooms = 0;
    int occupiedRooms = 0;

    FILE *file = fopen(ROOM_FILE, "rb");
    if (file == NULL) {
        printf("No room data found.\n");
    } else {
        Room tempRoom;
        while (fread(&tempRoom, sizeof(Room), 1, file)) {
            totalRooms++;
            if (!tempRoom.isAvailable) {
                occupiedRooms++;
            }
        }
        fclose(file);
    }

    if (totalRooms > 0) {
        double occupancyRate = ((double)occupiedRooms / totalRooms) * 100.0;
        printf("Total Rooms: %d\n", totalRooms);
        printf("Occupied Rooms: %d\n", occupiedRooms);
        printf("Available Rooms: %d\n", totalRooms - occupiedRooms);
        printf("Occupancy Rate: %.2f%%\n", occupancyRate);
    } else {
        printf("There are no rooms in the system to calculate occupancy.\n");
    }

    printf("\n========================================\n");
    pressEnterToContinue();
}

void viewAllBookings() {
    clearScreen();
    printf("========================================================================================================\n");
    printf("                                           All Guest Bookings\n");
    printf("========================================================================================================\n");
    printf("%-12s | %-10s | %-10s | %-25s | %-15s | %-15s | %-10s\n", "Booking ID", "User ID", "Room ID", "Guest Name", "Check-in", "Check-out", "Status");
    printf("--------------------------------------------------------------------------------------------------------\n");

    FILE *file = fopen(BOOKING_FILE, "rb");
    if (file == NULL) {
        printf("No booking records found.\n");
    } else {
        Booking tempBooking;
        int count = 0;
        while (fread(&tempBooking, sizeof(Booking), 1, file)) {
            printf("%-12d | %-10d | %-10d | %-25s | %-15s | %-15s | %-10s\n",
                   tempBooking.bookingId,
                   tempBooking.userId,
                   tempBooking.roomId,
                   tempBooking.guestName,
                   tempBooking.checkInDate,
                   tempBooking.checkOutDate,
                   tempBooking.isActive ? "Active" : "Inactive");
            count++;
        }
        fclose(file);
        if (count == 0) {
            printf("No booking records found in the system.\n");
        }
    }
    printf("========================================================================================================\n");
    pressEnterToContinue();
}

void searchAvailableRooms() {
    clearScreen();
    printf("======================================================================\n");
    printf("                      Available Rooms for Booking\n");
    printf("======================================================================\n");
    printf("%-10s | %-20s | %-15s\n", "Room ID", "Type", "Nightly Rate");
    printf("----------------------------------------------------------------------\n");

    FILE *file = fopen(ROOM_FILE, "rb");
    if (file == NULL) {
        printf("No rooms available or system error.\n");
    } else {
        Room tempRoom;
        int count = 0;
        while (fread(&tempRoom, sizeof(Room), 1, file)) {
            if (tempRoom.isAvailable) {
                printf("%-10d | %-20s | $%-14.2f\n",
                       tempRoom.roomId,
                       tempRoom.type,
                       tempRoom.nightlyRate);
                count++;
            }
        }
        fclose(file);
        if (count == 0) {
            printf("Sorry, no rooms are currently available.\n");
        }
    }
    printf("======================================================================\n");
    pressEnterToContinue();
}

void placeBooking() {
    clearScreen();
    printf("========================================\n");
    printf("             Place a Booking\n");
    printf("========================================\n\n");

    int roomId;
    printf("Enter the Room ID you wish to book: ");
    scanf("%d", &roomId);

    FILE *roomFile = fopen(ROOM_FILE, "rb+");
    if (roomFile == NULL) {
        printf("Error opening rooms file.\n");
        pressEnterToContinue();
        return;
    }

    Room targetRoom;
    int roomFound = 0;
    while (fread(&targetRoom, sizeof(Room), 1, roomFile)) {
        if (targetRoom.roomId == roomId) {
            if (targetRoom.isAvailable) {
                roomFound = 1;
                targetRoom.isAvailable = 0;
                fseek(roomFile, -(long)sizeof(Room), SEEK_CUR);
                fwrite(&targetRoom, sizeof(Room), 1, roomFile);
            } else {
                printf("\nError: Room %d is already occupied.\n", roomId);
                fclose(roomFile);
                pressEnterToContinue();
                return;
            }
            break;
        }
    }
    fclose(roomFile);

    if (!roomFound) {
        printf("\nError: Room with ID %d not found.\n", roomId);
        pressEnterToContinue();
        return;
    }

    Booking newBooking;
    newBooking.bookingId = generateUniqueId();
    newBooking.userId = loggedInUser.userId;
    newBooking.roomId = roomId;
    newBooking.isActive = 1;

    FILE *guestFile = fopen(GUEST_FILE, "rb");
    if (guestFile != NULL) {
        Guest tempGuest;
        while (fread(&tempGuest, sizeof(Guest), 1, guestFile)) {
            if (tempGuest.userId == loggedInUser.userId) {
                strcpy(newBooking.guestName, tempGuest.name);
                break;
            }
        }
        fclose(guestFile);
    } else {
        strcpy(newBooking.guestName, "N/A");
    }

    printf("Enter Check-in Date (YYYY-MM-DD): ");
    scanf("%s", newBooking.checkInDate);
    printf("Enter Check-out Date (YYYY-MM-DD): ");
    scanf("%s", newBooking.checkOutDate);

    FILE *bookingFile = fopen(BOOKING_FILE, "ab");
    if (bookingFile == NULL) {
        printf("Error creating booking record.\n");
        roomFile = fopen(ROOM_FILE, "rb+");
        while (fread(&targetRoom, sizeof(Room), 1, roomFile)) {
            if (targetRoom.roomId == roomId) {
                targetRoom.isAvailable = 1;
                fseek(roomFile, -(long)sizeof(Room), SEEK_CUR);
                fwrite(&targetRoom, sizeof(Room), 1, roomFile);
                break;
            }
        }
        fclose(roomFile);
        pressEnterToContinue();
        return;
    }

    fwrite(&newBooking, sizeof(Booking), 1, bookingFile);
    fclose(bookingFile);

    printf("\nBooking successful! Your Booking ID is %d.\n", newBooking.bookingId);
    pressEnterToContinue();
}

void viewMyBookings() {
    clearScreen();
    printf("================================================================================================\n");
    printf("                                           My Bookings\n");
    printf("================================================================================================\n");
    printf("%-12s | %-10s | %-25s | %-15s | %-15s | %-10s\n", "Booking ID", "Room ID", "Guest Name", "Check-in", "Check-out", "Status");
    printf("------------------------------------------------------------------------------------------------\n");

    FILE *file = fopen(BOOKING_FILE, "rb");
    if (file == NULL) {
        printf("You have no booking records.\n");
    } else {
        Booking tempBooking;
        int count = 0;
        while (fread(&tempBooking, sizeof(Booking), 1, file)) {
            if (tempBooking.userId == loggedInUser.userId) {
                printf("%-12d | %-10d | %-25s | %-15s | %-15s | %-10s\n",
                       tempBooking.bookingId,
                       tempBooking.roomId,
                       tempBooking.guestName,
                       tempBooking.checkInDate,
                       tempBooking.checkOutDate,
                       tempBooking.isActive ? "Active" : "Inactive");
                count++;
            }
        }
        fclose(file);
        if (count == 0) {
            printf("You have no booking records.\n");
        }
    }
    printf("================================================================================================\n");
    pressEnterToContinue();
}

void cancelReservation() {
    clearScreen();
    printf("========================================\n");
    printf("           Cancel a Reservation\n");
    printf("========================================\n\n");

    int bookingId;
    printf("Enter the Booking ID to cancel: ");
    scanf("%d", &bookingId);

    FILE *bookingFile = fopen(BOOKING_FILE, "rb+");
    if (bookingFile == NULL) {
        printf("Error opening bookings file.\n");
        pressEnterToContinue();
        return;
    }

    Booking tempBooking;
    int bookingFound = 0;
    int associatedRoomId = -1;

    while (fread(&tempBooking, sizeof(Booking), 1, bookingFile)) {
        if (tempBooking.bookingId == bookingId && tempBooking.userId == loggedInUser.userId) {
            if (tempBooking.isActive) {
                bookingFound = 1;
                associatedRoomId = tempBooking.roomId;
                tempBooking.isActive = 0;

                fseek(bookingFile, -(long)sizeof(Booking), SEEK_CUR);
                fwrite(&tempBooking, sizeof(Booking), 1, bookingFile);

                printf("\nBooking %d has been successfully cancelled.\n", bookingId);
            } else {
                printf("\nThis booking is already inactive.\n");
                bookingFound = 1;
            }
            break;
        }
    }
    fclose(bookingFile);

    if (!bookingFound) {
        printf("\nError: Booking ID %d not found or does not belong to you.\n", bookingId);
        pressEnterToContinue();
        return;
    }

    if (associatedRoomId != -1) {
        FILE *roomFile = fopen(ROOM_FILE, "rb+");
        if (roomFile != NULL) {
            Room tempRoom;
            while (fread(&tempRoom, sizeof(Room), 1, roomFile)) {
                if (tempRoom.roomId == associatedRoomId) {
                    tempRoom.isAvailable = 1;
                    fseek(roomFile, -(long)sizeof(Room), SEEK_CUR);
                    fwrite(&tempRoom, sizeof(Room), 1, roomFile);
                    printf("Room %d is now available again.\n", associatedRoomId);
                    break;
                }
            }
            fclose(roomFile);
        }
    }
    pressEnterToContinue();
}

void generateInvoice() {
    clearScreen();
    printf("========================================\n");
    printf("          Checkout & Invoice\n");
    printf("========================================\n\n");

    int bookingId;
    printf("Enter the Booking ID for checkout: ");
    scanf("%d", &bookingId);

    FILE *bookingFile = fopen(BOOKING_FILE, "rb+");
    if (bookingFile == NULL) {
        printf("Error opening bookings file.\n");
        pressEnterToContinue();
        return;
    }

    Booking booking;
    Room room;
    Guest guest;
    int bookingFound = 0, roomFound = 0, guestFound = 0;
    int stayDuration;

    while (fread(&booking, sizeof(Booking), 1, bookingFile)) {
        if (booking.bookingId == bookingId && (strcmp(loggedInUser.role, "admin") == 0 || booking.userId == loggedInUser.userId)) {
            if (!booking.isActive) {
                printf("\nThis booking is already inactive/checked-out.\n");
                fclose(bookingFile);
                pressEnterToContinue();
                return;
            }
            bookingFound = 1;

            booking.isActive = 0;
            fseek(bookingFile, -(long)sizeof(Booking), SEEK_CUR);
            fwrite(&booking, sizeof(Booking), 1, bookingFile);
            break;
        }
    }
    fclose(bookingFile);

    if (!bookingFound) {
        printf("\nError: Booking ID %d not found or you don't have permission to check it out.\n", bookingId);
        pressEnterToContinue();
        return;
    }

    FILE *roomFile = fopen(ROOM_FILE, "rb+");
    if (roomFile != NULL) {
        while (fread(&room, sizeof(Room), 1, roomFile)) {
            if (room.roomId == booking.roomId) {
                roomFound = 1;
                room.isAvailable = 1;
                fseek(roomFile, -(long)sizeof(Room), SEEK_CUR);
                fwrite(&room, sizeof(Room), 1, roomFile);
                break;
            }
        }
        fclose(roomFile);
    }

    FILE *guestFile = fopen(GUEST_FILE, "rb");
    if (guestFile != NULL) {
        while (fread(&guest, sizeof(Guest), 1, guestFile)) {
            if (guest.userId == booking.userId) {
                guestFound = 1;
                break;
            }
        }
        fclose(guestFile);
    }

    printf("Enter number of nights stayed: ");
    scanf("%d", &stayDuration);

    double roomCharges = 0;
    if (roomFound) {
        roomCharges = stayDuration * room.nightlyRate;
    }
    double taxes = roomCharges * 0.12;
    double totalAmount = roomCharges + taxes;

    clearScreen();
    printf("============================================================\n");
    printf("                       INVOICE\n");
    printf("============================================================\n");
    printf("Invoice Date: %s %s\n", __DATE__, __TIME__);

    printf("Booking ID:   %d\n", booking.bookingId);
    printf("------------------------------------------------------------\n");
    if (guestFound) {
        printf("Guest Name:   %s\n", guest.name);
        printf("Guest Phone:  %s\n", guest.phone);
    } else {
        printf("Guest Name:   %s\n", booking.guestName);
    }
    printf("------------------------------------------------------------\n");
    if (roomFound) {
        printf("Room Type:    %s\n", room.type);
        printf("Nightly Rate: $%.2f\n", room.nightlyRate);
    }
    printf("Stay Duration: %d nights\n", stayDuration);
    printf("Check-in:     %s\n", booking.checkInDate);
    printf("Check-out:    %s\n", booking.checkOutDate);
    printf("------------------------------------------------------------\n");
    printf("Room Charges:                    $ %8.2f\n", roomCharges);
    printf("Taxes & Fees (12%%):              $ %8.2f\n", taxes);
    printf("============================================================\n");
    printf("TOTAL AMOUNT DUE:                $ %8.2f\n", totalAmount);
    printf("============================================================\n");
    printf("Thank you for staying with us!\n\n");

    pressEnterToContinue();
}

void adminMenu() {
    int choice;
    do {
        clearScreen();
        printf("========================================\n");
        printf("              Admin Menu\n");
        printf("========================================\n");
        printf("Logged in as: %s\n\n", loggedInUser.username);
        printf("Room Management\n");
        printf("  1. Add New Room\n");
        printf("  2. View All Rooms\n");
        printf("  3. Update Room Details\n");
        printf("  4. Apply Dynamic Pricing\n\n");
        printf("Booking & Guest Management\n");
        printf("  5. View All Bookings\n");
        printf("  6. Monitor Hotel Occupancy\n");
        printf("  7. Checkout Guest & Generate Invoice\n\n");
        printf("  0. Logout\n");
        printf("========================================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 0: printf("\nLogging out...\n"); break;
            case 1: addRoom(); break;
            case 2: viewAllRooms(); break;
            case 3: updateRoomDetails(); break;
            case 4: applyDynamicPricing(); break;
            case 5: viewAllBookings(); break;
            case 6: monitorOccupancy(); break;
            case 7: generateInvoice(); break;
            default: printf("\nInvalid choice. Please try again.\n"); pressEnterToContinue(); break;
        }
    } while (choice != 0);
}

void guestMenu() {
    int choice;
    do {
        clearScreen();
        printf("========================================\n");
        printf("               Guest Menu\n");
        printf("========================================\n");
        printf("Logged in as: %s\n\n", loggedInUser.username);
        printf("  1. Search for Available Rooms\n");
        printf("  2. Place a Booking\n");
        printf("  3. View My Bookings\n");
        printf("  4. Cancel a Reservation\n");
        printf("  5. Checkout & Get Invoice\n\n");
        printf("  0. Logout\n");
        printf("========================================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: searchAvailableRooms(); break;
            case 2: placeBooking(); break;
            case 3: viewMyBookings(); break;
            case 4: cancelReservation(); break;
            case 5: generateInvoice(); break;
            case 0: printf("\nLogging out...\n"); break;
            default: printf("\nInvalid choice. Please try again.\n"); pressEnterToContinue(); break;
        }
    } while (choice != 0);
}

int main() {
    int choice;
    strcpy(loggedInUser.role, "none");

    do {
        clearScreen();
        printf("==================================================\n");
        printf("     Welcome to the Hotel Reservation Management System\n");
        printf("==================================================\n\n");
        printf("  1. Login\n");
        printf("  2. Register as a Guest\n");
        printf("  3. Register as an Admin (Protected)\n\n");
        printf("  0. Exit\n");
        printf("==================================================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                loginUser();
                if (strcmp(loggedInUser.role, "admin") == 0) {
                    adminMenu();
                } else if (strcmp(loggedInUser.role, "guest") == 0) {
                    guestMenu();
                }
                strcpy(loggedInUser.role, "none");
                break;
            case 2:
                registerUser("guest");
                break;
            case 3: {
                char adminCode[20];
                printf("Enter the secret admin registration code: ");
                scanf("%s", adminCode);
                if (strcmp(adminCode, "ADMIN123") == 0) {
                    registerUser("admin");
                } else {
                    printf("\nIncorrect admin code. Access denied.\n");
                    pressEnterToContinue();
                }
                break;
            }
            case 0:
                printf("\nThank you for using the system. Goodbye!\n");
                break;
            default:
                printf("\nInvalid choice. Please try again.\n");
                pressEnterToContinue();
                break;
        }
    } while (choice != 0);

    return 0;
}
