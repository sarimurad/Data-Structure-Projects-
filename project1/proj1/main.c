//sari murad naji abdalgani
//1220982
//section numbers : 5


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>//for alpha function
#define SIZE 50
int laod=0;
int sortTown=0;
int sortDistricst=0;
// Define struct for Town
struct Town;
typedef struct Town* ptr_Town;

struct Town
{
    char name[SIZE];
    int population;
    ptr_Town next;
    ptr_Town pre;
};
typedef ptr_Town TownList;

// Define struct for District
struct Districts;
typedef struct Districts* ptr_Districts;

struct Districts {
    char name[SIZE];
    int population;
    ptr_Districts next;
    ptr_Districts pre;
    ptr_Town town;
} ;
typedef ptr_Districts DistrictList;

// ---------------------------------------------------------------------------
// prototypes--------


//For Town
TownList createTownList();
void insertTown(TownList T, char Name[SIZE], int Population);
void insertTownFromUser(DistrictList D,char DistrictName[SIZE],char TownName[SIZE],int Population);
int isEmptyTown(TownList T);
void deleteTown(DistrictList D, char DistrictName[SIZE],char TownName[SIZE]);
void changePopulation(DistrictList D, char DistrictName[SIZE],char TownName[SIZE],int newPopulation);

//For District
DistrictList createDistrictList();
void insertDistrictFromFile(DistrictList D, char Name[SIZE], char TownName[SIZE], int Population);
void insertDistrictFromUser(DistrictList D, char Name[SIZE]);
int isEmptyDistrict(DistrictList D);
void deleteDistrict(DistrictList D, char Name[SIZE]);
void calculateDisrictPopulation(DistrictList D,char DistrictName[SIZE]);
int checkRepeted(DistrictList D, char nameFormated[SIZE]);

//For Print and Load
void loadFileData( DistrictList D );
void printListAsFileFormat(DistrictList Dcopy);
 void printDataAfter(DistrictList D);
 void printDistrictInfo(DistrictList D);
void saveToFile(DistrictList D);

//For some option
void minMaxTotalPopulation(DistrictList D);
void menu();

//For Radix sort Town
void radixsortForTown(DistrictList D);
int getMaxPopulation(TownList T);
int getDigits(int maxNumberOfPopulatoin);
int getNumberOfTown(TownList T);

//For Radix sort District
void radixsortForDistrict(DistrictList D);
int getMaxLength(DistrictList D);
int getNumberOfDistrict(DistrictList D);
void insertToArray(DistrictList D, char Name[SIZE]);
void copyFromArray(DistrictList D,DistrictList arr);
void fillName(DistrictList D,int maxLength);
void removeSpases(DistrictList D);
char format(char Name[SIZE]);

//For copy list
void copyLists(DistrictList D,DistrictList Dcopy);

