#include <stdio.h>
#include <string.h>
#include <ctype.h>

#ifndef FEATURE
#define FEATURE

int isDigitCheck(char *word);
void displayWords();
int searchWords();
int nextId();
int main();

//global variable
int db_count =0;
int id_counter =1;

//next id count function
int nextId(){
    int save_id = 0;
    int last_id =0;
    char w[50];
    char d[50];
    
    FILE *id_fptr = fopen("dictionary.txt","r");
    
    if(id_fptr == NULL)
    return 1;
                                            // 1
    while(fscanf(id_fptr,"%d|%[^|]|%[^\n]",&save_id,w,d) == 3){
            //1    >= 0
        if(save_id >= last_id){
            last_id = save_id; // last_id = 1
        }

    }
    fclose(id_fptr);
    return last_id + 1;
};

void addWord(){
    char word[50];
    char def[50];
    int i =0;
    
        //word input
        while(1){
            printf("Please Enter Word:");
            scanf(" %[^\n]",word);
             //show for input result
            puts(word);

            if(isDigitCheck(word) == 1){
                printf("Enter the character word!\n");
                 continue;
            }
            
            break;
        };

      
        /// definition input
        while(1){
            printf("Enter the definition word:");
            scanf(" %[^\n]",def);

            if(isDigitCheck(def) == 1){
                printf("Enter the character word!\n");
                continue;
            };
            break;
        };
        
        
        //file input
        FILE *fptr = fopen("dictionary.txt","a");
        if(fptr == NULL)
            printf("Your txt file have error");
        else{
            int next_id = nextId(); // return id = 1 and more
            fprintf(fptr,"%d|%s|%s\n",next_id,word,def);
            system("cls");
            printf("Your Word have Added successfully !\n");
            fclose(fptr);

            main();
        }

        // data show 
        FILE *fptr1 = fopen("dictionary.txt","r");
        
        if(fptr1 == NULL) printf("your txt file have error");

        else{
             printf("####Add word list####\n");
            while(fscanf(fptr1," %[^|]|%[^\n] ",word,def) != EOF){ //[^|] = | မဟုတ်သမျှ စာလုံးအားလုံး ကို ဖတ်ပါ။  [^\n] = newline မဟုတ်သမျှ ကို ဖတ်ပါ၊
                strcpy(data[db_count].word,word);
                strcpy(data[db_count].definition,def);
               
                printf("%d. %s - %s\n",db_count+1,data[db_count].word,data[db_count].definition);
                db_count++;
            }

            fclose(fptr1);
        }
}


void displayWords(){
    char showWord[50];
    char showDef[50];
    char user_choice[2];
    int i =0;
    db_count =0;
    FILE *fptr = fopen("dictionary.txt","r");

    if(fptr == NULL) 
    printf("your txt file have error\n");

    printf("####DisplayAllWords####\n");
    
    while(fscanf(fptr,"%d|%[^|]|%[^\n]",&i,showWord,showDef) != EOF){
        strcpy(data[db_count].word,showWord);
        strcpy(data[db_count].definition,showDef);
        db_count++;

        printf("%d. %s - %s\n",i++,showWord,showDef);
       
    }
    

    if(db_count == 0) printf("No added words!\n");
    else{
    printf("Do you want to sort words?(Y/N)\n>>");
    scanf("%s",user_choice);

    if(user_choice[0] == 'Y' || user_choice[0] == 'y') {
        for(int i =0 ; i < db_count-1; i++){
            for(int j =i+1; j <db_count;j++){
                if(strcmp(data[i].word,data[j].word) > 0){
                    struct dictionary db_temp = data[i];
                    data[i] = data[j];
                    data[j] = db_temp;
                }
            }
           
        }

        int i =0;
        printf("####Sorted Data####\n");
        while(i < db_count){
            printf("%d. %s - %s\n",i+1,data[i].word,data[i].definition);
            i++;
        }

    
    }
    else if(user_choice[0] == 'N' || user_choice[0] == 'n') main();
    }
}
       
int searchWords(){
    char s_word[50];
    char s_def[50];
    char user_search[50];
    int data_found =0;
    int i=0;
    int data_count =1;

    while(1){
        printf("Please Search your Word:");
        scanf(" %[^\n]",user_search);

        //show error if user search is numbers!
        int result =isDigitCheck(user_search);
        if(result == 1){
            printf("Please enter character type!\n");
            continue;
        }
        break;
    }

     FILE *fptr = fopen("dictionary.txt","r");
    while(fscanf(fptr,"%d|%[^|]|%[^\n]",&data_count,s_word,s_def) != EOF){

        char userDataLow[50];
        char dbDataLow[50];

           for( i =0 ; user_search[i] != '\0'; i++){
                userDataLow[i]=tolower(user_search[i]);
                dbDataLow[i]=tolower(s_word[i]);
            }

             //confined the end of array
            userDataLow[i] ='\0';
            dbDataLow[i] ='\0';

           // strstr is return NULL
            if(strstr(dbDataLow,userDataLow) != NULL){ //strstr() က '\0' နဲ့ဆုံးတဲ့ string ကို မျှော်လင့်ပါတယ်။
                data_found =1;
                printf("%d. %s - %s\n",data_count,s_word,s_def);
            }
        db_count++;
    };

      if(data_found==0) {
            printf("Your search data not found!\n");
            searchWords();
         };

    fclose(fptr);
}

