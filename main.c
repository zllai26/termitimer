#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/select.h>
#include <stdbool.h>
#include <time.h>
#include <stdlib.h> // Required for rand() and srand()

#define BETA

const char *scramble[20]; // Changed to const char* to match function expectation
int scramble_size = 20;
int current_face;

float solves[12] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
float ao5, ao12;
char input[10];
int solve_index = 0;
int time_elapsed = 0; 

int last_face = -1;

void generateScramble(const char* moves[], int size) {
    for (int i = 0; i < size; i++) {
        int r;
        
        while (current_face == last_face){
            r = rand() % 12;
            current_face = r / 2;
        } 
        
        last_face = current_face;

        switch (r) {
            case 0:  moves[i] = "R";  break;
            case 1:  moves[i] = "R'"; break;
            case 2:  moves[i] = "U";  break;
            case 3:  moves[i] = "U'"; break;
            case 4:  moves[i] = "L";  break;
            case 5:  moves[i] = "L'"; break;
            case 6:  moves[i] = "D";  break;
            case 7:  moves[i] = "D'"; break;
            case 8:  moves[i] = "F";  break;
            case 9:  moves[i] = "F'"; break;
            case 10: moves[i] = "B";  break;
            case 11: moves[i] = "B'"; break;
        }
    }
}

void ao5func(){
    ao5 = (solves[0] + solves[1] + solves[2] + solves[3] + solves[4]) / 5.0;
    printf("Ao5: %.2f seconds\n", ao5);
}

void ao12func(){
    float sum = 0;
    for(int i = 0; i < 12; i++) {
        sum += solves[i];
    }
    ao12 = sum / 12.0;
    printf("Ao12: %.2f seconds\n", ao12);
}

void timer(){
    printf("\nTimer started. Press Enter again to stop.\n");
    time_elapsed = 0;
    
    while (true) {
        sleep(1);
        time_elapsed++;                        
        
        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(STDIN_FILENO, &readfds);
        
        struct timeval tv;
        tv.tv_sec = 0; 
        tv.tv_usec = 0; 
        
        int stopactivity = select(STDIN_FILENO + 1, &readfds, NULL, NULL, &tv);
        
        if (stopactivity > 0){
            fgets(input, sizeof(input), stdin); 
            
            solves[solve_index] = (float)time_elapsed; 
            printf("Solve time: %.2f seconds\n", solves[solve_index]);
            
            if (solve_index == 4){
                ao5func();
            }
            else if (solve_index == 11){
                ao12func();
            }
            
            solve_index++;
            break;
        } 
        else {
            printf("Current time: %ds\r", time_elapsed);
            fflush(stdout);
        }
    }
}

int main(int argc, char *argv[]) {
    #ifdef BETA
    printf("TermiTimer by zllai26 (Beta Version)\n");
    #endif

	printf("\n\n\n");

    srand(time(NULL)); 

    while (solve_index < 12) {
        
        generateScramble(scramble, scramble_size);
        printf("Scramble: ");
        for (int i = 0; i < scramble_size; i++) {
            printf("%s ", scramble[i]);
        }
        printf("\n");
        
        printf("Press Enter to start inspection (or type 'exit' to quit): ");
        
        if (fgets(input, sizeof(input), stdin) != NULL) {
            input[strcspn(input, "\n")] = 0;

            if (strcmp(input, "exit") == 0) {
                break; 
            }

            printf("Inspection started! Press Enter again to stop inspection and start solve.\n");
            
            int penalty = 0;

            for (int time_left = 15; time_left >= -2; time_left--) {
                if (time_left > 0) {
                    printf("Inspection: %2d seconds remaining\r", time_left);
                    fflush(stdout);
                } 
                else if (time_left == 0) {
                    printf("Inspection: 0 seconds (+2 coming up)\r");
                    fflush(stdout);
                } 
                else if (time_left == -1) {
                    printf("\n[+2 Penalty] Time exceeded 15 seconds!\n");
                    penalty = 2;
                } 
                else if (time_left == -2) {
                    printf("\n[DNF] Time exceeded 17 seconds!\n");
                    penalty = 3;
                    solves[solve_index] = 0;
                    solve_index++;
                    break;
                }

                fd_set readfds;
                FD_ZERO(&readfds);
                FD_SET(STDIN_FILENO, &readfds);

                struct timeval tv;
                tv.tv_sec = 1; 
                tv.tv_usec = 0;

                int activity = select(STDIN_FILENO + 1, &readfds, NULL, NULL, &tv);

                if (activity > 0) {
                    fgets(input, sizeof(input), stdin);
                    
                    if (penalty == 2) {
                        printf("Timer started with a +2 penalty.\n");
                    } 
                    else {
                        printf("\nTimer started successfully!\n");
                    }
                    
                    timer(); 
                    break;                  
                }
            }
        }
    }

    if(solves[12] != 0){
    	printf("All 12 solves completed.\n");
    }

    else{
    	printf("Exiting...");
    }
    
    return 0;
}
