//sari murad naji abdalgani
//1220982
//section numbers : 5

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 50 //size of word

struct Tree;
typedef struct Tree* AVL_T;
struct Tree
{
    char word[SIZE];
    int frequency;
    AVL_T Left;
    AVL_T Right;
    int Height;
};
//------------------------
struct Hash;
typedef struct Hash* Hash_Table;
struct Hash
{
    char state;//state: "E" mean empty , "O" mean occupied , "D" mean deleted
    char word[SIZE];
    int frequency;
};

int HashSize=307;//prime number
//----------------------------------------------------------
int load=0;// to check load from file
int NumOfWord=0;// number of word that loaded
int creatTree=0;//to check creat tree
int creatHash=0;//to check creat Hash
//-----------------------------------------------------------
void menu();
int getHeight (AVL_T t);
int MAX (int x, int y);
AVL_T singleRotateLeft(AVL_T x) ;
AVL_T singleRotateRight(AVL_T y);
AVL_T doubleRotateLeft(AVL_T K3);
AVL_T doubleRotateRight(AVL_T K3);
AVL_T insertToTree (AVL_T t, char  Data[SIZE]);
void printInOrder(AVL_T t);
AVL_T deleteFromTree(AVL_T node,char Data[SIZE]);
AVL_T MaxFromLeft(AVL_T node);

void createHaseTable(Hash_Table Table[HashSize]);
void TraverseToInsert(AVL_T node,Hash_Table Table[HashSize]);
void insertToHash(Hash_Table Table[HashSize],char Data[SIZE],int freq);
void deleteFromHash(Hash_Table Table[HashSize],char Data[SIZE]);
void searchFromHash(Hash_Table Table[HashSize],char Data[SIZE]);
int hashPlace (char Data[SIZE],int i);
void reHash(Hash_Table Table[HashSize]);
void CountStatistics(Hash_Table Table[HashSize]);


