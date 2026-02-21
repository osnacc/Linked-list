#include <stdio.h>
#include <stdlib.h>


#define TYPE int

typedef struct Node{
	TYPE value;
	struct Node* next;
}Node;

typedef struct Skizb{
	Node* head;
}Skizb;

Node* allocator(TYPE value);
void constructor (Skizb* skizb);
void push_front(Skizb* skizb ,TYPE value);
void push_back(Skizb* skizb ,TYPE value);
size_t size (Skizb* skizb);
Node* find(Skizb* skizb ,TYPE value);
void clear(Skizb* skizb);
void pop_front(Skizb* skizb);
void pop_back(Skizb* skizb);
void insert_after(Node* after, TYPE value);
void  viwe(Skizb* skizb);

int main (){
	Skizb skizb;
	constructor(&skizb);
	push_front(&skizb,5);
	pop_front(&skizb);
	push_back(&skizb,6);
	viwe(&skizb);
	clear(&skizb);
}

Node* allocator(TYPE value){

	Node* tmp = (Node*)malloc(sizeof(Node));
	if(!tmp){
	perror("Allocator error in malloc: ");
	return NULL;
}
tmp->value = value;
tmp->next = NULL;
return tmp;

}

void constructor (Skizb* skizb){
	skizb->head = NULL;

}

void push_front(Skizb* skizb,TYPE value){
	Node*tmp = allocator(value);
	tmp->next = skizb->head;
	skizb->head = tmp;
}

void push_back(Skizb* skizb,TYPE value){
	Node*nNode = allocator(value);
	if(!skizb->head){
		skizb->head = nNode;
		return;
	}

	Node*tmp = skizb->head;
	while(tmp->next){
		tmp = tmp->next;
	}
	tmp->next = nNode;
}

size_t size (Skizb* skizb){

	size_t count = 0;
	Node* tmp = skizb->head;
	while(tmp){
		++count;
		tmp = tmp->next;
	}
	return count;
}

Node* find(Skizb* skizb ,TYPE value){
	
	if (!skizb->head) return NULL;
	Node*tmp = skizb->head;
        while(tmp){
                if (tmp->value == value) return tmp;
		tmp = tmp->next;
        }
	return NULL;

}

void clear(Skizb* skizb){
	Node*tmp = skizb->head;
	Node*Clear;
	while(tmp){
		Clear = tmp;
		tmp = tmp->next;
		free(Clear);
	}
}

void pop_front(Skizb* skizb){

if(!skizb->head) return;
Node*tmp = skizb->head;
skizb->head = tmp->next;
free(tmp);

}

void pop_back(Skizb* skizb){
if (!skizb->head)return;
Node* prev = NULL;
Node* tmp = skizb->head;
if(!tmp->next){
	free(skizb->head);
	skizb->head = NULL;
}

while(tmp->next){
	prev = tmp;
	tmp = tmp->next;
}
free(tmp);
prev->next = NULL;

}

void insert_after(Node* after, TYPE value){
Node*tmp = allocator(value);
tmp->next = after->next;
after->next = tmp;
}



void  viwe(Skizb* skizb){
Node*tmp = skizb->head;
while(tmp){
printf("%d", tmp->value);
tmp = tmp->next;
}
}