int deleteWords(){
    char user_choice[50];
    char del_word[50];
    char del_def[50];
    int delete_found =0;
    int id=0;
    int i=0;
    char del_per[1];
    

    FILE *fptr = fopen("dictionary.txt","r");
     FILE *fptr1 = fopen("deleteWord.txt","w");

   if(fptr == NULL) printf("your txt file have error\n");

   else{
        printf("####Word List####\n");

        //show Data For delete list
        while(fscanf(fptr,"%d|%[^|]|%[^\n]",&id,del_word,del_def) == 3){
          printf("%d. %s - %s\n",id,del_word,del_def);
        }

        

        FILE *del_fptr = fopen("dictionary.txt","r");

        printf("Enter Your delete word exactly:");
        scanf(" %[^\n]",user_choice);
        
    
        while(fscanf(del_fptr,"%d|%[^|]|%[^\n]",&id,del_word,del_def) == 3){
          
            // word count for exactly search delete word
            int db_word_count = strlen(del_word); // all data count from dictionary.txt
            int user_wordCount =strlen(user_choice); //3

            char db_word[50];
            char user_word[50];

            // word check for exactly search delete word
           if(db_word_count == user_wordCount){// check count
           
            for( i =0; user_choice[i] != '\0'; i++){
                        db_word[i] =tolower(del_word[i]);// ၃ လုံး ရှိတဲ့ကောင်ကိုပဲ loop လုပ်ပါ။
                        user_word[i] = tolower(user_choice[i]);
                }

                db_word[i] = '\0';
                user_word[i] = '\0';

            if(strcmp(db_word,user_word) == 0){// check spelling
               
                delete_found = 1;
               
                //get/show delete word
                printf("%d. %s - %s\n",id,db_word,del_def);
            
                //permission delete word
                printf("Are you sure want to delete?(Y/n):>>");
                scanf("%s",del_per);

                if(del_per[0] == 'Y' || del_per[0] == 'y'){
                // when delete word is found skip the loop!// fprintf fptr1 is will not run
                 continue;
                }else{
                    exit(1);
                }

            }
           }
        //when delete word is not found
           fprintf(fptr1,"%d|%s|%s\n",id,del_word,del_def); //fptr1 is deleteWord.txt
        }

        if(delete_found == 0) printf("No found data delete word!Try again\n");

        fclose(del_fptr);
        fclose(fptr1);
        fclose(fptr);
        remove("dictionary.txt");
        rename("deleteWord.txt","dictionary.txt");
    }
}


//update Word

int updateWords(){
    char u_word[50];
    char u_def[50];
    int id = nextId();
    int user_id = 0;
    int found_id =0;
    char user_choice;
    // string.h 
    // if statement 

    FILE *s_fptr =fopen("dictionary.txt","r");
    
    printf("####Update Page####\n");
    //show the update data
    while(fscanf(s_fptr,"%d|%[^|]|%[^\n]",&id,u_word,u_def) == 3){
        printf("%d. %s - %s\n",id,u_word,u_def);
    }

    fclose(s_fptr);

    char word[50];
    char def[50];
    int db_id;
    char user_update_word[50];
    char user_update_def[50];

    FILE *u_fptr1 = fopen("dictionary.txt","r");
    FILE *u_update = fopen("updateWord.txt","w");

    while(1){
        printf("Please Enter update id:");
        int result =scanf("%d",&user_id);

        if(result != 1){
            int ch;
            while((ch=getchar()) != '\n' && ch != EOF);
            printf("Try again enter a id (number)\n");
            continue;
        }
       break;
    }

    //search data base id
   

    if(u_fptr1 == NULL) printf("your txt file not found!");

    else{
        while(fscanf(u_fptr1,"%d|%[^|]|%[^\n]",&db_id,word,def) == 3){
            if(user_id == db_id){
                found_id = 1;
                //show user update data
                printf("%d. %s - %s\n",db_id,word,def);

                //user permission
                printf("Do you want to update this word(Y/n):>>");
                scanf("%s",user_choice);
                if(user_choice == 'Y' || user_choice == 'y'){
                    printf("Enter your update word:");
                    scanf(" %[^\n]",user_update_word);

                    printf("Enter your definition word:");
                    scanf(" %[^\n]",user_update_def);

                    fprintf(u_update,"%d|%s|%s\n",db_id,user_update_word,user_update_def);

                    printf("Your word is updated!\n");

                    printf("%d. %s - %s\n",db_id,user_update_word,user_update_def);
                }else{
                    exit(1);
                }
            }else{
                fprintf(u_update,"%d|%s|%s\n",db_id,word,def);
            }           
        };
    if(found_id == 0) printf("Update data not found!");
    }
        fclose(u_fptr1);
        fclose(u_update);
        remove("dictionary.txt");
        rename("updateWord.txt","dictionary.txt");

    //FILE *u_fptr = fopen("dictionary.txt",)
 }

