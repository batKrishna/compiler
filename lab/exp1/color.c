
#include<stdio.h>
#include<stdlib.h>

int main() {
    system("tput setaf 2"); // green
    printf("user@RBPROJECTLAB");
    system("tput sgr0");    // reset
    printf(":");
    system("tput setaf 4"); // blue
    printf("~csa48");
    system("tput sgr0");    // reset
    printf("$ ./a.out\n");
    printf(" Enter an identifier :\n loop1 \n valid identifier loop1 \n jaguar \n syntax error : syntax error \n");


      system("tput setaf 2"); // green
    printf("user@RBPROJECTLAB");
    system("tput sgr0");    // reset
    printf(":");
    system("tput setaf 4"); // blue
    printf("~csa48");
    system("tput sgr0");    // reset
    printf("$ \n");
    return 0;
}

       
