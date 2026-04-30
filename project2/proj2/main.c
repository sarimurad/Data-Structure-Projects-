//sari murad naji abdalgani
//1220982
//section numbers : 5

#include <stdio.h>
#include <stdlib.h>
#include<string.h>

#define SIZE_TXET 1000
#define SIZE_WORD 50
//for undo and redo
struct Stack;
typedef struct Stack* ptrStack;

struct Stack{
    char Token[SIZE_WORD];
    int operation;// remove or insert ( if -1 means delete , if 1 inseart
    int index; // place of remove or insert
    ptrStack next;
};
typedef ptrStack StackList;
//---------------------------------------------------------------------
// for queue
struct Queue;
typedef struct Queue* ptrQueue;

struct Queue{
    char word[SIZE_WORD];
    ptrQueue rear;
    ptrQueue front;
    ptrQueue next;
};
typedef ptrQueue QueueList;
//--------------------------------------------------------------------
//to check if data loaded or not
int load=0;
//---------------------------------------------------------------------
void menu();

StackList creatStackList();
void push(StackList S , char Word[SIZE_WORD],int charType,int charIndex);
void pop(StackList S);

QueueList createQueue();
void enqueue(QueueList Q, char Word[SIZE_WORD]);
void dequeue(QueueList Q);

void insertToText(char editText[SIZE_TXET],QueueList Q,StackList undoStack);
void insertAtFirst(char editText[SIZE_TXET], char newText[SIZE_WORD]);
void insertAtPosition(char editText[SIZE_TXET], char newText[SIZE_WORD],int index);
void insertAtLast(char editText[SIZE_TXET], char newText[SIZE_WORD]);

void deleteFromText(char editText[SIZE_TXET],StackList undoStack);
void deleteFromPosition(char editText[SIZE_TXET], char Word[SIZE_WORD],int charIndex);

void preformUndo(char editText[SIZE_TXET],StackList undoStack,StackList redoStack);

void preformRedo(char editText[SIZE_TXET],StackList undoStack,StackList redoStack);

void printUndoRedo(StackList undoStack,StackList redoStack);

void saveToFile(char editText[SIZE_TXET]);
void readFromFile(char loadedText[SIZE_TXET]);

