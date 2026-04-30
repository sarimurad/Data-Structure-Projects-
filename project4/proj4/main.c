//sari murad naji abdalgani
//1220982
//section numbers : 5


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MaxBuilding 200
#define MaxLengh    50

#define Infinity 100000000
//--------------------------------------------------------
//struct for building
struct Graph;
typedef struct Graph* MatGraph;
struct Graph{
    char buildings[MaxBuilding][MaxLengh];
    int Destance[MaxBuilding][MaxBuilding];
    int number;
};
//----------------------------------------------------
//structs to fined short path
struct buildNode;
typedef  struct buildNode* Buildings;
struct buildNode{
    char building[MaxLengh];
    int distance;
};

struct Heap;
typedef struct Heap* MinHeap;
struct Heap{
    struct buildNode* heapArray[MaxBuilding];
};


struct dijk;
typedef struct dijk* dijkstraTable;
struct dijk{
    char building[MaxLengh];
    int Know;
    int distance;
    int path;
};
//----------------------------------------------------------
//structs to insert courses
struct courseGraph;
typedef struct courseGraph* adjGraph;
struct courseGraph{
    int numberOfCourse;
    struct List*  ListOfCourses;
};

struct List;
typedef struct List* GraphList;
struct List{
    char course[MaxLengh];
    int degree;
    struct List* next;
    struct  requiresList* requireCourses;
};

struct requiresList;
typedef struct requiresList* requires;
struct requiresList{
    char requierCourse[MaxLengh];
    struct requiresList* next;
};

//------------------------------------------------------------------

int laod=0;
int index;
int dijkstra=0;
int topo=0;
char source[MaxLengh];
char destination[MaxLengh];
//-------------------------------------------------------------
void insertBuilding(MatGraph map ,char Building[MaxLengh]);
void printGraph(adjGraph courses);

GraphList insertCourse(adjGraph courses,char course[MaxLengh]);
void degreeMinusOne(adjGraph courses,char Data[MaxLengh]);
void ToplogicalSort(adjGraph  courses,char sortedCourses[][MaxLengh]);
GraphList finedDegreeZero(adjGraph courses);

