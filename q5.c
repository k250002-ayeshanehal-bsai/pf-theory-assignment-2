#include <stdio.h>
#include <string.h>

// Function to toggle the 2nd and 5th bit of a character
char togglebits2and5(char character) {
    character = character ^ (1 << 1); // toggle 2nd bit
    character = character ^ (1 << 4); // toggle 5th bit
    return character;
}

// Function for encoding message
void encodeMessage(char message[]) {
    int length = strlen(message);
    char reversedstring[200];

    // Reverse the string
    for (int i = 0; i < length; i++) {
        reversedstring[i] = message[length - i - 1];
    }
    reversedstring[length] = '\0';

    // Toggling the 2nd and 5th bits of the reversed string
    for (int i = 0; i < length; i++) {
        reversedstring[i] = togglebits2and5(reversedstring[i]);
    }

    printf("Encoded message of yours is: %s\n", reversedstring);
}

// Function for decoding message
void decodeMessage(char message[]) {
    int length = strlen(message);
    char toggledmessage[200];

    // Untoggling the bits (same function reverses the toggle)
    for (int i = 0; i < length; i++) {
        toggledmessage[i] = togglebits2and5(message[i]);
    }
    toggledmessage[length] = '\0';

    char decodedmessage[200];

    // Reversing the string again
    for (int i = 0; i < length; i++) {
        decodedmessage[i] = toggledmessage[length - i - 1];
    }
    decodedmessage[length] = '\0';

    printf("Decoded message is: %s\n", decodedmessage);
}

int main() {
    char message[200];
    int userchoice;

    printf("----TCS MESSAGE ENCODING/DECODING SYSTEM----\n");

    while (1) {
        printf("\nHere are your choice of options:\n");
        printf("Enter 1 to encode message:\n");
        printf("Enter 2 to decode message:\n");
        printf("Enter 3 to exit the system:\n");

        printf("Enter your choice: ");
        scanf("%d", &userchoice);
        getchar(); // consume newline left by scanf

        switch (userchoice) {
            case 1:
                printf("\nEnter message to encode it: ");
                fgets(message, sizeof(message), stdin);
                message[strcspn(message, "\n")] = '\0'; // Remove newline
                encodeMessage(message);
                break;

            case 2:
                printf("\nEnter message to decode it: ");
                fgets(message, sizeof(message), stdin);
                message[strcspn(message, "\n")] = '\0'; // Remove newline
                decodeMessage(message);
                break;

            case 3:
                printf("Exiting the system...\n");
                return 0;

            default:
                printf("Incorrect option entered. Try again!\n");
        }
    }

    return 0;
}
