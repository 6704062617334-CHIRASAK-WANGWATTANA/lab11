#include <stdio.h>
#include <stdlib.h>
#define NO_SCORE 5
#define NO_STD 10

typedef struct {
    char name[16];
    char surname[20];
    int score[NO_SCORE];
    float total;
} Student;

void readStudentData(Student *);
void findTotalScore(Student *);
float findAverage(Student);
void findLessThanTen(Student);

int main() {

    Student std[NO_STD];
    FILE *fp;
    int i;

    for(i=0;i<NO_STD;i++){
        printf("\nStudent %d\n", i+1);
        readStudentData(&std[i]);
    }

    fp = fopen(".\\lab11\\no2\\std10.dat","wb");

    if(fp==NULL){
        printf("Cannot open file\n");
        return 1;
    }

    fwrite(std,sizeof(Student),NO_STD,fp);
    fclose(fp);

    fp = fopen(".\\lab11\\no2\\std10.dat","rb");

    if(fp==NULL){
        printf("Cannot open file\n");
        return 1;
    }

    fread(std,sizeof(Student),NO_STD,fp);

    for(i=0;i<NO_STD;i++){

        printf("\n============================\n");
        printf("Name : %s %s\n",std[i].name,std[i].surname);

        findTotalScore(&std[i]);

        float avg = findAverage(std[i]);
        printf("Average score = %.2f\n",avg);

        findLessThanTen(std[i]);
    }

    return 0;
}

void readStudentData(Student *pStd){

    int i;

    printf("Enter name : ");
    scanf("%s",pStd->name);

    printf("Enter surname : ");
    scanf("%s",pStd->surname);

    for(i=0;i<NO_SCORE;i++){
        printf("Score %d : ",i+1);
        scanf("%d",&pStd->score[i]);
    }
}

void findTotalScore(Student *pStd){

    int i;

    pStd->total = 0;

    for(i=0;i<NO_SCORE;i++){
        pStd->total += pStd->score[i];
    }

    printf("Total score = %.2f\n",pStd->total);
}

float findAverage(Student s){

    return s.total / NO_SCORE;
}

void findLessThanTen(Student s){

    int i,count=0;

    printf("Score less than 10 : ");

    for(i=0;i<NO_SCORE;i++){
        if(s.score[i] < 10){
            printf("\nTest %d : %d",i+1,s.score[i]);
            count++;
        }
    }

    if(count==0){
        printf("None");
    }

    printf("\n");
}
