#ifndef MENU
#define MENU
#include "feature.h"

int userOption(int option){
     switch(option){
        case 1:
        addWord();
        break;
        case 2:
        displayWords();
        break;
        case 3:
        searchWords();
        break;
        case 4:
        deleteWords();
        break;
        case 5:
        updateWords();
        break;
        case 6:
        favWords();
        break;
        default:
        printf("this is exit");
        break;

    }

    return option;
   }

   
#endif