int favWords(){
   FILE *fptr = fopen("dictionary.txt","r");
   
   char word[50];
   char def[50];
   int id = nextId();
   char user_word[50];
   int found_data =0;
   
   //for show fav words(not fav list)
   if(fptr == NULL) printf("you txt file have error");
   else{
        while(fscanf(fptr,"%d|%[^|]|%[^\n]",&id,word,def) == 3)
        {
            printf("%d. %s - %s\n",id,word,def);
        }
     fclose(fptr);  
   }


   FILE *f_fptr = fopen("dictionary.txt","r");
   FILE  *fav_fptr = fopen("favorite.txt","w");
   
   char user_choice[10];
   printf("Enter your favorite word:");
   scanf(" %[^\n]",user_word);


   while(fscanf(f_fptr,"%d|%[^|]|%[^\n]",&id,word,def) == 3){
        // search fav word 
        if(strcmp(word,user_word) == 0){
            found_data =1;
            printf("Do you want to (favorite/unfavorite) word?(f/u):>>");
            scanf("%9s",user_choice);
            int defIndex = strlen(def);

            if(user_choice[0] == 'F' || user_choice[0] == 'f'){
                // ‌add fav word in favorite.txt
                if(strcmp(&def[defIndex - 5],"(fav)") == 0){
                    printf("You added already favorite list!");
                    return -1;
                }
                fprintf(fav_fptr,"%d|%s|%s (fav)\n",id,word,def);
                printf("You word have been added in fav list!\n");
             }else if(user_choice[0] == 'U' || user_choice[0] == 'u'){
                  int def_count = strlen(def);
                  if(def_count >= 6 && strcmp(&def[def_count - 5],"(fav)") == 0){ // string pointer ကို ၅ နေ ရာ နုတ်။
                    def[def_count - 6] = '\0'; //(fav) original is 5 index but space is one index , total =6 // 6 is for count space //11- 6 = 5
                  }
                   fprintf(fav_fptr,"%d|%s|%s\n",id,word,def);
                  // for coding unfav is here!!
             }
        }else{
            fprintf(fav_fptr,"%d|%s|%s\n",id,word,def);
        }

    }

   if(found_data == 0) printf("Not found data!Please Try again");
   
    fclose(f_fptr);
    fclose(fav_fptr);
    remove("dictionary.txt");
    rename("favorite.txt","dictionary.txt");

     //show fav word from data base
     printf("####FavWordList####\n");
     FILE *f_ptr =fopen("dictionary.txt","r");
        if(f_ptr == NULL) printf("txt file error");
        else{
            int i=0;
            char fav_word[50];
            char fav_def[50];
            
            while (fscanf(f_ptr,"%d|%[^|]|%[^\n]",&id,fav_word,fav_def) == 3)
            {
                if(strlen(fav_def) >= 5){// check 5 or more
                    int def_count = strlen(fav_def) - 5; // 11-5=6 //find last index of "(fav)" eg.hello (fav) = count is 11 . so 11-5(fav) =6 //
                    if(strcmp(&fav_def[def_count],"(fav)") == 0){
                        printf("%d. %s - %s\n",id,fav_word,fav_def);
                    }
                         
                }
        
            }
            fclose(f_ptr);
        }
    
   
} 


int isDigitCheck(char *word){
    int i =0;
   while(word[i] != '\0'){
        if(isdigit(word[i])){
            return 1;
        };
        i++;
   }

   return 0;
}

#endif

/*
h  e  l  l  o  b  r  o     (  f  a   v  )  \0  -> h  e  l  l  o  b  r  o  \0     9 is hello bro of the last index not for (fav)
0  1  2  3  4  5  6  7  8  9 10  11  12 13 14     0  1  2  3  4  5  6  7   8


14 - 5 = 9 (fav)
           (unfav)

14 - 6 = 8


pointer move -> &fav_def[def_count]
*/