//----------------------------------------------------------------------
int main()
{
    QueueList Q=createQueue();
    StackList undoStack=creatStackList();
    StackList redoStack=creatStackList();

    int number;//num of operation
     char loadedText[SIZE_TXET];//to save the loaded data without changes
     char editText[SIZE_TXET];//the text that I will edit at
     do{
            menu();
            printf("\nEnter the number of the operation from this list:");
            scanf("%d",&number);
            if(number<1||number>10){//check if the num exist in list
                printf("\n----Error: The number entered dose not exist in the list----\n");
                continue;
            }

            //in case 1
            if(number==1){
                if(load==1){
                    printf("----Text is already loaded----\n");
                    continue;
                }
                readFromFile(loadedText);
                strcpy(editText,loadedText);
                load=1;
            }

            if(load==1){
                switch (number){
                    case 2: printf("%s",loadedText);
                                break;
                    case 3: insertToText(editText,Q,undoStack);
                                break;
                    case 4: deleteFromText(editText,undoStack);
                                break;
                    case 5: preformUndo( editText, undoStack, redoStack);
                                break;
                    case 6: preformRedo(editText, undoStack,redoStack);
                                break;
                    case 7: printUndoRedo( undoStack,redoStack);
                                break;
                    case 8: saveToFile(editText);
                                break;
                    case 9: printf("\n%s",editText);
                                break;

                }
            }else printf("\n----please load Text from file----\n");//if the user insert any number before 1

     }while(number!=10);// to exit

    return 0;
}
//-----------------------------------------------------------------------
void menu(){
printf("\n----------------------------------------------------------------------\n");
printf("                     <<<<--Menu-->>>>                     \n");
printf("1. Load the input file which contains the initial text.\n");
printf("2. Print the loaded text.\n");
printf("3. Insert strings to the text.\n");
printf("4. Remove strings from the text. \n");
printf("5. Perform Undo operation.\n");
printf("6. Perform Redo operation.\n");
printf("7. Print the Undo Stack and the Redo stack. \n");
printf("8. Save the updated text to the output file. \n");
printf("9. Print the text. \n");
printf("10. Exit\n");
}
//-----------------------------------------------------------------------
StackList creatStackList(){
    StackList T= (StackList)malloc(sizeof(struct Stack));
    if(T==NULL){
        printf("----No Space----\n");
        return NULL;
    }else{
        T->next=NULL;
    }
    return T;
}
//-----------------------------------------------------------------------
void push(StackList S , char Word[SIZE_WORD],int charOperation,int charIndex){
    //the stack will push after head
    StackList newNode=(StackList)malloc(sizeof(struct Stack));
    if(newNode==NULL){
        printf("----No Spase----\n");
        return ;
    }else{
        strcpy(newNode->Token,Word);
        newNode->operation=charOperation;
        newNode->index=charIndex;
        newNode->next=S->next;
        S->next=newNode;
    }
}
//--------------------------------------------------------------------------
void pop(StackList S){
    if(S->next==NULL){
        return;
    }else{
        StackList temp= S->next;
        S->next=temp->next;
        free(temp);
        return;
    }
}
//------------------------------------------------------------------------
QueueList createQueue(){
    QueueList Q=(QueueList)malloc(sizeof(struct Queue));

    if(Q==NULL){
        printf("----No Space----\n");
        return NULL;
    }
       Q->next=NULL;

    return Q;
}
//------------------------------------------------------------------------
void enqueue(QueueList Q, char Word[SIZE_WORD]){

    QueueList newNode = (QueueList)malloc(sizeof(struct Queue));


     if(newNode==NULL){
        printf("----No Spase----\n");
        return;
    }
    strcpy(newNode->word,Word);

    if(Q->next==NULL){
        newNode->next=Q->next;
        Q->next=newNode;
        Q->front=newNode;
        Q->rear=newNode;
        return;
    }
    newNode->next=NULL;
    Q->rear->next=newNode;
    Q->rear=newNode;

}
//------------------------------------------------------------------------
void dequeue(QueueList Q){

    if(Q->next==NULL){
        return;
    }

    Q->next=Q->front->next;
    free(Q->front);
    Q->front=Q->next;

    return;

}
//-------------------------------------------------------------------------
void insertToText(char editText[SIZE_TXET],QueueList Q,StackList undoStack){
    printf("\nWrite the text do you want to insert: ");
    char line[150];
    line[150]='\0';
    fflush(stdin);
    scanf("%[^\n]s",line);

    char* pipe= strtok(line," ");
    while(pipe!=NULL){
            enqueue(Q,pipe);
            pipe= strtok(NULL," ");

    }

    while(Q->next!=NULL){
            insertAtLast(editText,Q->front->word);
            push(undoStack,Q->front->word,1,-1);
            dequeue(Q);
    }
    printf("\n----Done----");
}
//-------------------------------------------------------------------------
void insertAtFirst(char editText[SIZE_TXET], char newText[SIZE_WORD]){
    char temp[150]={NULL};
    strcpy(temp,newText);
    strcat(temp,editText);
    strcpy(editText,temp);
}
//------------------------------------------------------------------------
void insertAtPosition(char editText[SIZE_TXET], char newText[SIZE_WORD],int index){
    // index of text start from 1
    if(index==1){
        insertAtFirst(editText,newText);
        return;
    }
    if(index==-1){
        insertAtLast(editText,newText);
        return;
    }

    char temp[SIZE_TXET]={NULL};
    for(int i=0; i<=(index-2);i++){
        temp[i]=editText[i];
    }
    strcat(temp,newText);

    int length= strlen(temp);
    for(int i= index -1; i<strlen(editText);i++){
        temp[length]=editText[i];
        length++;
    }
    strcpy(editText,temp);

}
//------------------------------------------------------------------------
void insertAtLast(char editText[SIZE_TXET], char newText[50]){

    strcat(editText," ");
    strcat(editText ,newText);
}