void loadData(char arr[1000][SIZE]);
//-----------------------------------------------------------
int main()
{
    AVL_T AVL = NULL;
    Hash_Table Table[HashSize];
    char arr[1000][SIZE]={{NULL}};
    int number;
    char Data[SIZE]={NULL};

    do{
        menu();
            printf("\nEnter the number of the operation from this list:");
            scanf("%d",&number);
            if(number<1||number>11){//check if the num exist in list
                printf("\n----Error: The number entered dose not exist in the list----\n");
                continue;
            }

            //in case 1
            if(number==1){
                if(load==1){
                    printf("----Text is already loaded----\n");
                    continue;
                }
                loadData(arr);
                load=1;
            }


            if(load==1){
                switch (number){
                    case 2: creatTree=1;
                                    //AVL_T AVL = NULL;
                                    for(int i=0; i<NumOfWord;i++){// insert all data from array to  AVL tree
                                            AVL=insertToTree(AVL,arr[i]);
                                    }
                                break;
                    case 3: if(creatTree==0){// check if tree does not creat
                                        printf("\n----please do opreation 2----\n");
                                        break;
                                    }
                                    printf("\nEnter the word you want to add:");
                                    scanf("%s",Data);
                                    nameFormate(Data);// remove none alphapatical word
                                    AVL=insertToTree(AVL,Data);
                                break;
                    case 4:  if(creatTree==0){
                                        printf("\n----please do opreation 2----\n");
                                        break;
                                    }
                                    printf("\nEnter the word you want to delete:");
                                    scanf("%s",Data);
                                    nameFormate(Data);
                                    AVL=deleteFromTree(AVL,Data);
                                break;
                    case 5: if(creatTree==0){
                                        printf("\n----please do opreation 2----\n");
                                        break;
                                    }
                                    printf("word\t\tfrequncy\n");
                                    printf("-------\t\t-----------\n");
                                    printInOrder(AVL);
                                break;
                    case 6:  if(creatTree==0){
                                        printf("\n----please do opreation 2----\n");
                                        break;
                                    }
                                    creatHash=1;
                                    createHaseTable(Table);// creat hash table and make all state index in the array is empty
                                    TraverseToInsert(AVL,Table);//insert from tree to hash
                                break;
                    case 7:  if(creatTree==0||creatHash==0){
                                        printf("\n----please do opreation 2 and 6----\n");
                                        break;
                                    }
                                    printf("\nEnter the word you want to add:");
                                    scanf("%s",Data);
                                    nameFormate(Data);
                                    insertToHash(Table,Data,1);// insert frequncy 1
                                break;
                    case 8: if(creatTree==0||creatHash==0){
                                        printf("\n----please do opreation 2 and 6----\n");
                                        break;
                                    }
                                    printf("\nEnter the word you want to delete:");
                                    scanf("%s",Data);
                                    nameFormate(Data);
                                    deleteFromHash(Table,Data);
                                break;
                    case 9:if(creatTree==0||creatHash==0){
                                        printf("\n----please do opreation 2 and 6----\n");
                                        break;
                                    }
                                    printf("\nEnter the word you want to search:");
                                    scanf("%s",Data);
                                    nameFormate(Data);
                                    searchFromHash(Table,Data);
                                break;
                    case 10:if(creatTree==0||creatHash==0){
                                        printf("\n----please do opreation 2 and 6----\n");
                                        break;
                                    }
                                    CountStatistics(Table);
                                break;

                }
            }else printf("\n----please load Text from file----\n");//if the user insert any number before 1

    }while(number!=11);
    return 0;
}
//-----------------------------------------------------------
void menu( ){
    printf("\n----------------------------------------------------------------------\n");
    printf("\t\t<<<<----Menu---->>>>\n\n");
    printf("1. Load data from the file.\n");
    printf("2. Create the AVL tree.\n");
    printf("3. Insert a word to the AVL tree.\n");
    printf("4. Delete a word from the AVL tree.\n");
    printf("5. Print the words as sorted in the AVL tree.\n");
    printf("6. Create the Hash Table.\n");
    printf("7. Insert a word to the Hash table.\n");
    printf("8. Delete a word from the hash table.\n");
    printf("9. Search for a word in the hash table and print its frequency.\n");
    printf("10. Print words statistics.\n");
    printf("11. Exit the application.\n");
}
//--------------------------------------------------------
int getHeight (AVL_T node){
    if(node==NULL)
        return -1;
    else
        return node->Height;
}
//--------------------------------------------------------
//return max value between x and y
int MAX (int x, int y){
    if(x>y)
        return x;
    else
        return y;
}
//--------------------------------------------------------
//make single rotate between x and right of x
AVL_T singleRotateLeft(AVL_T x) {
    AVL_T y;
    y              = x->Right;
    x->Right  = y->Left;
    y->Left = x;

    //calculate new height
    x->Height = 1 + MAX(getHeight(x->Left) , getHeight(x->Right));
    y->Height = 1 + MAX(getHeight(x) , getHeight(y->Right));

    return y;
}
//--------------------------------------------------------
//make single rotate between y and left of y
AVL_T singleRotateRight(AVL_T y) {
    AVL_T x;
    x        = y->Left;
    y->Left  = x->Right;
    x->Right = y;
    //calculate new height
    y->Height = 1 + MAX(getHeight(y->Right) , getHeight(y->Left));
    x->Height = 1 + MAX(getHeight(y) , getHeight(x->Left));

    return x;
}
//--------------------------------------------------------
// double left rotate is tow single rotate
AVL_T doubleRotateLeft(AVL_T K3) {
    //first the left rotate
    K3->Left  = singleRotateLeft(K3->Left);
    // then the right rotate
    return singleRotateRight(K3);
}
//-------------------------------------------------------
// double right rotate is tow single rotate
AVL_T doubleRotateRight(AVL_T K3) {
    //first the right rotate
    K3->Right  = singleRotateRight(K3->Right);
    // then the left rotate
    return singleRotateLeft(K3);
}
//------------------------------------------------------
AVL_T insertToTree (AVL_T node, char Data[SIZE] ){
    if(node==NULL){ // when the node reach NULL that mean it will insert here
        node=malloc(sizeof (struct Tree));
       strcpy(node->word,Data);
        node->Height=0;
        node->frequency=1;
        node->Left=NULL;
         node->Right=NULL;

    }
    // if strcmp of the word and data was less than 0
    //that's mean it will insert at left of the node
    else if(strcmp(Data,node->word)<0){
        node->Left=insertToTree(node->Left,Data);
        //if the hight equle or more than 2 thats mean the tree is not balanced
        if(getHeight(node->Left) - getHeight(node->Right) >= 2){
            //if tree not balanced it need to make some rotate
            if(strcmp(Data, node->Left->word)<0)
                // if the data was inserted at left of left node
                //the aplication will make single right rotate
                node=singleRotateRight(node);
            else
                // if at right of left node will make double left rotate
                node=doubleRotateLeft(node);
        }

    }
    // if strcmp of the word and data was more than 0
    //that's mean it will insert at right of the node
    else if(strcmp(Data,node->word)>0){
        node->Right = insertToTree(node->Right , Data);
        if(getHeight(node->Right) - getHeight(node->Left) >= 2){
            //if tree not balanced it need to make some rotate
            if(strcmp(Data, node->Right->word)>0)
                // if the data was inserted at right of right node
                //the aplication will make single left rotate
                node=singleRotateLeft(node);
            else
                // if at left of right node will make double right rotate
                node=doubleRotateRight(node);
        }
    }
    // if strcmp of the word and data was equal 0
    //that's mean the node was inserted
    else if(strcmp(Data,node->word)==0){
        // if the node exist I will increment the frequncy
        (node->frequency)++;
        return;
    }

    // calculate new hight for nods
    node->Height = 1 + MAX(getHeight(node->Right) , getHeight(node->Left));
    return node;
}
//------------------------------------------------------------------
AVL_T deleteFromTree(AVL_T node,char Data[SIZE]){
    if(node== NULL){// when the node reach NULL that mean the word does not exist
        printf("\n----Word does not exist----\n");
        return;
    }
    // if strcmp of the word and data was less than 0
    //that's mean it will search to delete at left of the node
    if(strcmp(Data,node)<0){
        node->Left=deleteFromTree(node->Left,Data);
        if(getHeight(node->Right) - getHeight(node->Left) >= 2){
                 //if tree not balanced it need to make some rotate
            if(getHeight(node->Right->Right)>=getHeight(node->Right->Left))
                node=singleRotateLeft(node);
            else
                node=doubleRotateRight(node);
        }
    }
    // if strcmp of the word and data was more than 0
    //that's mean it will search to delete at right of the node
    else if(strcmp(Data,node)>0){
        node->Right=deleteFromTree(node->Right,Data);
        if(getHeight(node->Left) - getHeight(node->Right) >= 2){
                 //if tree not balanced it need to make some rotate
            if(getHeight(node->Left->Right)<getHeight(node->Left->Left))
                node=singleRotateRight(node);
            else
                node=doubleRotateLeft(node);
        }
    }
    // if strcmp of the word and data was equal  0
    //that's mean we reach the node
    else{
        if(node->Left!=NULL&&node->Right!=NULL){//if the node have 2 child
            AVL_T temp=MaxFromLeft(node->Left);
            strcpy(node->word,temp->word);
            node->frequency=temp->frequency;
            node->Left=deleteFromTree(node->Left,temp->word);
        }else if(node->Left!=NULL){//if the node have one child at right
            AVL_T temp=node->Left;
            free(node);
            node=temp;
        }else if(node->Right!=NULL){//if the node have one child at left
            AVL_T temp=node->Right;
            free(node);
            node=temp;
        }else{// if the node is leaf node
            free(node);
            return NULL;
        }
    }

    node->Height = 1 + MAX(getHeight(node->Right) , getHeight(node->Left));
    return node;
}
//-------------------------------------------------------------------
// return node have max value
AVL_T MaxFromLeft(AVL_T node){
    AVL_T temp=node;
    if(temp->Right!=NULL)
        temp=temp->Right;
    return temp;
}
//-------------------------------------------------------------------
//print the words in order
void printInOrder(AVL_T node){
    if(node!= NULL){
       printInOrder(node->Left);
       printf("%s\t %9d\n",node->word,node->frequency);
       printInOrder(node->Right);
    }
}
//-----------------------------------------------------------------
void createHaseTable(Hash_Table Table[HashSize]){
    //give all index in array initial value
        for(int i =0; i<HashSize;i++){
            Table[i]=malloc(sizeof(struct Hash));
            Table[i]->state='E';
            Table[i]->word[SIZE]=NULL;
        }
}
//----------------------------------------------------------------------
void TraverseToInsert(AVL_T node,Hash_Table Table[HashSize]){
    if(node!= NULL){
       TraverseToInsert(node->Left,Table);
       insertToHash(Table,node->word,node->frequency);
       TraverseToInsert(node->Right,Table);
    }
}
//-----------------------------------------------------------------------
void insertToHash(Hash_Table Table[HashSize],char Data[SIZE],int freq){
    int i=0;
    int place=hashPlace(Data,i);//return index of the Data
    i++;
    //lines below check if the place is Occopied and make new hey(index)
    while(Table[place]->state=='O'&&strcmp(Data,Table[place]->word)!=0&&i<HashSize){
        place=hashPlace(Data,i);
        i++;
    }

    if(Table[place]->state=='E'||Table[place]->state=='D'){
        Table[place]->frequency=freq;
        strcpy(Table[place]->word,Data);
        Table[place]->state='O';
    }
    //if the place Occopied the frequency will incriment
    else{
        Table[place]->frequency++;
    }

    //now after insert will check if the table need rehash or not
    checkRehash(Table);
}
//-----------------------------------------------------------------------
void deleteFromHash(Hash_Table Table[HashSize],char Data[SIZE]){
    int i=0;
    int place=hashPlace(Data,i);
    i++;
    //lines below check if the place is Occopied or deleted and make new hey(index) to find the word
     while((Table[place]->state=='O'||Table[place]->state=='D') && strcmp(Data,Table[place]->word)!=0 && i<HashSize){
        place=hashPlace(Data,i);
        i++;
    }
    if(Table[place]->state=='D'||Table[place]->state=='E')
        printf("\n----Word does not exist----\n");
    else
        Table[place]->state='D';
}
//-----------------------------------------------------------------------
void searchFromHash(Hash_Table Table[HashSize],char Data[SIZE]){
    int i=0;
    int place=hashPlace(Data,i);
    i++;
     while((Table[place]->state=='O'||Table[place]->state=='D') && strcmp(Data,Table[place]->word)!=0 && i<HashSize){
        place=hashPlace(Data,i);
        i++;
    }
    if(Table[place]->state=='D'||Table[place]->state=='E')
        printf("\n----Word does not exist----\n");
    else
        printf("%s \t%d",Table[place]->word,Table[place]->frequency);
}
//-----------------------------------------------------------------------
int hashPlace ( char Data[SIZE],int D){
    unsigned int hash_val = 0;
    for(int i=0;i<strlen(Data);i++)
        hash_val = (hash_val << 5 ) + Data[i];
    if( hash_val < 0 )
        hash_val += HashSize;
    hash_val %= HashSize;
    hash_val=(hash_val+(D*D))%HashSize;
    return  hash_val ;
}
//-----------------------------------------------------------------------
void CountStatistics(Hash_Table Table[HashSize]){
    int totalUniqueWord=0;
    int numOfMostFreq=0;
    int Freq=0;
    int userFreq;
    printf("\n insert number of frequncy to display the word more than this frequncy: ");
    scanf("%d",&userFreq);

    for (int i=0;i<HashSize;i++){
        if(Table[i]->state=='O'&&Table[i]->frequency==1)
            totalUniqueWord++;

        if(Table[i]->frequency > Freq&&Table[i]->state=='O')
            Freq=Table[i]->frequency;
    }

    if(Freq==0){
        printf("'\n--- The Hash Table is empty----\n");
        return;
    }
    printf("\n----------------------------------------------------------------------\n");
    printf("\n1. Total number of unique words: %d \n",totalUniqueWord);
    printf("\n2. The most frequncy is  %d and the word/s is :\n",Freq);

     for (int i=0;i<HashSize;i++){
        if(Table[i]->state=='O'&&Table[i]->frequency==Freq){
            numOfMostFreq++;
            printf("\n\t%d.  %s \t %d",numOfMostFreq,Table[i]->word,i);
        }
    }

    numOfMostFreq=0;
    printf("\n\n3. The word/s have frequncy bigger than %d is :\n",userFreq);

     for (int i=0;i<HashSize;i++){
        if(Table[i]->state=='O'&&Table[i]->frequency>userFreq){
            numOfMostFreq++;
            printf("\n\t%d.  %s \t%d",numOfMostFreq,Table[i]->word,i);
        }
    }

}
//----------------------------------------------------------------------
void checkRehash(Hash_Table Table[HashSize]){
    double numOfElement=0.0;
    for(int i=0;i<HashSize;i++){
        if(Table[i]->state=='O')
            numOfElement++;
    }

    double lamda=(numOfElement/HashSize);
    if(lamda>=0.65)
        reHash(Table);
    else
        return;
}
//-----------------------------------------------------------------------
void reHash(Hash_Table Table[HashSize]){
    int oldSize=HashSize;
    HashSize=getPrime();
    Hash_Table newTable[HashSize];
    createHaseTable(newTable);
    for(int i=0;i<oldSize;i++){
        if(Table[i]->state=='O')
            insertToHash(newTable,Table[i]->word,Table[i]->frequency);
    }
    createHaseTable(Table);
    for(int i=0;i<HashSize;i++){
        if(newTable[i]->state=='O')
            Table[i]->state='O';
            Table[i]->frequency=newTable[i]->frequency;
            strcpy(Table[i]->word,newTable[i]->word);
    }

}
//-----------------------------------------------------------------------
int getPrime(){
    int num=(HashSize*2)+1;
    for(;num;num++){
        int check=0;
        for (int i = 2; i * i <= num; i++) {
            if (num % i == 0) {
                check=1;
            break;
            }
        }
        if(check==1)
            continue;
        else
            break;
    }

    return num;
}
//-----------------------------------------------------------------------
void loadData(char arr[1000][SIZE]){
    FILE *file;
    file=fopen("input.txt","r");
    char line[200]={NULL};
    while(fgets(line,sizeof(line),file)){
            char* pipe= strtok(line," ");
            while(pipe!=NULL){
                strcpy(arr[NumOfWord],pipe);
                pipe= strtok(NULL," ");
                NumOfWord++;

            }
    }
    fclose(file);

    // to make all words in lower case and remove none alphabetical characters
    for(int i=0 ; i<NumOfWord;i++){
            nameFormate(arr[i]);
    }
}
//----------------------------------------------------------------------
void nameFormate(char arr[SIZE]){
     char formatedWord[SIZE]={NULL};//to remove none alphabetical characters
        int Count=0;//counter for "formatedWord" variable
        for(int place=0;place<strlen(arr);place++){
            if((arr[place]>='A'&&arr[place]<='Z')|| (arr[place]>='a'&&arr[place]<='z')){
                formatedWord[Count]=arr[place];
                Count++;
            }
        }

        strcpy(arr,formatedWord);//copy new word without none alphabetical characters

        for(int place=0;place<strlen(arr);place++){// to make all words in lower case
            if(arr[place]>='A'&&arr[place]<='Z')
                arr[place]=arr[place]+32;
        }

}