// ---------------------------------------------------------------------------
int main()
{
    DistrictList D= createDistrictList();// create the main list
    DistrictList Dcopy= createDistrictList();// create copy list for option  2

    int number;

    do{
        menu();
        printf("\nEnter the number of the operation from this list:");
        scanf("%d",&number);
        printf("\n");
        if(number>=1&&number<=14){
            if(number==1){
                loadFileData(D);
                if(laod==0)
                    copyLists(D,Dcopy);
                laod=1;
                }
            if(laod!=0){
                char DistrictName[SIZE]={'\0'};
                char TownName[SIZE]={'\0'};
                int population=0;

                switch (number)
                {
                    case 2: printListAsFileFormat(Dcopy);
                        break;
                    case 3: radixsortForDistrict(D);
                        break;
                    case 4: radixsortForTown(D);
                        break;
                    case 5: printDataAfter(D);
                        break;
                    case 6:   fflush(stdin);
                                    printf("\nEnter the name of district:  ");
                                    scanf("%[^\n]s",DistrictName);
                                    insertDistrictFromUser(D,DistrictName);
                                    radixsortForDistrict(D);
                        break;
                    case 7:fflush(stdin);
                                    printf("\nEnter the name of district you want to add to:  ");
                                    scanf("%[^\n]s",DistrictName);
                                    fflush(stdin);
                                    printf("\nEnter the name of town: ");
                                    scanf("%[^\n]s",TownName);
                                    printf("\nEnter the population of the town: ");
                                    scanf("%d",&population);
                                    insertTownFromUser(D,DistrictName,TownName,population);
                                    radixsortForTown(D);
                            break;
                    case 8:fflush(stdin) ;
                                    printf("\nEnter the name of district you want to delete from:  ");
                                    scanf("%[^\n]s",DistrictName);
                                    fflush(stdin);
                                    printf("\nEnter the name of town: ");
                                    scanf("%[^\n]s",TownName);
                                    deleteTown(D,DistrictName,TownName);
                            break;
                    case 9: fflush(stdin);
                                    printf("\nEnter the name of district you want to delete:  ");
                                    scanf("%[^\n]s",DistrictName);
                                    deleteDistrict(D,DistrictName);
                            break;
                    case 10:minMaxTotalPopulation( D);
                        break;
                    case 11: printDistrictInfo(D);
                        break;
                    case 12: fflush(stdin);
                                    printf("\nEnter the name of district you want to change thier town population:  ");
                                    scanf("%[^\n]s",DistrictName);
                                    fflush(stdin);
                                    printf("\nEnter the name of town: ");
                                    scanf("%[^\n]s",TownName);
                                    printf("\nEnter the new population: ");
                                    scanf("%d",&population);
                                    changePopulation(D,DistrictName,TownName,population);
                                    radixsortForTown(D);
                        break;
                    case 13: saveToFile(D);
                        break;
                }

            }else if(number==14){
                    break;
            }else
                printf("\n----please load Data from file----\n\n");

        }else
            printf("\n---Error: The number entered dose not exist in the list---\n");


    }while(number!=14);
    return 0;
}
//----------------------------------------------------------------------------
void menu( ){
    printf("\n----------------------------------------------------------------------\n");
    printf("\t\t<<<<----Menu---->>>>\n\n");
    printf("1. Load the input file.\n");
    printf("2. Print the loaded information before sorting .\n");
    printf("3. Sort the districts alphabeticallyt.\n");
    printf("4. Sort the towns based on population in ascending order.\n");
    printf("5. Print the sorted information.\n");
    printf("6. Add a new district to the list of sorted districts.\n");
    printf("7. Add a new town to a certain district.\n");
    printf("8. Delete a town from a specific district.\n");
    printf("9. Delete a complete district.\n");
    printf("10.Calculate the population of Palestine, the max and min town population.\n");
    printf("11.Print the districts and their total population.\n");
    printf("12.Change the population for specific town.\n");
    printf("13.Save to output file.\n");
    printf("14.Exit.\n");

}
// ---------------------------------------------------------------------------
TownList createTownList(){
    //create head for list
    TownList T=(TownList)malloc(sizeof(struct Town));
    if(T==NULL){
        printf("----No Spase----\n");
    }

    T->next=NULL;
    T->pre=NULL;
    return T;
}
// ---------------------------------------------------------------------------
void insertTown(TownList T, char Name[SIZE], int Population){
    //Editing Town name
    char nameFormated[SIZE]={'\0'};
    int c=0;
    int length=strlen(Name);
    for(int i=0; i<length;i++){
        if (isalpha(Name[i])){
            nameFormated[c]=Name[i];
            c++;
        }
   }
    if(nameFormated[0]>='a'&&nameFormated[0]<='z')
        nameFormated[0]=nameFormated[0]-32;

    for(int i=1;nameFormated[i]!='\0'; i++){
        if(nameFormated[i]>='A'&& nameFormated[i]<='Z')
            nameFormated[i]=nameFormated[i]+32;


    }
    //cheching if town is exist
    TownList check=T;//to check if the town exist or not
    check=check->next;
    while(check!=NULL){
            if(strcmp(check->name,nameFormated)==0){
            return;
                }
        check=check->next;
    }

    //insert town node
    ptr_Town newNode=(ptr_Town)malloc(sizeof(struct Town));
     if(newNode==NULL){
            printf("----No space----\n");
        return;
        }

    newNode->pre=NULL;
    newNode->next=NULL;
    newNode->population=Population;
   strcpy(newNode->name,nameFormated);

    if(isEmptyTown(T)){// check if head node just in list
        newNode->next=T->next;
        T->next=newNode;
        newNode->pre=T;
        return;
    }

    //to insert at last of list if these is one node or more except head node
   ptr_Town temp = T->next;

    while(temp->next != NULL){
        temp=temp->next;
    }

    newNode->next=temp->next;
    temp->next=newNode;
    newNode->pre=temp;

}
//---------------------------------------------------------------------------
void insertTownFromUser(DistrictList D,char DistrictName[SIZE],char TownName[SIZE],int Population){
    // Editing town name
    char townNameFormated[SIZE]={'\0'};
    int c=0;
    int length=strlen(TownName);
    for(int i=0; i<length;i++){
        if (isalpha(TownName[i])){
            townNameFormated[c]=TownName[i];
            c++;
        }
   }
    if(townNameFormated[0]>='a'&&townNameFormated[0]<='z')
        townNameFormated[0]=townNameFormated[0]-32;

    for(int i=1;townNameFormated[i]!='\0'; i++){
        if(townNameFormated[i]>='A'&&townNameFormated[i]<='Z')
            townNameFormated[i]=townNameFormated[i]+32;
    }
    strcpy(TownName,townNameFormated);
//----------

   // Eidting district name
    char districtNameFormated[SIZE]={'\0'};
     c=0;
     length=strlen(DistrictName);
    for(int i=0; i<length;i++){
        if (isalpha(DistrictName[i])){
            districtNameFormated[c]=DistrictName[i];
            c++;
        }
   }
    if(districtNameFormated[0]>='a'&&districtNameFormated[0]<='z')
        districtNameFormated[0]=districtNameFormated[0]-32;

    for(int i=1;districtNameFormated[i]!='\0'; i++){
        if(districtNameFormated[i]>='A'&&districtNameFormated[i]<='Z')
            districtNameFormated[i]=districtNameFormated[i]+32;
    }
    strcpy(DistrictName,districtNameFormated);
//--------
    DistrictList temp = D->next;
    int check=0;// to check if the district inserted exist
    while (temp!= NULL){
        if(strcmp(temp->name,DistrictName)==0){//search for district name
            TownList T=temp->town;
            T=T->next;
            check=1;
            while(T!=NULL){
                if(strcmp(T->name,TownName)==0){//to check if town is already exist
                    printf("---- %s is already exist----\n",TownName);
                    return;
                }
                T=T->next;
            }
            insertTown(temp->town,TownName,Population);// to insert the town
            calculateDisrictPopulation(D,DistrictName);//caculate the new population for District
            return;
        }
        temp=temp->next;
    }
    if (check==0){
        printf("\n----%s distrect does not exist----\n",DistrictName);
    }
}
// ---------------------------------------------------------------------------
int isEmptyTown(TownList T){//check if list has node escept head node
    return(T->next==NULL);
}
//----------------------------------------------------------------------------
void deleteTown(DistrictList D, char DistrictName[SIZE],char TownName[SIZE]){
// Editing town name
    char townNameFormated[SIZE]={'\0'};
    int c=0;
    int length=strlen(TownName);
    for(int i=0; i<length;i++){
        if (isalpha(TownName[i])){
            townNameFormated[c]=TownName[i];
            c++;
        }
    }
    if(townNameFormated[0]>='a'&&townNameFormated[0]<='z')
        townNameFormated[0]=townNameFormated[0]-32;

    for(int i=1;townNameFormated[i]!='\0'; i++){
        if(townNameFormated[i]>='A'&&townNameFormated[i]<='Z')
            townNameFormated[i]=townNameFormated[i]+32;
    }
    strcpy(TownName,townNameFormated);
//----------

   // Editing district name
    char districtNameFormated[SIZE]={'\0'};
     c=0;
     length=strlen(DistrictName);
    for(int i=0; i<length;i++){
        if (isalpha(DistrictName[i])){
            districtNameFormated[c]=DistrictName[i];
            c++;
        }
   }
    if(districtNameFormated[0]>='a'&&districtNameFormated[0]<='z')
        districtNameFormated[0]=districtNameFormated[0]-32;

    for(int i=1;districtNameFormated[i]!='\0'; i++){
        if(districtNameFormated[i]>='A'&&districtNameFormated[i]<='Z')
            districtNameFormated[i]=districtNameFormated[i]+32;
    }
    strcpy(DistrictName,districtNameFormated);
//--------

    DistrictList temp = D->next;
    int check=0;//check if the distrect inserted is exist or not
    while (temp!= NULL){
        if(strcmp(temp->name,DistrictName)==0){//search for district name
            TownList T=temp->town;
           while(T!=NULL){
               if(strcmp(T->name,TownName)==0){//search for town name
                    if(T->next==NULL){//if the node is last node in list
                        (T->pre)->next=NULL;
                        calculateDisrictPopulation(D,DistrictName);
                        free(T);
                    return;
                    }
                    else{//if the node is not last node in list
                        (T->pre)->next=T->next;
                        (T->next)->pre=T->pre;
                        free(T);
                        calculateDisrictPopulation(D,DistrictName);

                    return;
                    }
                }
            T=T->next;
            }
        printf("\n----- %s town dose not exisit.-----\n",TownName);
        return;

        }
        temp=temp->next;
    }
        printf("\n----%s district does not exist----\n",DistrictName);
}
//---------------------------------------------------------------------------
void changePopulation(DistrictList D,char DistrictName[SIZE],char TownName[SIZE],int newPopulation){
    //Editing town name
    char townNameFormated[SIZE]={'\0'};
    int c=0;
    int length=strlen(TownName);
    for(int i=0; i<length;i++){
        if (isalpha(TownName[i])){
            townNameFormated[c]=TownName[i];
            c++;
        }
   }
    if(townNameFormated[0]>='a'&&townNameFormated[0]<='z')
        townNameFormated[0]=townNameFormated[0]-32;

    for(int i=1;townNameFormated[i]!='\0'; i++){
        if(townNameFormated[i]>='A'&&townNameFormated[i]<='Z')
            townNameFormated[i]=townNameFormated[i]+32;
    }
    strcpy(TownName,townNameFormated);
//----------

   // Editing district name
    char districtNameFormated[SIZE]={'\0'};
     c=0;
     length=strlen(DistrictName);
    for(int i=0; i<length;i++){
        if (isalpha(DistrictName[i])){
            districtNameFormated[c]=DistrictName[i];
            c++;
        }
   }
    if(districtNameFormated[0]>='a'&&districtNameFormated[0]<='z')
        districtNameFormated[0]=districtNameFormated[0]-32;

    for(int i=1;districtNameFormated[i]!='\0'; i++){
        if(districtNameFormated[i]>='A'&&districtNameFormated[i]<='Z')
            districtNameFormated[i]=districtNameFormated[i]+32;
    }
    strcpy(DistrictName,districtNameFormated);
//--------

    DistrictList temp = D->next;
    while (temp!= NULL){
        if(strcmp(temp->name,DistrictName)==0){//search for district name
            TownList T=temp->town;
           while(T!=NULL){
               if(strcmp(T->name,TownName)==0){//search for town name
                        T->population=newPopulation;
                        calculateDisrictPopulation(D,DistrictName);
                        return;

                }
            T=T->next;
            }
        printf("\n----- %s town dose not exisit.-----\n",TownName);
        return;

        }
        temp=temp->next;
    }
        printf("\n----%s  district does not exist----\n",DistrictName);
}
// ---------------------------------------------------------------------------
DistrictList createDistrictList(){
    DistrictList D;
    D=(DistrictList)malloc(sizeof(struct Districts));

    if(D==NULL){
        printf("----No spase----\n");
    return;
    }

        D->town=NULL;
        D->next=NULL;
        D->pre=NULL;


    return D;
}
// ---------------------------------------------------------------------------
void insertDistrictFromFile(DistrictList D, char Name[SIZE], char TownName[SIZE], int Population){
    char nameFormated[SIZE]={'\0'};
    int c=0;
    int length=strlen(Name);
    for(int i=0; i<length;i++){
        if (isalpha(Name[i])){
            nameFormated[c]=Name[i];
            c++;
        }
   }

    if(nameFormated[0]>='a'&&nameFormated[0]<='z')
        nameFormated[0]=nameFormated[0]-32;

    for(int i=1;nameFormated[i]!='\0'; i++){
        if(nameFormated[i]>='A'&&nameFormated[i]<='Z')
            nameFormated[i]=nameFormated[i]+32;


    }
    int cmp= checkRepeted(D,nameFormated);//check if distrect exist

    if(cmp!=0){//if not exist
        ptr_Districts newNode=(ptr_Districts)malloc(sizeof(struct Districts));

        if(newNode==NULL){
            printf("----No space----\n");
        return;
        }

        newNode->pre=NULL;
        newNode->next=NULL;
        newNode->town=NULL;

        strcpy(newNode->name,nameFormated);
        newNode->population=Population;
        TownList T=createDistrictList();
        insertTown(T,TownName,Population);

        if(isEmptyDistrict(D)){
            newNode->next=D->next;
            D->next=newNode;
            newNode->pre=D;
            newNode->town=T;
        return;
        }

        newNode->town=T;
        DistrictList temp = D->next;

        while(temp->next != NULL){
            temp=temp->next;
        }

        newNode->next=temp->next;
        temp->next=newNode;
        newNode->pre=temp;
    }else{
        while (D->next !=NULL ){// search a district
            D =  D->next;
            if(strcmp(D->name,nameFormated)==0){
                break;
            }
        }

        insertTown(D->town,TownName,Population);

        //caculate population
        TownList T=D->town;
        T=T->next;
        D->population=0;
        while(T!=NULL){
            D->population+=T->population;
            T=T->next;
        }


    }

}
// ---------------------------------------------------------------------------
void insertDistrictFromUser(DistrictList D, char Name[SIZE]){
    char nameFormated[SIZE]={'\0'};
    int c=0;
    int length=strlen(Name);
    for(int i=0; i<length;i++){
        if (isalpha(Name[i])){
            nameFormated[c]=Name[i];
            c++;
        }
   }

    if(nameFormated[0]>='a'&&nameFormated[0]<='z')
        nameFormated[0]=nameFormated[0]-32;

    for(int i=1;nameFormated[i]!='\0'; i++){
        if(nameFormated[i]>='A'&&nameFormated[i]<='Z')
            nameFormated[i]=nameFormated[i]+32;
    }


    if(strlen(nameFormated)==0){
        printf("-----Invaled insertion----\n\n");
        return;
    }

    int cmp = checkRepeted(D,nameFormated);
    if(cmp!=0){//if district not exist
        DistrictList newNode=(DistrictList)malloc(sizeof(struct Districts));

         if(newNode==NULL){
            printf("----No space----\n");
        return;
        }

        newNode->pre=NULL;
        newNode->next=NULL;
        strcpy(newNode->name,nameFormated);
        newNode->town=createTownList();


        if(isEmptyDistrict(D)){
            newNode->next=D->next;
            D->next=newNode;
            newNode->pre=D;
            return;
        }

        DistrictList temp = D->next;

        while(temp->next != NULL){
            temp=temp->next;
        }

        newNode->next=temp->next;
        temp->next=newNode;
        newNode->pre=temp;
    }else// if it already exist
        printf("----%s district is already exist----.\n",nameFormated);

}

