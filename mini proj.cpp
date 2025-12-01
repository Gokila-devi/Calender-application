#include <stdio.h> 
#include <stdlib.h> 
 
int isLeapYear(int year) { 
    return (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0)); 
} 
 
int daysInMonth(int month, int year) { 
    if (month == 2) return isLeapYear(year) ? 29 : 28; 
    if (month == 4 || month == 6 || month == 9 || month == 11) return 30; 
    return 31; 
} 
 

int dayOfWeek(int year, int month, int day) { 
    static int t[] = {0,3,2,5,0,3,5,1,4,6,2,4}; 
    if (month < 3) year -= 1; 
    return (year + year/4 - year/100 + year/400 + t[month-1] + day) % 7; 
} 
  
int isSpecial(int month, int day) { 
    switch(month) { 
        case 1: return (day == 1 || day == 26); 
        case 2: return (day == 14); 
        case 3: return (day == 8 || day == 22); 
        case 4: return (day == 1 || day == 22); 
        case 5: return (day == 1);   
        case 6: return (day == 5 || day == 21); 
        case 7: return (day == 4 || day == 29); 
        case 8: return (day == 15 || day == 29); 
        case 9: return (day == 5 || day == 15); 
        case 10: return (day == 2 || day == 31); 
        case 11: return (day == 14 || day == 30); 
        case 12: return (day == 25 || day == 31); 
    } 
    return 0; 
} 
 
void printSpecialDays(int month) { 
    printf("\nSpecial Days:\n"); 
 
    switch(month) { 
        case 1: 
            printf(" - \033[36mJan 1: New Year’s Day\033[0m\n"); 
            printf(" - \033[36mJan 26: Republic Day (India)\033[0m\n"); 
            break; 
        case 2: 
            printf(" - \033[36mFeb 14: Valentine’s Day\033[0m\n"); 
            break; 
        case 3: 
            printf(" - \033[36mMar 8: International Women’s Day\033[0m\n"); 
            printf(" - \033[36mMar 22: World Water Day\033[0m\n"); 
            break; 
        case 4: 
            printf(" - \033[36mApr 1: April Fool’s Day\033[0m\n"); 
            printf(" - \033[36mApr 22: Earth Day\033[0m\n"); 
            break; 
        case 5: 
            printf(" - \033[36mMay 1: International Labour Day\033[0m\n"); 
            printf(" - \033[36mMother’s Day (2nd Sunday)\033[0m\n"); 
            break; 
        case 6: 
            printf(" - \033[36mJun 5: World Environment Day\033[0m\n"); 
            printf(" - \033[36mJun 21: International Yoga Day\033[0m\n"); 
            break; 
        case 7: 
            printf(" - \033[36mJul 4: Doctor’s Day (India)\033[0m\n"); 
            printf(" - \033[36mJul 29: International Tiger Day\033[0m\n"); 
            break; 
        case 8: 
            printf(" - \033[36mAug 15: Independence Day (India)\033[0m\n"); 
            printf(" - \033[36mAug 29: National Sports Day\033[0m\n"); 
            break; 
        case 9: 
            printf(" - \033[36mSep 5: Teacher’s Day (India)\033[0m\n"); 
            printf(" - \033[36mSep 15: Engineer’s Day\033[0m\n"); 
            break; 
        case 10: 
            printf(" - \033[36mOct 2: Gandhi Jayanti (India)\033[0m\n"); 
            printf(" - \033[36mOct 31: National Unity Day\033[0m\n"); 
            break; 
        case 11: 
            printf(" - \033[36mNov 14: Children’s Day (India)\033[0m\n"); 
            printf(" - \033[36mNov 30: Computer Security Day\033[0m\n"); 
            break; 
        case 12: 
            printf(" - \033[36mDec 25: Christmas\033[0m\n"); 
            printf(" - \033[36mDec 31: New Year’s Eve\033[0m\n"); 
            break; 
    } 
} 
 
void printCalendar(int month, int year) { 
    const char *months[] = {"","January","February","March","April","May","June", 
                            "July","August","September","October","November","December"}; 
 
    printf("\n     %s %d\n", months[month], year); 
    printf(" Su Mo Tu We Th Fr Sa\n"); 
 
    int start = dayOfWeek(year, month, 1); 
    int dim = daysInMonth(month, year); 
 
    for (int i = 0; i < start; i++) { 
        printf("   "); 
    } 
 
    for (int day = 1; day <= dim; day++) { 
        int weekDay = (start + day - 1) % 7; 
 
        if (weekDay == 0) {   
            printf("\033[31m%3d\033[0m", day);  
        } else if (isSpecial(month, day)) { 
            printf("\033[36m%3d\033[0m", day);    
        } else { 
            printf("%3d", day);                 
        } 
 
        if (weekDay == 6) printf("\n");   
    } 
    printf("\n"); 
 
    printSpecialDays(month); 
    printf("\n"); 
} 
 
int main() { 
    int month, year; 
    char choice; 
 
    printf("Calendar Application With Special Days & Colors\n"); 
    printf("----------------------------------------------\n"); 
 
    while (1) { 
        printf("Enter month (1-12): "); 
        if (scanf("%d", &month) != 1) { 
            int c; 
            while ((c = getchar()) != '\n' && c != EOF) {} 
            printf("Invalid input. Enter only numbers.\n\n"); 
            continue; 
        } 
 
        if (month < 1 || month > 12) { 
            printf("Invalid input: month must be 1 to 12.\n"); 
            printf("Do you want to try again? (y/n): "); 
            scanf(" %c", &choice); 
            if (choice == 'y' || choice == 'Y') continue; 
            else break; 
        } 
 
        printf("Enter year (e.g., 2025): "); 
        if (scanf("%d", &year) != 1) { 
            int c; 
            while ((c = getchar()) != '\n' && c != EOF) {} 
            printf("Invalid year input.\n\n"); 
            continue; 
        } 
 
        printCalendar(month, year); 
 
        printf("Do you want to check another month? (y/n): "); 
        scanf(" %c", &choice); 
        if (!(choice == 'y' || choice == 'Y')) break; 
    } 
 
    printf("Goodbye!\n"); 
    return 0; 
} 
 
 
 
 
 

