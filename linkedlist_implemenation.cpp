#include<stdio.h>
#include<stdlib.h>
struct node{
int data;
struct node* next;

}*head=NULL;

struct node* create(int data){
struct node* temp;
temp=(struct node*)malloc(sizeof(struct node));
if(temp==NULL){
    printf("memory allocation failed");
    exit(1);
}
temp->data=data;
temp->next=NULL;
return temp;
}

void insert_atbegin(int data){
struct node* var=create( data);
var->next=head;
var=head;
}


void insert_atend(int data){
struct node* var=create(data);
struct node* temp=head;
if(head==NULL){

    head=var;
    return;
}
else if(temp->next!=NULL){
    temp=temp->next;
}
temp->next=var;
temp=var;
return;
}

void insert_at_pos(int data,int pos){
    if(pos<1){
        printf("invalid position");
        return ;
    }
    if(pos==1){
        insert_atbegin(data);
    }
    struct node* var=head;
    struct node* temp=create(data);
int Count=0;
while( var && Count+1!=pos){
    Count++;
    var=var->next;

}
var->next=temp->next;
var=temp;

}
int Count(){
struct node* temp=head;
int size=0;
while(temp){
    temp=temp->next;
    size++;
}
return size;

}


void display(){
    struct node* var=head;
      if (var == NULL) {
        printf("List is empty\n");
        return;
    }

while(var){

    printf("%d->",var->data);
    var=var->next;
}
printf("NULL");
}


int main(){


int data,pos,ch;
while(1){
printf("1.insert at begin 2.insert at end 3.insert at pos 4.count 5.display 6.exit\n");
printf("\n enter choice: ");
scanf("%d",&ch);
switch(ch){
case 1:
    printf("enter value to be inserted");
    scanf("%d",&data);
    insert_atbegin(data);
    break;
case 2:
     printf("enter value to be inserted");
    scanf("%d",&data);
    insert_atend(data);
    break;
    case 3:
     printf("enter value and position to be inserted");
    scanf("%d %d",&data,&pos);
    insert_at_pos(data,pos);
    break;

    case 4:
    printf("%d",Count());
    break;

    case 5:
        display();
        break;

    case 6:
        return 0;


}

}

return 0;


}