// ---------------------------------------------------------------------------
int isEmptyDistrict(DistrictList D){

    return(D->next==NULL);

}
//---------------------------------------------------------------------------
void calculateDisrictPopulation(DistrictList D,char DistrictName[SIZE]){
    int Population=0;
    DistrictList temp=D->next;
    while (temp !=NULL ){
        if(strcmp(temp->name,DistrictName)==0){
            TownList T=temp->town;
            T=T->next;
            if(T==NULL)
                temp->population=0;

            while(T!=NULL){
                Population+=T->population;
                T=T->next;
                temp->population=Population;
            }
        }
        temp=temp->next;
   }
}

//---------------------------------------------------------------------------
void deleteDistrict(DistrictList D, char Name[SIZE]){
    char districtNameFormated[SIZE]={'\0'};
     int c=0;
     int length=strlen(Name);
    for(int i=0; i<length;i++){
        if (isalpha(Name[i])){
            districtNameFormated[c]=Name[i];
            c++;
        }
   }
    if(districtNameFormated[0]>='a'&&districtNameFormated[0]<='z')
        districtNameFormated[0]=districtNameFormated[0]-32;

    for(int i=1;districtNameFormated[i]!='\0'; i++){
        if(districtNameFormated[i]>='A'&&districtNameFormated[i]<='Z')
            districtNameFormated[i]=districtNameFormated[i]+32;
    }

    strcpy(Name,districtNameFormated);
    DistrictList temp = D->next;
    while (temp!= NULL){//serach
        if(strcmp(temp->name,Name)==0){
            TownList T=temp->town;
            T=T->next;
            while(T!=NULL){//delete all town in this district
                deleteTown(D,temp->name,T->name);
                T=T->next;
            }
            if(temp->next==NULL){
                (temp->pre)->next=NULL;
                free(temp);
                return;
            }
           else{
            (temp->pre)->next=temp->next;
            (temp->next)->pre=temp->pre;
            free(temp);
            return;
           }

        }
        temp=temp->next;
    }
    printf("\n----- %s district dose not exisit.-----\n",Name);
}
// ---------------------------------------------------------------------------
void loadFileData(DistrictList D){
    FILE *file;
    char DistrictName[SIZE];
    char TownName[SIZE];
    int population;
    file=fopen("districts.txt","r");
    char line[150]={'\0'};
    while(fgets(line,sizeof(line),file)){
        int length = strlen(line);
        if(length!=1){
            char* pipe= strtok(line,"|");
            strcpy(DistrictName,pipe);

            pipe= strtok(NULL,"|");
            strcpy(TownName,pipe);

            pipe= strtok(NULL,"|");
            population=atoi(pipe);

        insertDistrictFromFile(D,DistrictName,TownName, population);
        }
    }
    fclose(file);
    }

