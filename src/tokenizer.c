#include <stdlib.h>
#include <stdio.h>
#include <assert.h>

typedef enum {
	ERR,
	STR,
	NUM,
	OP,
	ID,
	KEY
} Type;

typedef struct Token{
	char *src;
	struct Token *next;
	Type type;
	int line;
} Token;

typedef struct {
	Token* head;
	Token* tail;
} Stack;

Token* create_token();
Stack* create_stack();
void push_token(Stack *s, Token *t);
Token* pop_token(Stack *s);
Token* tokenize_word(char* wrd);
Stack* tokenize_next(FILE* file);

//Debug functions
void print_node(Token *t) {
	printf("token:%p\nnext:%p\n", t, t->next);
	return;
}

void print_stack(Stack *s) {
	Token *aux = s->head;
	while(aux) {
		print_node(aux);
		printf("\n");
		aux = aux->next;
	}
	return;
}
	
int main() {
	Token* t = create_token();
	Stack* s =  create_stack();
	push_token(s, t);
	print_stack(s);
	pop_token(s);
	return 0;
}

Token* create_token() {
	Token *t;
	t = (Token*)malloc(sizeof(Token));
	t->src = NULL;
	t->next = NULL;
	t->type = ERR;
	t->line = 0;
	return t;
}

Stack* create_stack() {
	Stack *s;
	s = (Stack*)malloc(sizeof(Stack));
	s->head = NULL;
	s->tail = s->head;
	return s;
}

void push_token(Stack *s, Token *t) {
	if(!s || !t) return;
	if(s->head == NULL) {
		s->head = t;
		s->tail = s->head;
	} else {
		s->tail->next = t;
		s->tail = s->tail->next;
	}
	return;
}

Token* pop_token(Stack* s) {
	if(!s || !s->head) return NULL;
	Token* t;
	t = s->head;
	s->head = s->head->next;
	return t;
}

//TODO: tokenize a word
Token* tokenize_word(char* wrd) {
	assert(0 && "not implemented yet");
	return NULL;
}

//TODO: tokenize a file and returns the entire stack of tokens
Stack* tokenize_next(FILE* file) {
	assert(0 && "not implemented yet");
	return NULL;
}
