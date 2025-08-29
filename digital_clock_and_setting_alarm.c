#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <windows.h>  
#include <conio.h>     

int alarm_set = 0;
int alarm_hour = 0, alarm_minute = 0, alarm_second = 0;

void clear_screen() {
    system("cls");
}

void set_alarm() {
    printf("Set Alarm Time (HH MM SS): ");
    scanf("%d %d %d", &alarm_hour, &alarm_minute, &alarm_second);
    alarm_set = 1;
    printf("Alarm set for %02d:%02d:%02d\n", alarm_hour, alarm_minute, alarm_second);
    Sleep(2000);
}

void show_menu() {
    printf("\n1. Set Alarm\n");
    printf("2. Clear Alarm\n");
    printf("3. Exit\n");
    printf("Enter choice: ");
}

void handle_menu() {
    int choice;
    show_menu();
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            set_alarm();
            break;
        case 2:
            alarm_set = 0;
            printf("Alarm cleared.\n");
            Sleep(1000);
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice.\n");
            Sleep(1000);
    }
}

void check_alarm(int h, int m, int s) {
    if (alarm_set && h == alarm_hour && m == alarm_minute && s == alarm_second) {
        printf("\n\n*** ALARM! Time is %02d:%02d:%02d ***\n", h, m, s);
        printf("Press any key to stop alarm...");
        _getch();  // Wait for keypress
        alarm_set = 0;
    }
}

int main() {
    while (1) {
        time_t rawtime;
        struct tm * timeinfo;

        time(&rawtime);
        timeinfo = localtime(&rawtime);

        clear_screen();

        printf("======== Digital Clock ========\n");
        printf("Current Time: %02d:%02d:%02d\n",
               timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec);

        if (alarm_set) {
            printf("Alarm Set For: %02d:%02d:%02d\n", alarm_hour, alarm_minute, alarm_second);
        } else {
            printf("No Alarm Set.\n");
        }

        printf("===============================\n");
        printf("Press 'm' to open menu. Waiting...\n");

        check_alarm(timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec);

        
        for (int i = 0; i < 10; i++) {  
            if (_kbhit()) {
                char ch = _getch();
                if (ch == 'm' || ch == 'M') {
                    handle_menu();
                }
                break;
            }
            Sleep(100);
        }
    }

    return 0;
}