// ---------------------------------------------------------------------------
void printListAsFileFormat(DistrictList Dcopy ){
    DistrictList temp = Dcopy->next;
    if(temp==NULL){
        printf("----No District insertion----\n");
    }
    while (temp != NULL) {
        if (temp->town != NULL) {
            TownList T = temp->town;
            T=T->next;
            while (T != NULL) {
                printf("%s | %s | %d\n", temp->name, T->name, T->population);
                T = T->next;
            }
        } else {
            printf("%s | No town inserted to this district\n", temp->name);
        }
        temp = temp->next;
    }
    printf("\n");
}
//-----------------------------------------------------------------------------
void printDataAfter(DistrictList D){
    // check if district and town sorted or not
    if(sortDistricst==0&&sortTown==0){
        printf("\n----please do operation number 3 and 4 ----\n");
        return;
    }else if(sortDistricst==0){
        printf("\n----please do operation number 3 ----\n");
        return;
    } else if(sortTown==0){
        printf("\n----please do operation number 4 ----\n");
        return;
    }
    DistrictList temp =D->next;
    if(temp==NULL){
        printf("----No District insertion----\n");
    }
    while (temp!=NULL){
    calculateDisrictPopulation(D,temp->name);//calculate population for district after sorting
            if (temp->town != NULL) {
                if(temp->population==0)
                        printf("%s District, No town inserted to this district\n", temp->name);
                else
                        printf("%s District, Population= %d \n",temp->name,temp->population);
                TownList T=temp->town;
                T=T->next;
            while(T!=NULL){
                printf("%s, %d\n",T->name,T->population);
                T=T->next;
                }
        }else {
            printf("%s District, No town inserted to this district\n", temp->name);
            }
        temp=temp->next;
    }

}
//-----------------------------------------------------------------------------
void printDistrictInfo(DistrictList D){//to print all district and population without town
    DistrictList temp =D->next;
    if(temp==NULL){
        printf("----No District insertion----\n");
    }
    while (temp!=NULL){
        calculateDisrictPopulation(D,temp->name);
        if (temp->town != NULL) {
                if(temp->population==0)
                        printf("%s District, No town inserted to this district\n", temp->name);
                else
                        printf("%s District, Population= %d \n",temp->name,temp->population);
                TownList T=temp->town;
                T=T->next;
        }else {
            printf("%s District, No town inserted to this district\n", temp->name);
            }
        temp=temp->next;
    }

}

