#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Helper to clear input buffer
void flush_input() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Safe input reader
void get_input(char *buffer, int size) {
    if (fgets(buffer, size, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len-1] == '\n') {
            buffer[len-1] = '\0';
        } else {
            flush_input();
        }
    }
}

void print_banner() {
    printf("==========================================\n");
    printf("      GHIDRA REVERSE ENGINEERING LAB      \n");
    printf("==========================================\n");
    printf("Welcome to the Gauntlet. Solve each level \n");
    printf("to proceed to the next. Good luck!\n");
    printf("==========================================\n\n");
}

// LEVEL 1: STRINGS
// Concept: String is visible in 'Defined Strings'
int level_1() {
    char input[64];
    const char *secret = "lab_start"; 
    
    printf("[LEVEL 1] Access Code Required.\n");
    printf("Hint: The password is hiding in plain sight (strings).\n");
    printf("Enter Code: ");
    
    get_input(input, sizeof(input));
    
    if (strcmp(input, secret) == 0) {
        printf(">> Access Granted! Welcome to Level 2.\n\n");
        return 1;
    } else {
        printf(">> Access Denied.\n");
        return 0;
    }
}

// LEVEL 2: DECOMPILATION (STRCMP)
// Concept: String is hardcoded in the function logic
int level_2() {
    char input[64];
    
    printf("[LEVEL 2] Authentication Required.\n");
    printf("Hint: Someone hardcoded the password in the check function.\n");
    printf("Enter Password: ");
    
    get_input(input, sizeof(input));
    
    // "R3v3rs3_Eng1n33r1ng_Is_Fun"
    if (strcmp(input, "R3v3rs3_Is_Fun") == 0) {
        printf(">> Correct! You are getting the hang of this.\n\n");
        return 1;
    } else {
        printf(">> Incorrect password.\n");
        return 0;
    }
}

// LEVEL 3: DATA REPRESENTATION
// Concept: Code checks 0x1337, user must input 4919
int level_3() {
    char input[64];
    int val;
    
    printf("[LEVEL 3] PIN Code Verification.\n");
    printf("Hint: Use Ghidra to convert the hex constant to decimal.\n");
    printf("Enter PIN: ");
    
    get_input(input, sizeof(input));
    val = atoi(input);
    
    // 0x1337 is 4919
    if (val == 0x1337) {
        printf(">> PIN Accepted. Improving security clearance...\n\n");
        return 1;
    } else {
        printf(">> Invalid PIN.\n");
        return 0;
    }
}

// LEVEL 4: SWITCH CASE / JUMP TABLES
// Concept: Identifying the correct path in a switch statement
int level_4() {
    char input[64];
    int choice;
    
    printf("[LEVEL 4] The Control Room.\n");
    printf("You see 5 levers labeled 1-5.\n");
    printf("Only one opens the blast door. The others trigger the alarm.\n");
    printf("Choose carefully: ");
    
    get_input(input, sizeof(input));
    choice = atoi(input);
    
    switch(choice) {
        case 1:
            printf(">> Lever 1 triggers the sprinklers. Soaked and failed.\n");
            return 0;
        case 2:
            printf(">> Lever 2 locks the room. You are trapped.\n");
            return 0;
        case 3:
            printf(">> Click. The blast door opens... but gets stuck halfway.\n");
            printf(">> It seems this lever is rusted shut. Try another path.\n");
            return 0;
        case 4:
            printf(">> Lever 4 releases the hounds. Run!\n");
            return 0;
        case 5:
            printf(">> Lever 5 does nothing. Literally nothing.\n");
            return 0;
        case 31337:
             printf(">> CLUNK. A hidden mechanism engages.\n");
             printf(">> The wall slides open revealing the true path. Outstanding!\n\n");
             return 1;
        default:
            printf(">> That wasn't an option. The system resets.\n");
            if (choice > 5 && choice != 31337) {
                 printf(">> SYSTEM ERROR: Input Out of Bounds. Access Denied.\n");
            }
            return 0;
    }
}

// LEVEL 5: PATCHING / LOGIC BYPASS
// Concept: Function always returns 0. User must patch return or jump.
int check_license() {
    // This function is "broken" or hardcoded to fail
    return 0;
}

int level_5() {
    printf("[LEVEL 5] FINAL CHECK: License Key Verification.\n");
    printf("Hint: The checking function seems to be broken and always returns false.\n");
    printf("      You might need to 'fix' the binary (Patch Instruction) or\n");
    printf("      force the Jump in a debugger.\n");
    printf("Checking license...\n");
    
    sleep(1); // Suspense
    
    if (check_license()) {
        printf(">> License Validated! ACCESS GRANTED.\n\n");
        return 1;
    } else {
        printf(">> License Check Failed. Access Denied.\n");
        return 0;
    }
}

void final_reward() {
    // Encrypted Flag: FLAG{Ghidra_Ninja_Level_9000} XOR 0x55
    unsigned char flag_enc[] = {
        0x13, 0x19, 0x14, 0x12, 0x2e, 0x12, 0x3d, 0x3c, 0x31, 
        0x27, 0x34, 0xa, 0x1b, 0x3c, 0x3b, 0x3f, 0x34, 0xa, 
        0x19, 0x30, 0x23, 0x30, 0x39, 0xa, 0x6c, 0x65, 0x65, 
        0x65, 0x28
    };
    int len = sizeof(flag_enc);
    char flag[64];
    
    printf("==========================================\n");
    printf("CONGRATULATIONS! You have beaten the Gauntlet.\n");
    printf("Here is your flag:\n");
    
    for(int i=0; i<len; i++) {
        flag[i] = flag_enc[i] ^ 0x55;
        printf("%c", flag[i]);
    }
    printf("\n");
    printf("==========================================\n");
}

int main() {
    print_banner();
    
    if (!level_1()) return 1;
    if (!level_2()) return 1;
    if (!level_3()) return 1;
    if (!level_4()) return 1;
    if (!level_5()) return 1;
    
    final_reward();
    
    return 0;
}