//-------------------------------------------------------------------------
void deleteFromText(char editText[SIZE_TXET],StackList undoStack){
    printf("\nWrite the text do you want to delete: ");
    char line[150]={NULL};
    fflush(stdin);
    scanf("%[^\n]s",line);
    int length=strlen(line);

    char temp[SIZE_TXET]={NULL};
    char newText[SIZE_TXET]={NULL};
    int i;

    if(line[length-1]==' '){//to remove space at end of entered text
        line[length-1]='\0';
        length--;
    }
    if(line[0]==' '){//to remove space at begin of entered text
        for(int l=0; l<length-1;l++)
            temp[l]=line[1+l];
        strcpy(line,temp);
        temp[SIZE_TXET]=NULL;
        length--;
    }

    for( i =0;i<=(strlen(editText)-length);i++){//search at the same entered text from the original text
        int num=i;
        for(int index=0;index<length;index++){
            temp[index]=editText[num];
            num++;
        }
        if(strcmp(temp,line)==0){
            if( (num )!=strlen(editText )&&editText[num]!=' ' && editText[num]!='.' && editText[num]!=','){//will check if this word or part of word
                continue;
            }

             if(i!=0 &&editText[i-1]!=' ' && editText[i-1]!='.' && editText[i-1]!=','){//will check if this word or part of word
                continue;
            }
            int index;
            for( index=0;index<i;index++){
                newText[index]=editText[index];
            }

            for(int c=num;c<strlen(editText);c++,index++)
                newText[index]=editText[c];
            strcpy(editText,newText);
            push(undoStack,line,-1,(1+i));
            printf("\n----Done----");

            return;
        }
    }
    printf("\n----This string dose not exist----");
}
//-----------------------------------------------------------------------
void deleteFromPosition(char editText[SIZE_TXET],char Word[SIZE_WORD],int index){
  char newText[SIZE_TXET]={NULL};
    int i;
    if(index==-1){//if the word at last
        for( i=0;i<strlen(editText)-strlen(Word)-1;i++){// this "for" will copy every data before the word that's mean all the text after remove
            newText[i]=editText[i];
        }
        strcpy(editText,newText);
        return;
    }

    for( i=0;i<index-1;i++)//this "for" will copy every data before the word without it
        newText[i]=editText[i];

    int num=i+strlen(Word);

    for(int c=num;c<strlen(editText);c++,i++)//this "for" will copy every data after the word without it
        newText[i]=editText[c];

    strcpy(editText,newText);//to copy the new text after remove
}
//------------------------------------------------------------------------
void preformUndo(char editText[SIZE_TXET],StackList undoStack,StackList redoStack){
    if(undoStack->next==NULL){// if the undo stack is empty
        printf("\n----Undo Stack is Empty----\n");
        return;
    }
    if(undoStack->next->operation==-1){// if the operation remove
        insertAtPosition(editText,undoStack->next->Token,undoStack->next->index);
        push(redoStack,undoStack->next->Token,undoStack->next->operation,undoStack->next->index);
        pop(undoStack);
    }else if(undoStack->next->operation==1){// if the operation insert
        deleteFromPosition(editText,undoStack->next->Token,undoStack->next->index);
        push(redoStack,undoStack->next->Token,undoStack->next->operation,undoStack->next->index);
        pop(undoStack);
    }

    printf("\n----Done----");


}
//------------------------------------------------------------------------
void preformRedo(char editText[SIZE_TXET],StackList undoStack,StackList redoStack){
    if(redoStack->next==NULL){
        printf("\n----Redo Stack is Empty----\n");
        return;
    }
    if(redoStack->next->operation==-1){// if the operation remove
        deleteFromPosition(editText,redoStack->next->Token,redoStack->next->index);
        push(undoStack,redoStack->next->Token,redoStack->next->operation,redoStack->next->index);
        pop(redoStack);
    }else if(redoStack->next->operation==1){// if the operation insert
        insertAtPosition(editText,redoStack->next->Token,redoStack->next->index);
        push(undoStack,redoStack->next->Token,redoStack->next->operation,redoStack->next->index);
        pop(redoStack);
    }

    printf("\n----Done----");

}
//-------------------------------------------------------------------------
void printUndoRedo(StackList undoStack,StackList redoStack){
    StackList temp=creatStackList();// to save the data from undo and redo

    printf("\nNote: if the operaion is 1 that's mean insert and if -1 that's mean delete");
    printf("\n----The Undo Stack----");
    printf("\nToken\t Operation\t Index");
    //stack->next is the top of the stack
    while(undoStack->next!=NULL){
        printf("\n%s\t%d\t%d",undoStack->next->Token,undoStack->next->operation,undoStack->next->index);
        push(temp,undoStack->next->Token,undoStack->next->operation,undoStack->next->index);
        pop(undoStack);
    }
    while(temp->next!=NULL){
        push(undoStack,temp->next->Token,temp->next->operation,temp->next->index);
        pop(temp);
    }

    printf("\n*****************************************");
    printf("\n----The Redo Stack----");
    printf("\nToken\t Operation\t Index");
    while(redoStack->next!=NULL){
        printf("\n%s\t%d\t%d",redoStack->next->Token,redoStack->next->operation,redoStack->next->index);
        push(temp,redoStack->next->Token,redoStack->next->operation,redoStack->next->index);
        pop(redoStack);
    }

        while(temp->next!=NULL){
        push(redoStack,temp->next->Token,temp->next->operation,temp->next->index);
        pop(temp);
    }

}
//-------------------------------------------------------------------------
void saveToFile(char editText[SIZE_TXET]){
    FILE *file;
    file=fopen("output.txt","w");
    fprintf(file,"%s",editText);
    fclose(file);
    printf("\n----Done----");

}
//-------------------------------------------------------------------------
void readFromFile(char loadedText[SIZE_TXET]){
    FILE *file;
    file=fopen("input.txt","r");
    char c;
    int index=0;
    fgets(loadedText,SIZE_TXET,file);
    fclose(file);
}