//-----------------------------------------------------------------------------

int checkRepeted(DistrictList D,char nameFormated[SIZE]){// check if the name repeted
    int cmp=5;
    while (D->next !=NULL ){
       D =  D->next;
        cmp= strcmp(D->name,nameFormated);
        if(cmp==0){
                return cmp;
            }

        }
    return cmp;
}
//-----------------------------------------------------------------------------
void radixsortForTown(DistrictList D){
    sortTown=1;
    DistrictList Dtemp=D->next;

    while(Dtemp!=NULL){
        int numberOfTown=getNumberOfTown(Dtemp->town);
        if(numberOfTown==0 || numberOfTown==1){//check if the district has zero or one town
            Dtemp=Dtemp->next;
            continue;
        }
        int maxPopulation=getMaxPopulation(Dtemp->town);//max population of town in this district
        int numberOfDigits=getDigits(maxPopulation);//number of digits for max number of population
        int arrPopulation[numberOfTown];
        char arrName[numberOfTown][SIZE];
        int J=1;//number to divide
        while(numberOfDigits>0){
                int index=0;
                for(int i=0; i<10;i++){//insert sorting data to array
                    TownList Ttemp=(Dtemp->town)->next;
                    while(Ttemp!=NULL){
                        if(((Ttemp->population)/J)%10 == i){
                            arrPopulation[index]=Ttemp->population;
                            strcpy(arrName[index],Ttemp->name);
                            index++;
                        }
                        Ttemp=Ttemp->next;
                    }

                }

                //copy array data to town list
                TownList Tdone=Dtemp->town;
                Tdone=Tdone->next;
                for(int x=0;x<numberOfTown;x++){
                    strcpy(Tdone->name,arrName[x]);
                    Tdone->population=arrPopulation[x];
                    Tdone=Tdone->next;
            }

                J=J*10;
                numberOfDigits--;
        }

        Dtemp=Dtemp->next;
    }



}
//-----------------------------------------------------------------------------
int getMaxPopulation(TownList T){//get max population in district
    TownList temp=T->next;
    int pop=temp->population;
    while (temp!=NULL){
        if(pop < temp->population)
            pop=temp->population;
        temp=temp->next;

    }
    return pop;
}
//-----------------------------------------------------------------------------
int getDigits(int maxPopulation){//get number of digit in max population
    int i=0;
    while(maxPopulation >0){
        maxPopulation/=10;
        i++;
    }
    return i;
}
//-----------------------------------------------------------------------------
int getNumberOfTown(TownList T){//get number of town in district
    TownList temp=T->next;
    int i=0;
    while(temp!=NULL){
        i++;
        temp=temp->next;
    }
    return i;
}
//-----------------------------------------------------------------------------
void radixsortForDistrict(DistrictList D){
        sortDistricst=1;
        DistrictList temp=D;
        if(temp->next==NULL)
            return;
        else if((temp->next)->next==NULL)
            return;
        int maxLength=getMaxLength(D);
        fillName(D,maxLength);//make all district name in the same length
        DistrictList arr=createDistrictList();

        for (int i = maxLength - 1; i >= 1;i --) {//sorting for all index in the district name except first index
            DistrictList arrTemp=arr;
            for(int a=97;a<=122;a++){//sorting lower case character
                    temp= D->next;
                    while (temp != NULL) {
                        char c = temp->name[i];
                        if(c==a){
                            insertToArray(arr,temp->name);
                            arrTemp=arrTemp->next;
                            arrTemp->town=temp->town;
                        }
                        temp=temp->next;
                    }
                }


            temp= D->next;
            while (temp != NULL) {//inset spase character
            char c = temp->name[i];
                    if(c==' '){
                        insertToArray(arr,temp->name);
                        arrTemp=arrTemp->next;
                        arrTemp->town=temp->town;
                    }

                    temp=temp->next;
                }

            temp=D->next;
            while(temp!=NULL){//delete all distrect node
                deleteDistrictWithoutTown(D,temp->name);
                temp=temp->next;
            }

            copyFromArray(D,arr);// insert district from array to district list

            arrTemp=arr->next;
            while(arrTemp!=NULL){//delete all node in array
                deleteDistrictWithoutTown(arr,arrTemp->name);
                arrTemp=arrTemp->next;
            }


    }

    //sort first index only in all district name
        DistrictList arrTemp=arr;
        for(int a=65;a<=90;a++){//sorting upper case character
            temp= D->next;
            while (temp != NULL) {
                char c = temp->name[0];
                if(c==a){
                    insertToArray(arr,temp->name);
                    arrTemp=arrTemp->next;
                    arrTemp->town=temp->town;
                }
                temp=temp->next;
            }
        }

        temp=D->next;
        while(temp!=NULL){
            deleteDistrictWithoutTown(D,temp->name);
            temp=temp->next;
        }

        copyFromArray(D,arr);

        arrTemp=arr->next;
        while(arrTemp!=NULL){
            deleteDistrictWithoutTown(arr,arrTemp->name);
            arrTemp=arrTemp->next;
        }
    removeSpases(D);//remove spases
}
//-----------------------------------------------------------------------------
void insertToArray(DistrictList D, char Name[SIZE]){
      ptr_Districts newNode=(ptr_Districts)malloc(sizeof(struct Districts));

        newNode->pre=NULL;
        newNode->next=NULL;
        strcpy(newNode->name,Name);


        if(D->next==NULL){
            newNode->next=D->next;
            D->next=newNode;
            newNode->pre=D;
        return;
        }

        DistrictList temp = D->next;

        while(temp->next != NULL){
            temp=temp->next;
        }

        newNode->next=temp->next;
        temp->next=newNode;
        newNode->pre=temp;

}
//----------------------------------------------------------------------------
void copyFromArray(DistrictList D,DistrictList arr){
        DistrictList temp=D;
        DistrictList arrTemp=arr->next;
        while(arrTemp!=NULL){
            ptr_Districts newNode=(ptr_Districts)malloc(sizeof(struct Districts));

            newNode->pre=NULL;
            newNode->next=NULL;
            newNode->town=arrTemp->town;

            strcpy(newNode->name,arrTemp->name);
            if(temp->next==NULL){
                newNode->next=D->next;
                D->next=newNode;
                newNode->pre=D;
                arrTemp=arrTemp->next;
                continue;
        }

        temp= D->next;

        while(temp->next != NULL){
            temp=temp->next;
        }

        newNode->next=temp->next;
        temp->next=newNode;
        newNode->pre=temp;
        arrTemp=arrTemp->next;
    }

}
//---------------------------------------------------------------------------------
void fillName(DistrictList D,int maxLength) {

    DistrictList temp = D->next;
    while (temp != NULL) {
        int numberSpase = maxLength - (strlen(temp->name));
        for (int i = 0; i < numberSpase; i++) {
            strcat(temp->name, " " );

        }
        temp = temp->next;
    }
}
//--------------------------------------------------------------------------------
void removeSpases(DistrictList D){
    DistrictList temp=D->next;
    while(temp!=NULL){
        char districtNameFormated[SIZE]={'\0'};
        int c=0;
        int length=strlen(temp->name);
        for(int i=0; i<length;i++){
        if (isalpha(temp->name[i])){
            districtNameFormated[c]=temp->name[i];
            c++;
        }
   }
    if(districtNameFormated[0]>='a'&&districtNameFormated[0]<='z')
        districtNameFormated[0]=districtNameFormated[0]-32;

    for(int i=1;districtNameFormated[i]!='\0'; i++){
        if(districtNameFormated[i]>='A'&&districtNameFormated[i]<='Z')
            districtNameFormated[i]=districtNameFormated[i]+32;
    }
    strcpy(temp->name,districtNameFormated);
    temp=temp->next;

    }

}
//---------------------------------------------------------------------------------
 void deleteDistrictWithoutTown(DistrictList D, char Name[SIZE]){
    DistrictList temp=D->next;
     while (temp!= NULL){
        if(strcmp(temp->name,Name)==0){
            if(temp->next==NULL){
                temp->town=NULL;
                (temp->pre)->next=NULL;
                free(temp);
                return ;
            }else{
                temp->town=NULL;
                (temp->pre)->next=temp->next;
                (temp->next)->pre=temp->pre;
                free(temp);
                return ;
            }

        }
        temp=temp->next;
    }

 }