void swapHeap(MinHeap min,int fpos, int spos);
Buildings deleteFromHeap(MinHeap min);
//---------------------------------------------------------
int main()
{
    MatGraph map=malloc(sizeof(struct Graph ));

    map->number=-1;
    //make all distance equal infinity
    for(int i=0;i<MaxBuilding;i++){
        for(int j=0;j<MaxBuilding;j++){
            map->Destance[i][j]=Infinity;
        }
    }

    adjGraph courses=malloc(sizeof(struct courseGraph));
    courses->numberOfCourse=0;
    courses->ListOfCourses=malloc(sizeof(struct List));
    courses->ListOfCourses->next=NULL;
    char sortedCourses[courses->numberOfCourse][MaxLengh];

    int *arrPath;
    int i;
    int distance;
    int number;

    do{
        menu();
        printf("\nEnter the number of the operation from this list:");
        scanf("%d",&number);
        printf("\n");
        if(number>=1&&number<=6){
            if(number==1){

                if(laod==0)
                    loadDataFiles( map,courses);
                laod=1;
                }
            if(laod!=0){

                switch (number)
                {
                    case 2: printf("Insert the Source: ");
                                    scanf("%s",source);
                                    printf("Insert the Destination: ");
                                    scanf("%s",destination);
                                    if(checkExist(map,source)==-1){
                                        printf("----Error: source dose not exist----\n");
                                        continue;
                                    }

                                    if(checkExist(map,destination)==-1){
                                        printf("----Error: destination dose not exist----\n");
                                        continue;
                                    }
                                    for( i =0; i<courses->numberOfCourse;i++){
                                            arrPath[i]=-1;
                                    }
                                distance=dijkstraShort(map,source,destination,arrPath);
                                if(distance==-1){
                                        printf("----No Path ----\n");
                                        continue;
                                }
                                dijkstra=1;
                        break;
                    case 3:if(dijkstra==0){
                                    printf("----Error: please do option 2----\n");
                                    continue;
                                    }
                                    if(distance==-1){
                                        printf("----No Path ----\n");
                                        continue;
                                }

                                    for( i =0; arrPath[i]!=-1;i++){
                                    }
                                    printf("Path:  ");
                                    printf(" %s ->",source);
                                    for( i=i-1; i>0;i--){
                                        printf(" %s ->",map->buildings[arrPath[i]]);
                                    }
                                    printf(" %s\n",destination);
                                    printf("Total Distance = %d",distance);
                        break;
                    case 4:ToplogicalSort(courses,sortedCourses);
                                    topo=1;
                        break;
                    case 5:  if(topo==0){
                                        printf("----Error: please do option 4----\n");
                                    continue;
                                    }
                                    for(int i=0;i<courses->numberOfCourse;i++)
                                        printf("%s\n",sortedCourses[i]);
                        break;
                }

            }else if(number==6){
                    break;
            }else
                printf("\n----please load Data from files----\n\n");

        }else
            printf("\n---Error: The number entered dose not exist in the list---\n");


    }while(number!=6);
}
//-------------------------------------------------------------------
void menu( ){
    printf("\n----------------------------------------------------------------------\n");
    printf("\t\t<<<<----Menu---->>>>\n\n");
    printf("1. Load the two files..\n");
    printf("2. Calculate the shortest distance between two buildings.\n");
    printf("3. Print the shortest route between two buildings and the total distance.\n");
    printf("4. Sort the courses using the topological sort\n");
    printf("5. Print the sorted courses.\n");
    printf("6. Exit.\n");
}
//-------------------------------------------------------------------------
void insertBuilding(MatGraph map ,char Building[MaxLengh]){
    //insert new building
    map->number++;
    strcpy(map->buildings[map->number],Building);
}
//---------------------------------------------------------------------------
void insertDistanceTowBuilding(MatGraph map,int source,int distenation,int distance){
    map->Destance[source][distenation]=distance;
}
//--------------------------------------------------------------------------
int checkExist(MatGraph map,char Building[MaxLengh]){
    //check if building is exist or not and return index of building if exist
    for(int i=0;i<= map->number;i++)
        if(strcmp(map->buildings[i],Building)==0)
            return i;
    return -1;
}
//--------------------------------------------------------------------------
int parent(int pos){
    return (pos/2);
}
//---------------------------------------------------------------------------
int leftChild(int pos){
    return (2*pos);
}
//---------------------------------------------------------------------------
int rightChild(int pos){
    return (2*pos+1);
}
//---------------------------------------------------------------------------
int isLeaf(int pos){
    if(pos>(index/2)&&pos<=index)
        return 1;
    return 0;
}
//--------------------------------------------------------------------------
void swapHeap(MinHeap min,int fpos, int spos){
    Buildings temp=malloc(sizeof(struct buildNode));

    temp->distance=min->heapArray[fpos]->distance;
    strcpy(temp->building,min->heapArray[fpos]->building);


    min->heapArray[fpos]->distance=min->heapArray[spos]->distance;
    strcpy(min->heapArray[fpos]->building,min->heapArray[spos]->building);

    min->heapArray[spos]->distance=temp->distance;
    strcpy(min->heapArray[spos]->building,temp->building);
}
//---------------------------------------------------------------------------
void insertHeap(MinHeap min,char build[MaxLengh],int distance){

    min->heapArray[++index]=malloc(sizeof(struct buildNode));

    min->heapArray[index]->distance=distance;
    strcpy(min->heapArray[index]->building,build);
    int current=index;

    if(index==1)
        return;

    while(min->heapArray[current]->distance < min->heapArray[parent(current)]->distance){
        swapHeap(min,current,parent(current));
        current=parent(current);
    }
}
//--------------------------------------------------------------------------
void minHeapify(MinHeap min, int pos){
    if(!isLeaf(pos)){
        if(min->heapArray[pos]->distance > min->heapArray[leftChild(pos)]->distance || min->heapArray[pos]->distance > min->heapArray[rightChild(pos)]->distance){
                        if(min->heapArray[leftChild(pos)]->distance < min->heapArray[rightChild(pos)]->distance){
                            swapHeap(min,pos,leftChild(pos));
                            minHeapify(min,leftChild(pos));
                        }else{
                            swapHeap(min,pos,rightChild(pos));
                            minHeapify(min,rightChild(pos));
                        }
                    }
    }
}
//--------------------------------------------------------------------------
Buildings deleteFromHeap(MinHeap min){
    Buildings temp=malloc(sizeof(struct buildNode));
    if(min->heapArray[1]->building==NULL){
        printf("----Error----\n");
        return;
    }

    strcpy(temp->building,min->heapArray[1]->building);
    temp->distance=min->heapArray[1]->distance;

    strcpy(min->heapArray[1]->building,min->heapArray[index]->building);
    min->heapArray[1]->distance=min->heapArray[index]->distance;

    free(min->heapArray[index]);
    index--;
    if(index>1)
        minHeapify(min,1);
    return temp;
}
//---------------------------------------------------------------------------
int dijkstraShort(MatGraph map,char source[MaxLengh],char destenation[MaxLengh],int arrPath[]){
    //make table for dijkstra
    dijkstraTable Table[1+map->number];

    for(int i=0;i<=map->number;i++){
        Table[i]=malloc(sizeof(struct dijk));
        strcpy(Table[i]->building,map->buildings[i]);
        Table[i]->Know=0;// make all building unKnow (Fulse)
        Table[i]->path=Infinity;//the path take index in table
        if(strcmp(Table[i]->building,source)==0){
            Table[i]->distance=0;// the source take distance 0
            continue;
        }
        Table[i]->distance=Infinity;// other building take distance infinity
    }

    MinHeap min=malloc(sizeof(struct Heap));
    //insert source to heap
    insertHeap(min,source,0);

    while(index>0){
        Buildings temp=deleteFromHeap(min);
        int placeOfSource =checkExist(map,temp->building);
        for(int i=0;i<=map->number;i++){
            if(Table[i]->Know==1)
                    continue;
            if(map->Destance[placeOfSource][i]<Infinity){
                if(Table[i]->distance>(temp->distance)+map->Destance[placeOfSource][i]){
                    Table[i]->distance=(temp->distance)+map->Destance[placeOfSource][i];
                    Table[i]->path=placeOfSource;
                    insertHeap(min,Table[i]->building,Table[i]->distance);
                }
            }
        }
        Table[placeOfSource]->Know=1;// make building Know
    }

    int disIndex=checkExist(map,destenation);
    if(Table[disIndex]->path==Infinity)
        return -1;// if no path return -1

    int i=0;
    while(Table[disIndex]->path!=Infinity){
        arrPath[i]=disIndex;
        i++;
        disIndex=Table[disIndex]->path;//copy path
    }


    disIndex=checkExist(map,destenation);
    return Table[disIndex]->distance;//return distance
}
//------------------------------------------------------------------------------
void ToplogicalSort(adjGraph  courses,char sortedCourses[courses->numberOfCourse][MaxLengh]){
    int arr[courses->numberOfCourse];

    GraphList temp=courses->ListOfCourses->next;
    //save the degree of courses
    for(int i=0;i<courses->numberOfCourse;i++){
        arr[i]=temp->degree;
        temp=temp->next;
        }
    //sorted the courses
    for(int i=0;i<courses->numberOfCourse;i++){
        temp= finedDegreeZero(courses);
        if(temp==NULL){
            printf("----Error: the graph has cycle----\n");
            return;
        }
        strcpy(sortedCourses[i],temp->course);
        degreeMinusOne(courses,temp->course);
        temp->degree--;

    }

    temp=courses->ListOfCourses->next;

    //return the value of degree
    for(int i=0;i<courses->numberOfCourse;i++){
        temp->degree=arr[i];
        temp=temp->next;
        }
        for(int i=0;i<courses->numberOfCourse;i++)
                                        printf("%s\n",sortedCourses[i]);

}
//-----------------------------------------------------------------------------
GraphList finedDegreeZero(adjGraph courses){
    GraphList temp=courses->ListOfCourses->next;
    while(temp!=NULL){
        if(temp->degree==0){
            return temp;
        }
        temp=temp->next;
    }
    return NULL;
}
//---------------------------------------------------------------------------
void degreeMinusOne(adjGraph courses,char Data[MaxLengh]){
    GraphList temp=courses->ListOfCourses->next;
    while(temp!=NULL){
        requires R=temp->requireCourses->next;
        while(R!=NULL){
            if(strcmp(R->requierCourse,Data)==0){
                temp->degree--;
            }
            R=R->next;
        }
        temp=temp->next;
    }
}
//----------------------------------------------------------------------------
GraphList insertCourse(adjGraph courses,char course[MaxLengh]){
    GraphList newNode=malloc(sizeof(struct List));
    newNode->requireCourses=NULL;
    strcpy(newNode->course,course);
    GraphList temp=courses->ListOfCourses;
    while(temp->next!=NULL)
        temp=temp->next;
    temp->next=newNode;
    newNode->next=NULL;
    courses->numberOfCourse++;
    return newNode;

}
//----------------------------------------------------------------------------
void loadDataFiles(MatGraph map, adjGraph courses){
    FILE *file;
    char source[MaxLengh];
    char distenation[MaxLengh];
    int population;
    file=fopen("input_buildings.txt","r");
    char line[150]={'\0'};
    while(fgets(line,sizeof(line),file)){
        int length = strlen(line);
        if(length!=1){
            char* pipe= strtok(line,"#");
            if(checkExist(map,pipe)==-1)
                insertBuilding(map,pipe);
            strcpy(source,pipe);
            pipe= strtok(NULL,"#");
            if(checkExist(map,pipe)==-1)
                insertBuilding(map,pipe);
            strcpy(distenation,pipe);

            pipe= strtok(NULL,"#");
            insertDistanceTowBuilding(map,checkExist(map,source),checkExist(map,distenation),atoi(pipe));

        }
    }
    fclose(file);

    FILE *coursesFile;
    coursesFile=fopen("input_courses.txt","r");
    while(fgets(line,sizeof(line),file)){
        int length = strlen(line);
        if(length!=0){
            char* pipe= strtok(line,"#");
            nameFormate(pipe);
            GraphList temp=insertCourse(courses,pipe);
            pipe= strtok(NULL,"#");
            temp->degree=0;
            temp->requireCourses=malloc(sizeof(struct requiresList));
            requires R=temp->requireCourses;
            R->next=NULL;
            while (pipe!=NULL){
                    nameFormate(pipe);
                    temp->degree++;
                    requires newNode=malloc(sizeof(struct requiresList));
                    newNode->next=NULL;
                    strcpy(newNode->requierCourse,pipe);
                    R->next=newNode;
                    R=R->next;
                    pipe= strtok(NULL,"#");
            }
        }
    }
    fclose(coursesFile);



}
//----------------------------------------------------------------------------
void nameFormate(char arr[MaxLengh]){
     char formatedWord[MaxLengh]={NULL};//to remove none alphabetical characters
        int Count=0;//counter for "formatedWord" variable
        for(int place=0;place<strlen(arr);place++){
            if((arr[place]>='A'&&arr[place]<='Z')|| (arr[place]>='a'&&arr[place]<='z')||(arr[place]>='0'&&arr[place]<='9')){
                formatedWord[Count]=arr[place];
                Count++;
            }
        }

        strcpy(arr,formatedWord);//copy new word without none alphabetical characters


}