//---------------------------------------------------------------------------------
int getMaxLength( DistrictList D){
    DistrictList temp=D->next;
    int max=strlen(temp->name);
    while(temp!=NULL){
        if(strlen(temp->name)>max)
            max=strlen(temp->name);
        temp=temp->next;

    }
    return max;

}

//------------------------------------------------------------------------------
void minMaxTotalPopulation(DistrictList D){
//calaulate total population in Palestine
        DistrictList temp=D->next;
        int totalPopulation=0;
        while(temp!=NULL){
            totalPopulation+=temp->population;
            temp=temp->next;

        }
        printf("\nTotal population for Palestine =  %d",totalPopulation);
// calculate max town population:
        temp=D->next;
        int max=temp->town->next->population;
        char maxName[SIZE];
        strcpy(maxName,temp->town->next->name);
        char fi[SIZE]={'\0'};
        while(temp!=NULL){
            TownList T=temp->town;
            T=T->next;
            while(T!=NULL){
                if( (T->population)>max){
                     strcpy(maxName,fi);
                    max=T->population;
                    strcpy(maxName,T->name);
                    }
                T=T->next;
            }
           temp=temp->next;
        }
        printf("\nMax town population is: %s | %d",maxName,max);

// calculate min town population:
        temp=D->next;
        int min=temp->town->next->population;
        char minName[SIZE];
        strcpy(minName,temp->town->next->name);
        while(temp!=NULL){
            TownList T=temp->town;
            T=T->next;
            while(T!=NULL){
                if(min >T->population){
                    min=T->population;
                    strcpy(minName,T->name);
                }
                T=T->next;
            }
           temp=temp->next;
        }
        printf("\nMin town population is: %s | %d",minName,min);
}
//----------------------------------------------------------------------------------
void copyLists(DistrictList D, DistrictList Dcopy){
    DistrictList temp=D->next;
    while(temp!=NULL){
        TownList T=(temp->town)->next;
        while(T!=NULL){
            insertDistrictFromFile(Dcopy,temp->name,T->name,T->population);
            T=T->next;
        }
        temp=temp->next;
    }



}
//-----------------------------------------------------------------------------
void saveToFile(DistrictList D){
    FILE * output;
    output=fopen("sorted_districts.txt","w");

    DistrictList temp=D->next;
    if(temp==NULL){
        fprintf(output,"----No District insertion----\n");
    }
    while (temp!=NULL){
        if (temp->town != NULL) {
                if(temp->population==0)
                        fprintf(output,"%s District, No town inserted to this district\n", temp->name);
                else
                        fprintf(output,"%s District, Population= %d \n",temp->name,temp->population);
                TownList T=temp->town;
                T=T->next;
            while(T!=NULL){
                fprintf(output,"%s, %d\n",T->name,T->population);
                T=T->next;
                }
        }else {
            fprintf("%s District, No town inserted to this district\n", temp->name);
            }
        temp=temp->next;
    }


    fclose(output);

}
